#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/SystematicsHelpers.h"
#include "common/ToolHelpers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Systematics.h"
#include "common/errors/ConfigError.h"
#include "common/errors/InternalError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/H1D.h"
#include "common/histograms/Helpers.h"
#include "common/histograms/Source.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "fill/SystematicsManager.h"

#include <TH1.h>
#include <TKey.h>
#include <TObject.h>

#include <docopt/docopt_value.h>

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis export_histfitter

Usage:
  tn_export_histfitter <config> <metadata> <inputFolder> <outputFile> [--systematics <sys>] [--no-fakes] [--no-signal] [--recast]
  tn_export_histfitter (-h | --help)
  tn_export_histfitter --version

Options:
  -h --help             Show help screen.
     --version          Show version.
     --systematics SYS  Systematics variation [default: nominal].
     --no-fakes         Disable fakes processing.
     --no-signal        Disable signal processing.
     --recast           Recast mode.
)";

void write_hist(const TH1 *hist,
                const std::string &syst,
                const std::string &obs,
                const std::string &norm,
                const std::string &normSum,
                std::vector<TH1 *> *normSumList = nullptr,
                bool symmetrize = false)
{
    std::unique_ptr<TH1> histObs;
    std::unique_ptr<TH1> histNormTmp;
    TH1 *histNormSum{};

    if (!obs.empty()) {
        std::cout << obs << '\n';

        histObs = std::make_unique<TH1D>(obs.c_str(), obs.c_str(), hist->GetNbinsX(), 0, hist->GetNbinsX());
        histObs->Sumw2();
    }

    if (!norm.empty()) {
        histNormTmp = std::make_unique<TH1D>((norm + "_tmp").c_str(), (norm + "_tmp").c_str(), hist->GetNbinsX(), 0, hist->GetNbinsX());
        histNormTmp->Sumw2();
    }

    for (int j = 0; j <= hist->GetNbinsX() + 1; j++) {
        const double valBin = hist->GetBinContent(j);
        const double valErr = hist->GetBinError(j);

        if (histObs) {
            histObs->SetBinContent(j, valBin);
            histObs->SetBinError(j, valErr);
        }
        if (histNormTmp) {
            histNormTmp->SetBinContent(j, valBin);
            histNormTmp->SetBinError(j, valErr);
        }
    }

    if (histNormTmp) {
        std::cout << norm << '\n';

        histNormTmp->Rebin(hist->GetNbinsX());

        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        auto histNorm = std::make_unique<TH1D>(norm.c_str(), norm.c_str(), 1, 0.5, 1.5);
        histNorm->SetBinContent(1, histNormTmp->GetBinContent(1));
        histNorm->SetBinError(1, histNormTmp->GetBinError(1));
        histNorm->Write();

        if (!normSum.empty() && normSumList != nullptr) {
            std::cout << normSum << '\n';

            auto it = std::ranges::find_if(*normSumList, [normSum](TH1 *h) {
                return std::string(h->GetName()) == normSum;
            });

            if (it != normSumList->end()) {
                histNormSum = *it;
                histNormSum->Add(histNorm.get());
            } else {
                histNormSum = dynamic_cast<TH1 *>(histNorm->Clone(normSum.c_str()));
                normSumList->push_back(histNormSum);
            }
            histNormSum->Write("", TObject::kOverwrite);

            if (symmetrize) {
                std::string nameSum = normSum;
                std::string nameSumNom = normSum;
                nameSum = TNAnalysis::replaceAll(nameSum, "High", "Low");
                nameSumNom = TNAnalysis::replaceAll(nameSumNom, syst, "Nom");

                std::cout << nameSum << '\n';

                std::unique_ptr<TH1> histNormSumLow(dynamic_cast<TH1 *>(histNormSum->Clone(nameSum.c_str())));
                histNormSumLow->SetTitle(nameSum.c_str());
                histNormSumLow->Write("", TObject::kOverwrite);
            }
        }

        if (symmetrize) {
            std::string name = norm;
            std::string nameNom = norm;
            name = TNAnalysis::replaceAll(name, "High", "Low");
            nameNom = TNAnalysis::replaceAll(nameNom, syst, "Nom");

            std::cout << name << '\n';

            std::unique_ptr<TH1> histNormLow(dynamic_cast<TH1 *>(histNorm->Clone(name.c_str())));
            histNormLow->SetTitle(name.c_str());
            histNormLow->Write();
        }
    }

    if (histObs) {
        histObs->Write();

        if (symmetrize) {
            std::string name = obs;
            std::string nameNom = obs;
            name = TNAnalysis::replaceAll(name, "High", "Low");
            nameNom = TNAnalysis::replaceAll(nameNom, syst, "Nom");

            std::cout << name << '\n';

            std::unique_ptr<TH1> histObsLow(dynamic_cast<TH1 *>(histObs->Clone(name.c_str())));
            histObsLow->SetTitle(name.c_str());
            histObsLow->Write();
        }
    }
}

} // namespace

int main(int argc, char **argv)
{
    namespace TN = TNAnalysis;

    std::string config;
    std::string metadata;
    std::string inputFolder;
    std::string outputFile;
    TN::Systematics::Type systematics = TN::Systematics::Unknown;
    bool noFakes{false};
    bool noSignal{false};
    bool recast{false};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        metadata = args["<metadata>"].asString();
        inputFolder = args["<inputFolder>"].asString();
        outputFile = args["<outputFile>"].asString();
        std::vector<std::string> systematicsArgument = TN::stringSplit(args["--systematics"].asString(), '.');
        systematics = TN::Systematics::typeToEnum(systematicsArgument.front());
        noFakes = args["--no-fakes"].asBool() || args["--recast"].asBool();
        noSignal = args["--no-signal"].asBool();
        recast = args["--recast"].asBool();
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

    const bool readData = !recast && !configMgr->jobConfig()->signalMC() && (!configMgr->jobConfig()->blinded() || !noFakes);
    const double fakeError = configMgr->globalConfig()->fakeError();
    TN::Histograms::Options options;
    options.disableOverflow = configMgr->jobConfig()->disableOverflow();
    options.lineOnly = true;
    const std::vector<TN::Histograms::H1D> &histograms = configMgr->jobConfig()->histograms1D();
    std::vector<TN::Histograms::Source> predictions;
    std::vector<std::string> fittedBackgrounds;
    if (!recast) {
        predictions = configMgr->jobConfig()->samples();
        fittedBackgrounds = configMgr->globalConfig()->fittedBackgrounds();
    }
    std::vector<TN::Histograms::Source> signals;
    if (!recast && !noSignal && configMgr->jobConfig()->signalMC()) {
        signals = configMgr->jobConfig()->signals();
    }
    TN::Histograms::Source data = TN::JobConfig::data();

    if (recast) {
        signals = configMgr->jobConfig()->recast();
    }

    // Check for samples size
    if (predictions.empty() && signals.empty()) {
        return TN::returnError(TN::ConfigError::NoSamplesConfigured);
    }

    // Take first alternative
    std::string alternative;
    std::string alternativeSuffix;
    auto it = predictions.begin();
    while (it != predictions.end()) {
        if (!it->sample->alternativeTo.empty()) {
            it = predictions.erase(it);
        } else {
            it->sample->alternative = false;
            alternative = it->sample->id;
            alternativeSuffix = it->sample->alternativeSuffix;
            ++it;
        }
    }

    int status{};
    std::unique_ptr<TFile> inMetadata = TN::FS::openFile(metadata, &status);
    if (status != 0) {
        return status;
    }

    std::unique_ptr<TFile> outFile = TN::FS::createFile(outputFile, true, &status);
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

    // Initialize systematics
    auto sysMgr = std::make_unique<TN::SystematicsManager>(configMgr.get(), systematics, inMetadata.get());
    if (systematics == TN::Systematics::Total || systematics == TN::Systematics::Theory) {
        sysMgr->loadFinalTheorySet(predictions);
    }
    if (systematics == TN::Systematics::Total) {
        sysMgr->loadAdditionalSystematicsSet(predictions);
    }
    std::set<TN::Systematics::Info> systematicsSetAll = sysMgr->getSet(systematics);
    const std::set<TN::Systematics::Info> systematicsSet = TN::Systematics::completeSet(systematicsSetAll, systematics);
    systematicsSetAll.insert(*sysMgr->getSet(TN::Systematics::Nominal).begin());

    // Now close the metadata file
    inMetadata->Close();
    inMetadata.reset();

    // Region name
    std::string name = !configMgr->jobConfig()->exportId().empty() ? configMgr->jobConfig()->exportId() : configMgr->id();
    // Treat "MC" regions as normal regions
    if (name.find("MC") != std::string::npos) {
        name = TN::replaceAll(name, "MC", "");
    }
    std::string nameSum;
    if (!configMgr->jobConfig()->exportGroup().empty()) {
        nameSum = configMgr->jobConfig()->exportGroup();
    } else {
        for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
            if (v.isInclusive() || v.excluded) {
                continue;
            }

            nameSum += name + "_" + v.name;
        }
    }

    // List of sum normalisation histograms
    std::vector<TH1 *> normSumList;

    // Process systematics
    const std::string nominalTree{TN::Systematics::TreeNominal};
    for (const TN::Systematics::Info &sys : systematicsSetAll) {
        if (sys.delta && sys.deltaName.empty()) {
            continue;
        }

        const std::string &tree = sys.name;
        const std::string dataTree = TN::Systematics::dataTree(tree);

        for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
            if (v.excluded || v.truthMatch) {
                continue;
            }

            for (const TN::Histograms::H1D &hist : histograms) {
                if (hist.variation != &v) {
                    continue;
                }

                if (!hist.systematics || !hist.exported) {
                    continue;
                }

                if (hist.logyAuto) {
                    continue;
                }

                std::unique_ptr<TH1> dataHist;
                std::vector<std::unique_ptr<TH1>> mc;
                std::vector<std::unique_ptr<TH1>> signalHists;

                if (readData) {
                    dataHist = hist.retrieveAndProcess(data, options, dataTree);
                }

                for (const TN::Histograms::Source &source : predictions) {
                    if (source.sample->id == "fakes") {
                        if (noFakes) {
                            continue;
                        }

                        auto tmp = hist.retrieveAndProcess(data, options, dataTree, "fakes");
                        for (const TN::Histograms::Source &source : predictions) {
                            if (source.sample->id == "fakes") {
                                continue;
                            }

                            tmp->Add(hist.retrieveAndProcess(source, options, dataTree, "fakes").get(), -1);
                        }

                        TN::Histograms::processFakeUncertainty(fakeError, tmp.get());

                        mc.emplace_back(std::move(tmp));
                        continue;
                    }

                    const std::string sampleTree = TN::Systematics::sampleTree(tree, sys, source.sample.get());
                    const std::string suffixReco = TN::Systematics::sampleSuffix(sys, source.sample.get(), hist.suffix);
                    std::unique_ptr<TH1> tmp;
                    if (!sys.withoutSource || sampleTree == TN::Systematics::TreeNominal) {
                        tmp = hist.retrieveAndProcess(source, options, sampleTree, suffixReco);
                    } else if (sys.symmetrize) {
                        const std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(source, options, nominalTree);
                        const std::unique_ptr<TH1> tmpSys = hist.retrieveAndProcess(source, options, TN::replaceAll(sampleTree, "__1down", "__1up"), suffixReco);
                        tmp = TN::Systematics::symmetrize(tmpNominal.get(), tmpSys.get());
                    } else {
                        return TN::returnError(TN::InternalError::UndefinedBehaviour);
                    }
                    if (sys.delta && !sys.deltaName.empty()) {
                        const std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(source, options, nominalTree);
                        const std::unique_ptr<TH1> tmpDelta = hist.retrieveAndProcess(source, options, sys.deltaName, suffixReco);
                        tmp = TN::Systematics::delta(tmpNominal.get(), tmpDelta.get(), tmp.get());
                    }

                    if (sampleTree != nominalTree && TN::contains(fittedBackgrounds, source.sample->id)) {
                        std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(source, options, nominalTree);
                        tmp->Scale(tmpNominal->Integral() / tmp->Integral());
                    }

                    mc.emplace_back(std::move(tmp));
                }

                for (const TN::Histograms::Source &source : signals) {
                    const std::string sampleTree = TN::Systematics::sampleTree(tree, sys, source.sample.get());
                    const std::string suffixReco = TN::Systematics::sampleSuffix(sys, source.sample.get(), hist.suffix);
                    std::unique_ptr<TH1> tmp;
                    if (!sys.withoutSource || sampleTree == TN::Systematics::TreeNominal) {
                        tmp = hist.retrieveAndProcess(source, options, sampleTree, suffixReco);
                    } else if (sys.symmetrize) {
                        const std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(source, options, nominalTree);
                        const std::unique_ptr<TH1> tmpSys = hist.retrieveAndProcess(source, options, TN::replaceAll(sampleTree, "__1down", "__1up"), suffixReco);
                        tmp = TN::Systematics::symmetrize(tmpNominal.get(), tmpSys.get());
                    } else {
                        return TN::returnError(TN::InternalError::UndefinedBehaviour);
                    }
                    if (sys.delta && !sys.deltaName.empty()) {
                        const std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(source, options, nominalTree);
                        const std::unique_ptr<TH1> tmpDelta = hist.retrieveAndProcess(source, options, sys.deltaName, suffixReco);
                        tmp = TN::Systematics::delta(tmpNominal.get(), tmpDelta.get(), tmp.get());
                    }

                    if (sampleTree != nominalTree && TN::contains(fittedBackgrounds, source.sample->id)) {
                        std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(source, options, nominalTree);
                        tmp->Scale(tmpNominal->Integral() / tmp->Integral());
                    }

                    signalHists.emplace_back(std::move(tmp));
                }

                // Export histograms
                outFile->cd();
                std::string syst = tree == TN::Systematics::TreeNominal ? "Nom" : tree;

                // Flavour split:
                for (const std::string &s : configMgr->jobConfig()->systematicsFlavourSplit()) {
                    if (syst.find(s) != std::string::npos) {
                        syst = TN::replaceAll(syst, "__", "_" + TN::LeptonChannel::id(v.channel) + "__");
                    }
                }

                // Naming
                syst = TN::replaceAll(syst, "__1down", "Low");
                syst = TN::replaceAll(syst, "__1up", "High");

                std::stringstream obs;
                std::stringstream norm;
                std::stringstream normSum;
                obs << "h"
                    << "SAMPLE" << syst << "_";
                norm << obs.str();
                normSum << obs.str();
                obs << name << "_" << v.name << "_obs_" << TN::Quantity::name(hist.quantity, hist.suffix);
                norm << name << "_" << v.name << "Norm";
                normSum << nameSum << "Norm";

                if (dataHist != nullptr && tree == TN::Systematics::TreeNominal) {
                    std::stringstream obsOut;
                    std::stringstream normOut;
                    std::stringstream normSumOut;
                    obsOut << "hdata_" << name << "_" << v.name << "_obs_" << TN::Quantity::name(hist.quantity, hist.suffix);
                    normOut << "hdata_" << name << "_" << v.name << "Norm";
                    normSumOut << "hdata_" << nameSum << "Norm";

                    if (name.find("all") != std::string::npos || v.isInclusive()) {
                        write_hist(dataHist.get(), syst, obsOut.str(), normOut.str(), "", nullptr);
                    } else {
                        write_hist(dataHist.get(), syst, obsOut.str(), normOut.str(), normSumOut.str(), &normSumList);
                    }
                }

                for (size_t i = 0; i < mc.size(); i++) {
                    if (mc[i] == nullptr) {
                        continue;
                    }

                    std::string obsOut = obs.str();
                    std::string normOut = norm.str();
                    std::string normSumOut = normSum.str();
                    const std::string &sampleId = configMgr->jobConfig()->getSampleCustomName(predictions[i].sample->id, v.channel);
                    obsOut = TN::replaceAll(obsOut, "SAMPLE", sampleId);
                    normOut = TN::replaceAll(normOut, "SAMPLE", sampleId);
                    normSumOut = TN::replaceAll(normSumOut, "SAMPLE", sampleId);

                    if (name.find("all") != std::string::npos || v.isInclusive()) {
                        write_hist(mc[i].get(), syst, obsOut, normOut, "", nullptr);
                    } else {
                        write_hist(mc[i].get(), syst, obsOut, normOut, normSumOut, &normSumList);
                    }
                }

                for (size_t i = 0; i < signalHists.size(); i++) {
                    if (signalHists[i] == nullptr) {
                        continue;
                    }

                    std::string obsOut = obs.str();
                    std::string normOut = norm.str();
                    std::string normSumOut = normSum.str();
                    const std::string &sampleId = configMgr->jobConfig()->getSampleCustomName(signals[i].sample->id, v.channel);
                    obsOut = TN::replaceAll(obsOut, "SAMPLE", sampleId);
                    normOut = TN::replaceAll(normOut, "SAMPLE", sampleId);
                    normSumOut = TN::replaceAll(normSumOut, "SAMPLE", sampleId);

                    if (syst.find(signals[i].sample->id) != std::string::npos) {
                        const std::string systOrig = syst;
                        syst = TN::replaceAll(syst, signals[i].sample->id, "signal");

                        obsOut = TN::replaceAll(obsOut, systOrig, syst);
                        normOut = TN::replaceAll(normOut, systOrig, syst);
                        normSumOut = TN::replaceAll(normSumOut, systOrig, syst);
                    }

                    if (name.find("all") != std::string::npos || v.isInclusive()) {
                        write_hist(signalHists[i].get(), syst, obsOut, normOut, "", nullptr);
                    } else {
                        write_hist(signalHists[i].get(), syst, obsOut, normOut, normSumOut, &normSumList);
                    }
                }
            }
        }
    }

    outFile->Close();

    return 0;
}
