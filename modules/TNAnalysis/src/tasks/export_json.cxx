#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/ToolHelpers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/errors/ConfigError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/H1D.h"
#include "common/histograms/Helpers.h"
#include "common/histograms/Source.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"

#include <TH1.h>
#include <TKey.h>
#include <TObject.h>

#include <docopt/docopt_value.h>

#include <libs/json.hpp>
using json = nlohmann::json;

#include <cstddef>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis export_json

Usage:
  tn_export_json <config> <inputFolder> <outputFolder> [--no-fakes] [--no-signal] [--no-systematics]
  tn_export_json (-h | --help)
  tn_export_json --version

Options:
  -h --help             Show help screen.
     --version          Show version.
     --no-fakes         Disable fakes processing.
     --no-signal        Disable signal processing.
     --no-systematics   Disable systematics processing.
)";

void setMetaInfo(json *j,
                 const std::string &name,
                 const TNAnalysis::Histograms::H1D &hist)
{
    j->emplace("name", name);
    j->emplace("binEdges", hist.binEdges(TNAnalysis::Histograms::Options{}));
    j->emplace("quantity", TNAnalysis::Quantity::name(hist.quantity));
}

void addToMap(json *j,
              const std::string &sample,
              const std::string &variation,
              TH1 *histogram)
{
    // Get or create the sample
    auto it1 = j->emplace(sample, json::array()).first;
    json &sampleArray = *it1;

    // Create variation
    // For nominal store stat errors
    if (variation == TNAnalysis::Systematics::TreeNominal) {
        json statArray = json::array();
        for (int i = 1; i <= histogram->GetNbinsX(); i++) {
            statArray.push_back(histogram->GetBinError(i));
        }
        sampleArray.emplace_back(json({{"name", "STAT"}, {"data", statArray}}));
    }

    json varArray = json::array();
    for (int i = 1; i <= histogram->GetNbinsX(); i++) {
        varArray.push_back(histogram->GetBinContent(i));
    }
    sampleArray.emplace_back(json({{"name", variation}, {"data", varArray}}));
}

void postprocessSamples(json *finalJson,
                        json *samplesJson)
{
    auto it = finalJson->emplace("samples", json::array()).first;
    json &samplesArray = *it;
    for (const auto &[sample, variations] : samplesJson->items()) {
        samplesArray.emplace_back(json({{"name", sample}, {"variations", variations}}));
    }
}

} // namespace

int main(int argc, char **argv) // NOLINT(bugprone-exception-escape)
{
    namespace TN = TNAnalysis;

    std::string config;
    std::string inputFolder;
    std::string outputFolder;
    bool noFakes{false};
    bool noSignal{false};
    bool noSystematics{false};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        inputFolder = args["<inputFolder>"].asString();
        outputFolder = args["<outputFolder>"].asString();
        noFakes = args["--no-fakes"].asBool();
        noSignal = args["--no-signal"].asBool();
        noSystematics = args["--no-systematics"].asBool();
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(config, "", TN::Config::Fit);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

    const bool readData = !configMgr->jobConfig()->signalMC() && (!configMgr->jobConfig()->blinded() || !noFakes);
    const double fakeError = configMgr->globalConfig()->fakeError();
    TN::Histograms::Options options;
    options.disableOverflow = configMgr->jobConfig()->disableOverflow();
    const std::vector<TN::Histograms::H1D> &histograms = configMgr->jobConfig()->histograms1D();
    std::vector<TN::Histograms::Source> predictions = configMgr->jobConfig()->samples();
    std::vector<TN::Histograms::Source> signals;
    if (!noSignal && configMgr->jobConfig()->signalMC()) {
        signals = configMgr->jobConfig()->signals();
    }
    TN::Histograms::Source data = TN::JobConfig::data();

    // Check for samples size
    if (predictions.empty() && signals.empty()) {
        return TN::returnError(TN::ConfigError::NoSamplesConfigured);
    }

    int status{};
    if (readData) {
        TN::FS::openFiles(&data, inputFolder, true, false, &status);
    }
    for (TN::Histograms::Source &source : predictions) {
        if (source.sample->id == "fakes") {
            continue;
        }

        TN::FS::openFiles(&source, inputFolder, true, false, &status);
    }
    for (TN::Histograms::Source &source : signals) {
        TN::FS::openFiles(&source, inputFolder, true, false, &status);
    }
    if (status != 0) {
        return status;
    }

    // Get systematics to process
    std::set<std::string> keysAll;
    std::set<std::string> keysFullSim;
    std::set<std::string> keysFastSim;
    if (noSystematics) {
        keysAll.emplace(TN::Systematics::TreeNominal);
        keysFullSim.emplace(TN::Systematics::TreeNominal);
        keysFastSim.emplace(TN::Systematics::TreeNominal);
    } else {
        if (!predictions.empty()) {
            for (const TN::Histograms::Source &source : predictions) {
                if (source.sample->id == "fakes") {
                    continue;
                }
                for (const std::unique_ptr<TFile> &file : source.files) {
                    for (TObject *obj : *file->GetListOfKeys()) {
                        auto *key = dynamic_cast<TKey *>(obj);
                        if (!key->IsFolder()) {
                            continue;
                        }

                        keysAll.emplace(key->GetName());
                        keysFullSim.emplace(key->GetName());
                    }
                }
            }
        }
        if (!signals.empty()) {
            for (const TN::Histograms::Source &source : signals) {
                for (const std::unique_ptr<TFile> &file : source.files) {
                    for (TObject *obj : *file->GetListOfKeys()) {
                        auto *key = dynamic_cast<TKey *>(obj);
                        if (!key->IsFolder()) {
                            continue;
                        }

                        keysAll.emplace(key->GetName());
                        keysFastSim.emplace(key->GetName());
                    }
                }
            }
        }
    }

    // Region name
    const std::string name = !configMgr->jobConfig()->exportId().empty() ? configMgr->jobConfig()->exportId() : configMgr->id();

    // Process systematics
    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        const std::string currentName = name + "_" + v.prefix;

        // Make final json
        json finalJson = json::object();

        // Make samples json
        json samplesJson = json::object();

        for (const TN::Histograms::H1D &hist : histograms) {
            if (hist.variation != &v) {
                continue;
            }

            if (!hist.systematics) {
                continue;
            }

            setMetaInfo(&finalJson, currentName, hist);

            for (const std::string &tree : keysAll) {
                const bool isTheory = tree.find("THEORY") != std::string::npos;
                std::string dataTree = tree;
                if (tree != TN::Systematics::TreeNominal && tree.find("FAKES") == std::string::npos) {
                    dataTree = TN::Systematics::TreeNominal;
                }

                std::unique_ptr<TH1> dataHist;
                std::vector<std::unique_ptr<TH1>> mc;
                std::vector<std::unique_ptr<TH1>> signalHists;

                if (readData) {
                    dataHist = hist.retrieveAndProcess(data, options, dataTree);
                }

                std::unique_ptr<TH1> fakeHist;
                if (!noFakes) {
                    fakeHist = hist.retrieveAndProcess(data, options, dataTree, "fakes");

                    for (const TN::Histograms::Source &source : predictions) {
                        if (source.sample->id == "fakes") {
                            continue;
                        }

                        fakeHist->Add(hist.retrieveAndProcess(source, options, dataTree, "fakes").get(), -1);
                    }

                    TN::Histograms::processFakeUncertainty(fakeError, fakeHist.get());
                }

                for (const TN::Histograms::Source &source : predictions) {
                    if (isTheory && tree.find(source.sample->id) == std::string::npos) {
                        mc.emplace_back(nullptr);
                        continue;
                    }

                    if (source.sample->id == "fakes") {
                        if (noFakes) {
                            continue;
                        }

                        mc.emplace_back(std::move(fakeHist));
                        continue;
                    }

                    mc.emplace_back(hist.retrieveAndProcess(source, options, tree));
                }

                for (const TN::Histograms::Source &source : signals) {
                    if (isTheory && tree.find(source.sample->id) == std::string::npos) {
                        signalHists.emplace_back(nullptr);
                        continue;
                    }

                    signalHists.emplace_back(hist.retrieveAndProcess(source, options, tree));
                }

                // Export histograms
                std::string syst = tree;

                // Specials:
                if (syst == "MET_SoftTrk_ScaleUp") {
                    syst = "MET_SoftTrk_Scale__1up";
                } else if (syst == "MET_SoftTrk_ScaleDown") {
                    syst = "MET_SoftTrk_Scale__1down";
                } else if (syst == "MET_SoftTrk_ResoPara") {
                    syst = "MET_SoftTrk_ResoPara__1up";
                } else if (syst == "MET_SoftTrk_ResoPerp") {
                    syst = "MET_SoftTrk_ResoPerp__1up";
                }

                // Flavour split:
                for (const std::string &s : configMgr->jobConfig()->systematicsFlavourSplit()) {
                    if (syst.find(s) != std::string::npos) {
                        syst = TN::replaceAll(syst, "__", "_" + TN::LeptonChannel::id(v.channel) + "__");
                    }
                }

                // Data
                if (readData && tree == TN::Systematics::TreeNominal) {
                    std::cout << currentName << " " << syst << " data\n";
                    addToMap(&samplesJson, "data", syst, dataHist.get());
                }

                // MC
                for (size_t i = 0; i < mc.size(); i++) {
                    if (mc[i] == nullptr) {
                        continue;
                    }

                    const std::string &sampleId = configMgr->jobConfig()->getSampleCustomName(predictions[i].sample->id, v.channel);
                    std::cout << currentName << " " << syst << " MC " << sampleId << '\n';
                    addToMap(&samplesJson, sampleId, syst, mc[i].get());
                }

                // Signals
                for (size_t i = 0; i < signalHists.size(); i++) {
                    if (signalHists[i] == nullptr) {
                        continue;
                    }

                    if (syst.find(signals[i].sample->id) != std::string::npos) {
                        syst = TN::replaceAll(syst, signals[i].sample->id, "signal");
                    }

                    const std::string &sampleId = configMgr->jobConfig()->getSampleCustomName(signals[i].sample->id, v.channel);
                    std::cout << currentName << " " << syst << " signal " << sampleId << '\n';
                    addToMap(&samplesJson, sampleId, syst, signalHists[i].get());
                }
            }
        }

        // Postprocess samples
        postprocessSamples(&finalJson, &samplesJson);

        // Write JSON to the output file
        std::string outputFile = outputFolder;
        outputFile.append("/").append(currentName).append(".json");
        std::ofstream output(outputFile);
        output << finalJson << '\n';
    }

    return 0;
}
