#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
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

#include <docopt/docopt_value.h>

#include <libs/json.hpp>
using json = nlohmann::json;

#include <cmath>
#include <fstream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis export_staterr

Usage:
  tn_export_staterr <config> <inputFolder> <outputFolder> [--no-fakes] [--no-signal]
  tn_export_staterr (-h | --help)
  tn_export_staterr --version

Options:
  -h --help             Show help screen.
     --version          Show version.
     --no-fakes         Disable fakes processing.
     --no-signal        Disable signal processing.
)";

void addSample(json *j,
               const std::string &name,
               const TH1 *hist)
{
    j->emplace(name, hist->GetBinError(1) / hist->GetBinContent(1));
}

void addSample(json *j,
               const std::string &name,
               double error)
{
    j->emplace(name, error);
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

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        inputFolder = args["<inputFolder>"].asString();
        outputFolder = args["<outputFolder>"].asString();
        noFakes = args["--no-fakes"].asBool();
        noSignal = args["--no-signal"].asBool();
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

    // Region name
    const std::string name = !configMgr->jobConfig()->exportId().empty() ? configMgr->jobConfig()->exportId() : configMgr->id();

    // Process systematics
    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        const std::string currentName = name + "_" + v.prefix + "_staterr";

        // Make final json
        json finalJson = json::object();

        for (const TN::Histograms::H1D &hist : histograms) {
            if (hist.variation != &v) {
                continue;
            }

            if (!hist.systematics) {
                continue;
            }

            const std::string tree{TN::Systematics::TreeNominal};
            std::unique_ptr<TH1> dataHist;
            std::vector<std::unique_ptr<TH1>> mc;
            std::vector<std::unique_ptr<TH1>> signalHists;

            const auto nBins = static_cast<int>(hist.binEdges(options).size() - 1);

            if (readData) {
                dataHist = hist.retrieveAndProcess(data, options, tree);
                dataHist = std::unique_ptr<TH1>(dataHist->Rebin(nBins, "data_single"));
                addSample(&finalJson, "data", dataHist.get());
            }

            std::unique_ptr<TH1> fakeHist;
            if (!noFakes) {
                fakeHist = hist.retrieveAndProcess(data, options, tree, "fakes");
                fakeHist = std::unique_ptr<TH1>(fakeHist->Rebin(nBins, "fakes_single"));

                for (const TN::Histograms::Source &source : predictions) {
                    if (source.sample->id == "fakes") {
                        continue;
                    }

                    std::unique_ptr<TH1> tmp = hist.retrieveAndProcess(source, options, tree, "fakes");
                    tmp = std::unique_ptr<TH1>(tmp->Rebin(nBins, ("fakes_single_" + source.sample->id).c_str()));
                    fakeHist->Add(tmp.get(), -1);
                }

                TN::Histograms::processFakeUncertainty(fakeError, fakeHist.get());
            }

            double totalErrSquared{};
            double totalYield{};
            for (const TN::Histograms::Source &source : predictions) {
                if (source.sample->alternative) {
                    continue;
                }

                if (source.sample->id == "fakes") {
                    if (noFakes) {
                        continue;
                    }

                    mc.emplace_back(std::move(fakeHist));
                    addSample(&finalJson, source.sample->id, mc.back().get());
                    totalErrSquared += mc.back()->GetBinError(1) * mc.back()->GetBinError(1);
                    totalYield += mc.back()->GetBinContent(1);
                    continue;
                }

                std::unique_ptr<TH1> tmp = hist.retrieveAndProcess(source, options, tree);
                tmp = std::unique_ptr<TH1>(tmp->Rebin(nBins, (source.sample->id + "_single").c_str()));
                mc.emplace_back(std::move(tmp));
                addSample(&finalJson, source.sample->id, mc.back().get());
                totalErrSquared += mc.back()->GetBinError(1) * mc.back()->GetBinError(1);
                totalYield += mc.back()->GetBinContent(1);
            }
            addSample(&finalJson, "total", std::sqrt(totalErrSquared) / totalYield);

            for (const TN::Histograms::Source &source : signals) {
                std::unique_ptr<TH1> tmp = hist.retrieveAndProcess(source, options, tree);
                tmp = std::unique_ptr<TH1>(tmp->Rebin(nBins, (source.sample->id + "_single").c_str()));
                signalHists.emplace_back(std::move(tmp));
                addSample(&finalJson, source.sample->id, mc.back().get());
            }
        }

        // Write JSON to the output file
        std::string outputFile = outputFolder;
        outputFile.append("/").append(currentName).append(".json");
        std::ofstream output(outputFile);
        output << finalJson << '\n';
    }

    return 0;
}
