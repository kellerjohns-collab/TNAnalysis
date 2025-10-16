#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/SystematicsHelpers.h"
#include "common/ToolHelpers.h"
#include "common/Units.h"
#include "common/Variation.h"
#include "common/enums/Colors.h"
#include "common/enums/Config.h"
#include "common/enums/Plotting.h"
#include "common/enums/Systematics.h"
#include "common/enums/Unfolding.h"
#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"
#include "common/errors/IOError.h"
#include "common/errors/InternalError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/H1D.h"
#include "common/histograms/H2D.h"
#include "common/histograms/Helpers.h"
#include "common/histograms/Source.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "config/UnfoldingConfig.h"
#include "fill/SystematicsManager.h"
#include "plot/Elements.h"
#include "plot/Errors.h"
#include "plot/Plot.h"
#include "plot/Plot1D.h"
#include "plot/PlotConstants.h"
#include "plot/Setup.h"

#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <THStack.h>
#include <TKey.h>
#include <TObject.h>

#include <docopt/docopt_value.h>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis plot systematics

Usage:
  tn_plot_sys <config> <metadata> <inputFolder> <outputBase> <outputSytematics> [--systematics <sys>] [-u | --unfolded] [-m=<mode> | --mode=<mode>] [--no-fakes] [--no-pub]
  tn_plot_sys (-h | --help)
  tn_plot_sys --version

Options:
  -h --help                Show help screen.
  -u --unfolded            Use unfolded distributions.
     --systematics <sys>   Systematics variation [default: all].
  -m --mode MODE           Unfolding mode [default: ].
     --version             Show version.
     --no-fakes            Disable fakes processing.
     --no-pub              Do not add publication label.
)";

constexpr float LEGEND_X = 0.7;
constexpr float LEGEND_Y = 0.88;
constexpr float LEGEND_X_SUMMARY = 0.6;
constexpr float LEGEND_Y_SUMMARY = 0.92;
constexpr float LEGEND_X_SUMMARY_SYMM = 0.325;
constexpr float LEGEND_Y_SUMMARY_SYMM = 0.3;

} // namespace

namespace TNAnalysis
{

std::pair<std::unique_ptr<TH1>, std::unordered_map<std::string, std::unique_ptr<TH1>>>
loadHistograms(const Histograms::Source &data,
               const std::vector<Histograms::Source> &predictions,
               const Histograms::Options &options,
               double fakeError,
               const std::set<Systematics::Info> &systematicsSetAll,
               const Histograms::H1D &hist,
               TFile *unfoldingInputFile,
               bool unfoldingSignalOnly)
{
    std::unique_ptr<THStack> nominalStack;
    std::unordered_map<std::string, std::unique_ptr<THStack>> stacksMap;
    for (const Systematics::Info &sys : systematicsSetAll) {
        const std::string nominalTree = std::string(Systematics::TreeNominal);
        if (sys.type == Systematics::Nominal && sys.tree != nominalTree) {
            continue;
        }

        const std::string &tree = sys.name;
        const std::string dataTree = Systematics::dataTree(tree);

        auto stack = std::make_unique<THStack>("stack", "");
        bool hasUnfoldedSamples{};
        std::unique_ptr<TH1> tmpUnfolding;
        std::unique_ptr<TH1> tmpUnfoldingNominal;
        for (const Histograms::Source &prediction : predictions) {
            if (unfoldingSignalOnly && !prediction.sample->unfoldingSignal) {
                continue;
            }

            if (prediction.sample->id == "fakes") {
                auto tmp = hist.retrieveAndProcess(data, options, dataTree, "fakes");
                for (const Histograms::Source &source : predictions) {
                    if (source.sample->id == "fakes") {
                        continue;
                    }

                    tmp->Add(hist.retrieveAndProcess(source, options, dataTree, "fakes").get(), -1);
                }

                Histograms::processFakeUncertainty(fakeError, tmp.get());

                stack->Add(tmp.get());
                tmp.release()->SetBit(kCanDelete);
                continue;
            }

            if (prediction.sample->unfoldingSignal && Systematics::isSignalTheory(sys) && unfoldingInputFile != nullptr) {
                hasUnfoldedSamples = true;
                continue;
            }

            const std::string sampleTree = Systematics::sampleTree(tree, sys, prediction.sample.get());
            std::unique_ptr<TH1> tmp;
            if (!sys.withoutSource || sampleTree == Systematics::TreeNominal) {
                tmp = hist.retrieveAndProcess(prediction, options, sampleTree, Systematics::validTheorySys(sys, prediction.sample.get()) ? hist.suffix : "");
            } else if (sys.symmetrize) {
                const std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(prediction, options, nominalTree);
                const std::unique_ptr<TH1> tmpSys = hist.retrieveAndProcess(prediction, options, replaceAll(sampleTree, "__1down", "__1up"), Systematics::validTheorySys(sys, prediction.sample.get()) ? hist.suffix : "");
                tmp = Systematics::symmetrize(tmpNominal.get(), tmpSys.get());
            } else {
                throw RuntimeError("", InternalError::UndefinedBehaviour);
            }
            if (sys.delta && !sys.deltaName.empty()) {
                const std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(prediction, options, nominalTree);
                const std::unique_ptr<TH1> tmpDelta = hist.retrieveAndProcess(prediction, options, sys.deltaName);
                tmp = Systematics::delta(tmpNominal.get(), tmpDelta.get(), tmp.get());
            }

            if (tmp->Integral() == 0) {
                continue;
            }

            if (prediction.sample->unfoldingSignal && Systematics::isSignalTheory(sys) && unfoldingInputFile == nullptr) {
                hasUnfoldedSamples = true;

                std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(prediction, options, nominalTree);
                if (tmpUnfoldingNominal != nullptr) {
                    tmpUnfoldingNominal->Add(tmpNominal.get());
                } else {
                    tmpUnfoldingNominal = std::move(tmpNominal);
                }

                if (tmpUnfolding != nullptr) {
                    tmpUnfolding->Add(tmp.get());
                } else {
                    tmpUnfolding = std::move(tmp);
                }
                continue;
            }

            if (prediction.sample->hasNormalizedSys && (sys.type != Systematics::Theory || sys.category != Systematics::TheoryCrossSection)) {
                const std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(prediction, options, nominalTree);
                tmp->Scale(tmpNominal->Integral() / tmp->Integral());
            }

            stack->Add(tmp.get());
            tmp.release()->SetBit(kCanDelete);
        }

        // use folded signal distributions for signal theory systematics
        if (hasUnfoldedSamples && Systematics::isSignalTheory(sys)) {
            if (unfoldingInputFile != nullptr) {
                std::unique_ptr<TH1> tmp;
                if (!sys.withoutSource) {
                    const std::string name = Unfolding::histogramName(tree, Unfolding::FoldedSignal, hist.quantity);
                    tmp = std::unique_ptr<TH1>(unfoldingInputFile->Get<TH1>(name.c_str()));
                    if (tmp == nullptr) {
                        std::cerr << "Error: Histogram '" + name + "' does not exist!\n";
                        throw RuntimeError(name, IOError::InputHistogramMissing);
                    }
                } else if (sys.symmetrize) {
                    const std::string nameNominal = Unfolding::histogramName(nominalTree, Unfolding::Signal, hist.quantity);
                    const auto tmpNominal = std::unique_ptr<TH1>(unfoldingInputFile->Get<TH1>(nameNominal.c_str()));
                    if (tmpNominal == nullptr) {
                        std::cerr << "Error: Histogram '" + nameNominal + "' does not exist!\n";
                        throw RuntimeError(nameNominal, IOError::InputHistogramMissing);
                    }

                    const std::string nameSys = Unfolding::histogramName(replaceAll(tree, "__1down", "__1up"), Unfolding::FoldedSignal, hist.quantity);
                    const auto tmpSys = std::unique_ptr<TH1>(unfoldingInputFile->Get<TH1>(nameSys.c_str()));
                    if (tmpSys == nullptr) {
                        std::cerr << "Error: Histogram '" + nameSys + "' does not exist!\n";
                        throw RuntimeError(nameSys, IOError::InputHistogramMissing);
                    }

                    tmp = Systematics::symmetrize(tmpNominal.get(), tmpSys.get());
                }
                if (tmp->GetNbinsX() != static_cast<int>(hist.binEdges(options).size() - 1)) {
                    tmp = Histograms::H1D::rebin(tmp.get(), hist.binEdges(options));
                }
                stack->Add(tmp.get());
                tmp.release()->SetBit(kCanDelete);
            } else {
                stack->Add(tmpUnfolding.get());
                tmpUnfolding.release()->SetBit(kCanDelete);
            }
        }

        if (tree == Systematics::TreeNominal) {
            nominalStack = std::move(stack);
        } else {
            stacksMap.emplace(tree, std::move(stack));
        }
    }

    auto histNominal = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(nominalStack->GetStack()->Last()->Clone("total_nominal")));
    std::unordered_map<std::string, std::unique_ptr<TH1>> histMap;
    for (const auto &[tree, stack] : stacksMap) {
        histMap.emplace(tree, std::unique_ptr<TH1>(dynamic_cast<TH1 *>(stack->GetStack()->Last()->Clone(("total_" + tree).c_str()))));
    }

    return {std::move(histNominal), std::move(histMap)};
}

std::pair<std::unique_ptr<TH1>, std::unordered_map<std::string, std::unique_ptr<TH1>>>
loadUnfoldedHistograms(TFile *file,
                       const Histograms::Options &options,
                       const std::set<Systematics::Info> &systematicsSetAll,
                       const Histograms::H1D &hist)
{
    std::unique_ptr<TH1> histNominal;
    std::unordered_map<std::string, std::unique_ptr<TH1>> histMap;
    for (const Systematics::Info &sys : systematicsSetAll) {
        const std::string tree = sys.name;
        const std::string name = Unfolding::unfoldedName(hist.quantity, Unfolding::Direct, Unfolding::Distribution, tree);

        if (tree == Systematics::TreeNominal) {
            histNominal = std::unique_ptr<TH1>(file->Get<TH1>(name.c_str()));
            if (histNominal == nullptr) {
                std::cerr << "Error: Histogram '" + name + "' does not exist!\n";
                throw RuntimeError(name, IOError::InputHistogramMissing);
            }
            if (options.removeLastBin) {
                histNominal = Histograms::H1D::removeLastBin(histNominal.get(), hist.binEdges(options));
            }
            Histograms::H1D::divideByBinWidth(histNominal.get());
        } else {
            std::unique_ptr<TH1> h = std::unique_ptr<TH1>(file->Get<TH1>(Unfolding::unfoldedName(hist.quantity, Unfolding::Direct, Unfolding::Distribution, tree).c_str()));
            if (h == nullptr) {
                std::cerr << "Error: Histogram '" + name + "' does not exist!\n";
                throw RuntimeError(name, IOError::InputHistogramMissing);
            }
            if (options.removeLastBin) {
                h = Histograms::H1D::removeLastBin(h.get(), hist.binEdges(options));
            }
            Histograms::H1D::divideByBinWidth(h.get());

            histMap.emplace(tree, std::move(h));
        }
    }

    return {std::move(histNominal), std::move(histMap)};
}

} // namespace TNAnalysis

int main(int argc, char **argv) // NOLINT(bugprone-exception-escape)
{
    namespace TN = TNAnalysis;
    namespace S = TNAnalysis::Systematics;

    std::string config;
    std::string metadata;
    std::string inputFolder;
    std::string outputBase;
    std::string outputSytematics;
    bool unfolded{false};
    std::string mode;
    S::Type systematics = S::Unknown;
    bool noFakes{false};
    bool noPublicationLabel{false};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        metadata = args["<metadata>"].asString();
        inputFolder = args["<inputFolder>"].asString();
        outputBase = args["<outputBase>"].asString();
        outputSytematics = args["<outputSytematics>"].asString();
        unfolded = args["--unfolded"].asBool();
        mode = args["--mode"].asString();
        noFakes = args["--no-fakes"].asBool();
        noPublicationLabel = args["--no-pub"].asBool();
        std::vector<std::string> systematicsArgument = TN::stringSplit(args["--systematics"].asString(), '.');
        systematics = S::typeToEnum(systematicsArgument.front());
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    // Systematics
    if (systematics == S::Unknown) {
        return TN::returnError(TN::ConfigError::UnknownSystematics);
    }

    // Global configuration
    TN::setupPlotting();

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(config, "", TN::Config::Plot);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

    // Open input metadata
    int status{};
    std::unique_ptr<TFile> inMetadata = TN::FS::openFile(metadata, &status);
    if (status != 0) {
        return status;
    }

    const std::string jobLabel = configMgr->jobConfig()->label();
    if (noPublicationLabel) {
        configMgr->globalConfig()->setPublication(TN::Publication::NoLabel);
    }

    noFakes = noFakes || configMgr->globalConfig()->truthMode() == TN::Truth::AllMC;
    const bool readData = !noFakes;
    std::vector<TN::Histograms::Source> predictions = configMgr->jobConfig()->samples();
    TN::Histograms::Source data = TN::JobConfig::data();

    // Check for samples size
    if (predictions.empty()) {
        return TN::returnError(TN::ConfigError::NoSamplesConfigured);
    }

    // Take selected alternative
    std::string alternative;
    std::string alternativeSuffix;
    bool hasUnfoldedSamples{};
    for (auto it = predictions.begin(); it != predictions.end();) {
        if (noFakes) {
            if (it->sample->id == "fakes") {
                it = predictions.erase(it);
                continue;
            }
        }

        if (!it->sample->alternativeTo.empty()) {
            it = predictions.erase(it);
        } else {
            it->sample->alternative = false;
            alternative = it->sample->id;
            alternativeSuffix = it->sample->alternativeSuffix;
            ++it;
        }

        if (it->sample->unfoldingSignal) {
            hasUnfoldedSamples = true;
        }
    }

    if (readData) {
        TN::FS::openFiles(&data, inputFolder, true, false, &status);
    }

    for (TN::Histograms::Source &prediction : predictions) {
        if (prediction.sample->id == "fakes") {
            continue;
        }

        TN::FS::openFiles(&prediction, inputFolder, true, false, &status);
    }

    if (status != 0) {
        return status;
    }

    // Check for unfolded distributions
    const std::vector<S::Summary> summaryTypes = unfolded ? S::summaryTypesUnfolded : S::summaryTypes;

    // Unfolding config
    const TN::UnfoldingConfig *unfoldingConfig = configMgr->unfolding();
    const std::string unfoldingTypeString = unfoldingConfig->typeString();
    if (unfolded) {
        std::cout << "Plotting unfolded distributions\n";
        unfoldingConfig->print();
    }

    // Initialize systematics
    auto sysMgr = std::make_unique<TN::SystematicsManager>(configMgr.get(), systematics, inMetadata.get());
    if (systematics == S::Total || systematics == S::Theory) {
        sysMgr->loadFinalTheorySet(predictions);
    }
    if (systematics == S::Total) {
        sysMgr->loadAdditionalSystematicsSet(predictions);
    }
    std::set<S::Info> systematicsSetAll = sysMgr->getSet(systematics);
    if (unfolded) {
        const S::Info sysStatData1up(S::Nominal, std::string(S::OutStatData) + "__1up", S::Generic, S::DataStatSummary);
        const S::Info sysStatData1down(S::Nominal, std::string(S::OutStatData) + "__1down", S::Generic, S::DataStatSummary);
        const S::Info sysStatMC1up(S::Nominal, std::string(S::OutStatMC) + "__1up", S::Generic, S::MCStatSummary);
        const S::Info sysStatMC1down(S::Nominal, std::string(S::OutStatMC) + "__1down", S::Generic, S::MCStatSummary);
        const S::Info sysLuminosity1up(S::Nominal, std::string(S::OutLuminosity) + "__1up", S::Generic, S::MCStatSummary);
        const S::Info sysLuminosity1down(S::Nominal, std::string(S::OutLuminosity) + "__1down", S::Generic, S::MCStatSummary);
        systematicsSetAll.insert(sysStatData1up);
        systematicsSetAll.insert(sysStatData1down);
        systematicsSetAll.insert(sysStatMC1up);
        systematicsSetAll.insert(sysStatMC1down);
        systematicsSetAll.insert(sysLuminosity1up);
        systematicsSetAll.insert(sysLuminosity1down);
    }
    const std::set<S::Info> systematicsSet = S::completeSet(systematicsSetAll, systematics);
    systematicsSetAll.insert(*sysMgr->getSet(S::Nominal).begin());
    const std::set<S::Info> systematicsSetFiltered = S::filteredSet(systematicsSetAll);

    // Now close the metadata file
    inMetadata->Close();
    inMetadata.reset();

    // Plot suffix
    const std::string plotSuffix("_sys_breakdown");

    // Load and plot histograms
    const double fakeError = configMgr->globalConfig()->fakeError();
    TN::Histograms::Options options;
    options.disableOverflow = configMgr->jobConfig()->disableOverflow();
    options.divideByBinWidth = configMgr->jobConfig()->divideByBinWidth();
    options.removeLastBin = unfoldingConfig->removeOverflowBin();
    options.lineOnly = true;

    const std::vector<TN::Histograms::H1D> &histograms1D = configMgr->jobConfig()->histograms1D({}, false, true, true);
    const std::vector<TN::Histograms::H2D> &histograms2D = configMgr->jobConfig()->histograms2D({}, false, true);
    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        if (v.truthMatch) {
            continue;
        }

        if ((unfolded || hasUnfoldedSamples) && v.disableUnfolding) {
            continue;
        }

        std::string vName = configMgr->id();
        if (!v.name.empty()) {
            vName += "_" + v.name;
        }

        std::unique_ptr<TFile> migrationMatrixInput;
        if (hasUnfoldedSamples
            && (unfoldingConfig->theoryMode() == TN::Unfolding::TheoryWithFoldingData || unfoldingConfig->theoryMode() == TN::Unfolding::TheoryWithFoldingPseudoData)) {
            const std::string migrationMatfixFileName = std::string(outputBase).append("/").append("migration_matrix_").append(vName).append(".root");
            migrationMatrixInput = TN::FS::openFile(migrationMatfixFileName, &status);
            if (status != 0) {
                return status;
            }
        }

        std::unique_ptr<TFile> unfoldingInput;
        if (unfolded) {
            const std::string unfoldingFileName = std::string(outputBase).append("/").append("unfolding_").append(vName).append("_").append(unfoldingTypeString).append(".root");
            unfoldingInput = TN::FS::openFile(unfoldingFileName, &status);
            if (status != 0) {
                return status;
            }
        }

        const std::string baseName = unfolded
                                         ? std::string(outputSytematics).append("/").append("unfolded_").append(unfoldingTypeString).append("_").append(vName).append(plotSuffix)
                                         : std::string(outputSytematics).append("/").append(vName).append(plotSuffix);
        std::string baseNameSummary = baseName + "_summary";
        if (systematics != S::Total) {
            baseNameSummary.append("_only").append(S::typeToString(systematics));
        }
        std::unordered_set<std::string> openFiles;
        for (const TN::Histograms::H1D &hist : histograms1D) {
            if (hist.variation != &v) {
                continue;
            }

            if (hist.fit || hist.logyAuto) {
                continue;
            }

            if (TN::Quantity::isTruth(hist.quantity)) {
                continue;
            }

            if (unfolded && !hist.suffix.empty()) {
                continue;
            }

            std::vector<double> binEdges;
            if (unfolded || hasUnfoldedSamples) {
                // find corresponding unfolded bin edges
                for (const TN::Histograms::H2D &hist2D : histograms2D) {
                    if (hist2D.variation != &v) {
                        continue;
                    }

                    if (!hist2D.systematics || !hist2D.unfolded) {
                        continue;
                    }

                    if (TN::Quantity::toTruth(hist2D.quantityX) != hist2D.quantityY) {
                        continue;
                    }

                    if (hist2D.quantityX == hist.quantity) {
                        if (hist.suffix.empty()) {
                            binEdges = hist2D.binEdgesY(options);
                        } else {
                            binEdges = hist.binEdges(options);
                        }
                        break;
                    }
                }

                if (binEdges.empty()) {
                    continue;
                }
            } else {
                binEdges = hist.binEdges(options);
            }

            auto histogramsData = unfolded ? TN::loadUnfoldedHistograms(unfoldingInput.get(), options, systematicsSetFiltered, hist)
                                           : TN::loadHistograms(data, predictions, options, fakeError, systematicsSetAll, hist, migrationMatrixInput.get(), false);
            auto histogramsDataSignalOnly = unfolded ? TN::loadUnfoldedHistograms(unfoldingInput.get(), options, systematicsSetFiltered, hist)
                                                     : TN::loadHistograms(data, predictions, options, fakeError, systematicsSetAll, hist, migrationMatrixInput.get(), true);
            TH1 *histNominalFull = histogramsData.first.get();
            std::unique_ptr<TH1> histNominal = !unfolded && hasUnfoldedSamples ? std::move(histogramsDataSignalOnly.first) : std::move(histogramsData.first);
            std::unordered_map<std::string, std::unique_ptr<TH1>> histMap = std::move(histogramsData.second);

            std::unique_ptr<TH1> histNominalFullReco;
            std::unique_ptr<TH1> histNominalReco;
            std::unordered_map<std::string, std::unique_ptr<TH1>> histMapReco;
            if (unfolded) {
                auto histogramsDataReco = TN::loadHistograms(data, predictions, options, fakeError, systematicsSetAll, hist, migrationMatrixInput.get(), false);
                auto histogramsDataRecoSignalOnly = TN::loadHistograms(data, predictions, options, fakeError, systematicsSetAll, hist, migrationMatrixInput.get(), true);
                histNominalFullReco = std::move(histogramsDataReco.first);
                histNominalReco = std::move(histogramsDataRecoSignalOnly.first);
                histMapReco = std::move(histogramsDataReco.second);
            }

            std::stringstream label1;
            std::stringstream label2;
            if (!jobLabel.empty()) {
                label1 << jobLabel;
            }
            if (!v.label.empty() && v.label != jobLabel) {
                for (const char *multiplicity : {"(ll)", "(lll)", "(llll)"}) {
                    if (v.label.find(multiplicity) != std::string::npos) {
                        label2 << TN::replaceAll(v.label, multiplicity, "(" + TN::replaceAll(TN::LeptonChannel::latex_sign(v.channel, v.sign), "\\", "#") + ")");
                    }
                }
                if (label2.str().empty()) {
                    label2 << v.label;
                }
                if (unfolded) {
                    // label2 << ", " << unfoldingTypeString;
                    label2 << ", "
                           << "unfolded";
                }
            } else if (unfolded) {
                // label2 << unfoldingTypeString;
                label2 << "unfolded";
            }

            // Summary map
            std::unordered_map<S::Summary, std::vector<TH1 *>> summaryMap1down;
            std::unordered_map<S::Summary, std::vector<TH1 *>> summaryMap1up;
            std::unordered_map<S::SummaryTheory, std::vector<TH1 *>> summaryMapTheory1down;
            std::unordered_map<S::SummaryTheory, std::vector<TH1 *>> summaryMapTheory1up;

            // Unfolding rescaling
            const bool useFemtoBarn = unfolded && !unfoldingConfig->normalized() && histNominal->GetMaximum() < 0.01;
            if (useFemtoBarn) {
                histNominal->Scale(TN::Units::Femto);
            }

            // Plotting
            histNominal->SetTitle("Nominal");
            histNominal->SetFillStyle(0);
            histNominal->SetFillColor(TN::BaseColor::Black);
            histNominal->SetLineColor(TN::BaseColor::Black);

            const std::unique_ptr<TH1> histNominalPseudoData = S::pseudoData(histNominal.get());

            summaryMap1down.emplace(S::ExpectedStatSummary, std::vector<TH1 *>());
            summaryMap1down.emplace(S::MCStatSummary, std::vector<TH1 *>());
            summaryMap1up.emplace(S::ExpectedStatSummary, std::vector<TH1 *>());
            summaryMap1up.emplace(S::MCStatSummary, std::vector<TH1 *>());

            auto [it1downTotal, inserted1downTotal] = summaryMap1down.emplace(S::TotalSummary, std::vector<TH1 *>());
            auto [it1upTotal, inserted1upTotal] = summaryMap1up.emplace(S::TotalSummary, std::vector<TH1 *>());
            const std::unique_ptr<TGraphAsymmErrors> statBand = TN::createUncertaintyBand({histNominal.get()}, "Nominal", true);
            const std::unique_ptr<TGraphAsymmErrors> expectedBand = TN::createUncertaintyBand({histNominalPseudoData.get()}, "Expected", true);
            for (const S::Info &sys : systematicsSet) {
                std::stringstream label3;
                label3 << sys.name;

                TH1 *hist1down = histMap.at(sys.name + "__1down").get();
                if (useFemtoBarn) {
                    hist1down->Scale(TN::Units::Femto);
                }
                TH1 *hist1up = histMap.at(sys.name + "__1up").get();
                if (useFemtoBarn) {
                    hist1up->Scale(TN::Units::Femto);
                }

                if (!unfolded && hasUnfoldedSamples) {
                    hist1down = dynamic_cast<TH1 *>(hist1down->Clone("tmp_1down"));
                    hist1down->Add(histNominalFull, -1);
                    hist1down->Add(histNominal.get());

                    hist1up = dynamic_cast<TH1 *>(hist1up->Clone("tmp_1up"));
                    hist1up->Add(histNominalFull, -1);
                    hist1up->Add(histNominal.get());
                }

                const std::vector<TH1 *> histList = {dynamic_cast<TH1 *>(histNominal->Clone("total_tmp")), hist1down, hist1up};
                hist1down->SetTitle("-1 #sigma");
                hist1down->SetFillStyle(0);
                hist1down->SetFillColor(TN::BaseColor::Blue);
                hist1down->SetLineColor(TN::BaseColor::Blue);
                hist1up->SetTitle("+1 #sigma");
                hist1up->SetFillStyle(0);
                hist1up->SetFillColor(TN::BaseColor::Red);
                hist1up->SetLineColor(TN::BaseColor::Red);
                std::unique_ptr<TGraphAsymmErrors> statBand1down = TN::createUncertaintyBand({hist1down}, "-1 #sigma", true);
                statBand1down->SetFillColor(TN::BaseColor::Blue);
                statBand1down->SetLineColor(TN::BaseColor::Blue);
                std::unique_ptr<TGraphAsymmErrors> statBand1up = TN::createUncertaintyBand({hist1up}, "+1 #sigma", true);
                statBand1up->SetFillColor(TN::BaseColor::Red);
                statBand1up->SetLineColor(TN::BaseColor::Red);

                const std::vector<TGraphAsymmErrors *> statBandList = {statBand.get(), statBand1down.get(), statBand1up.get()};
                const double maxRatio = TN::getMaxRatio(histList);

                auto [it1down, inserted1down] = summaryMap1down.emplace(sys.summary, std::vector<TH1 *>());
                it1downTotal->second.push_back(hist1down);
                it1down->second.push_back(hist1down);
                auto [it1up, inserted1up] = summaryMap1up.emplace(sys.summary, std::vector<TH1 *>());
                it1upTotal->second.push_back(hist1up);
                it1up->second.push_back(hist1up);

                if (sys.type == S::Theory && sys.summary == S::TheorySignalSummary) {
                    auto [itTheory1down, insertedTheory1down] = summaryMapTheory1down.emplace(sys.summaryTheory, std::vector<TH1 *>());
                    itTheory1down->second.push_back(hist1down);
                    auto [itTheory1up, insertedTheory1up] = summaryMapTheory1up.emplace(sys.summaryTheory, std::vector<TH1 *>());
                    itTheory1up->second.push_back(hist1up);
                }

                // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
                const std::string crossSectionLabel = unfoldingConfig->normalized() ? "1/#sigma d#sigma / dx [GeV^{-1}]" : (useFemtoBarn ? "d#sigma / dx [fb/GeV]" : "d#sigma / dx [pb/GeV]");
                std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
                TN::draw1D(canvas.get(),
                           histList,
                           {},
                           statBandList,
                           "hist",
                           TN::Ratio::Large,
                           TN::Quantity::title(hist.quantity, v.channel),
                           unfolded ? crossSectionLabel : "Events",
                           "Ratio",
                           maxRatio > TN::RATIO_SYS_RANGE_MAX ? TN::RATIO_SYS_RANGE_MIN_LARGE : TN::RATIO_SYS_RANGE_MIN,
                           maxRatio > TN::RATIO_SYS_RANGE_MAX ? TN::RATIO_SYS_RANGE_MAX_LARGE : TN::RATIO_SYS_RANGE_MAX,
                           hist.logx,
                           hist.logy);
                TN::Coordinates l = TN::drawLegend(canvas.get(), histList, TN::Legend::Systematics, LEGEND_X, LEGEND_Y, 1, TN::Ratio::Large, false, statBand.get());
                const float sizeT = 1.F / TN::getPlotTextCoefficient(TN::getCanvasSize(*canvas));
                if (!unfolded) {
                    TN::drawLabel("errors = MC stat.", std::get<0>(l), std::get<1>(l) - (TN::LEGEND_LINE_SIZE / sizeT), TN::TEXT_SIZE / sizeT);
                }
                TN::drawLabels(TN::Ratio::Large,
                               canvas.get(),
                               configMgr->globalConfig()->publication(),
                               label1.str(),
                               label2.str(),
                               label3.str(),
                               configMgr->globalConfig()->sqrtS(),
                               TN::BaseColor::Black,
                               -1.F,
                               hist.labelsBottom ? -2.F : -1.F); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

                const std::string categoryName = std::string(baseName).append("_").append(S::typeToString(sys.type));
                if (!openFiles.contains(categoryName)) {
                    canvas->SaveAs((categoryName + ".pdf[").c_str());
                    openFiles.insert(categoryName);
                }

                canvas->SaveAs((categoryName + ".pdf").c_str());
                canvas.reset();

                // Zoom-in
                TH1 *hist1downRatio = dynamic_cast<TH1 *>(hist1down->Clone("tmp_1down_ratio"));
                hist1downRatio->Add(histNominal.get(), -1);
                hist1downRatio->Divide(histNominal.get());
                TH1 *hist1upRatio = dynamic_cast<TH1 *>(hist1up->Clone("tmp_1up_ratio"));
                hist1upRatio->Add(histNominal.get(), -1);
                hist1upRatio->Divide(histNominal.get());

                double maxValue = TN::getPlotLinearMax(TN::getMaxValue({hist1downRatio, hist1upRatio}));
                hist1downRatio->SetMaximum(maxValue);
                hist1downRatio->SetMinimum(-maxValue);

                canvas = TN::createCanvas(TN::PlotSize::Square);
                TN::draw1D(canvas.get(),
                           {hist1downRatio, hist1upRatio},
                           {},
                           {},
                           "hist",
                           TN::Ratio::Disabled,
                           TN::Quantity::title(hist.quantity, v.channel),
                           "Uncertainty ratio",
                           "Ratio",
                           0,
                           0,
                           hist.logx,
                           false,
                           false);
                TN::drawLegend(canvas.get(), {hist1downRatio, hist1upRatio}, TN::Legend::Line, LEGEND_X, LEGEND_Y, 1, TN::Ratio::Disabled);
                TN::drawLabels(TN::Ratio::Disabled,
                               canvas.get(),
                               configMgr->globalConfig()->publication(),
                               label1.str(),
                               label2.str(),
                               label3.str(),
                               configMgr->globalConfig()->sqrtS(),
                               TN::BaseColor::Black,
                               -1.F,
                               hist.labelsBottom ? -2.F : -1.F); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

                if (!openFiles.contains(categoryName)) {
                    canvas->SaveAs((categoryName + ".pdf[").c_str());
                    openFiles.insert(categoryName);
                }

                canvas->SaveAs((categoryName + ".pdf").c_str());
                canvas.reset();

                // Pre/post unfolding comparison
                if (!unfolded || sys.type == S::Nominal) {
                    continue;
                }

                TH1 *hist1downReco = histMapReco.at(sys.name + "__1down").get();
                TH1 *hist1upReco = histMapReco.at(sys.name + "__1up").get();
                if (hasUnfoldedSamples) {
                    hist1downReco = dynamic_cast<TH1 *>(hist1downReco->Clone("tmp_1down"));
                    hist1downReco->Add(histNominalFullReco.get(), -1);
                    hist1downReco->Divide(histNominalReco.get());

                    hist1upReco = dynamic_cast<TH1 *>(hist1upReco->Clone("tmp_1up"));
                    hist1upReco->Add(histNominalFullReco.get(), -1);
                    hist1upReco->Divide(histNominalReco.get());
                }

                TH1 *hist1downComparison = dynamic_cast<TH1 *>(hist1downRatio->Clone("tmp_1down_comparison"));
                hist1downComparison->Divide(hist1downReco);
                TH1 *hist1upComparison = dynamic_cast<TH1 *>(hist1upRatio->Clone("tmp_1up_comparison"));
                hist1upComparison->Divide(hist1upReco);

                maxValue = TN::getPlotLinearMax(TN::getMaxValue({hist1downComparison, hist1upComparison}));
                hist1downComparison->SetMaximum(maxValue);
                hist1downComparison->SetMinimum(-maxValue);

                canvas = TN::createCanvas(TN::PlotSize::Square);
                TN::draw1D(canvas.get(),
                           {hist1downComparison, hist1upComparison},
                           {},
                           {},
                           "hist",
                           TN::Ratio::Disabled,
                           TN::Quantity::title(hist.quantity, v.channel),
                           "Ratio post/pre unfolding",
                           "Ratio",
                           0,
                           0,
                           hist.logx,
                           false,
                           false);
                TN::drawLegend(canvas.get(), {hist1downComparison, hist1upComparison}, TN::Legend::Line, LEGEND_X, LEGEND_Y, 1, TN::Ratio::Disabled);
                TN::drawLabels(TN::Ratio::Disabled,
                               canvas.get(),
                               configMgr->globalConfig()->publication(),
                               label1.str(),
                               label2.str(),
                               label3.str(),
                               configMgr->globalConfig()->sqrtS(),
                               TN::BaseColor::Black,
                               -1.F,
                               hist.labelsBottom ? -2.F : -1.F); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

                if (!openFiles.contains(categoryName)) {
                    canvas->SaveAs((categoryName + ".pdf[").c_str());
                    openFiles.insert(categoryName);
                }

                canvas->SaveAs((categoryName + ".pdf").c_str());
                canvas.reset();
            }
            if (systematics == S::Theory) {
                summaryMapTheory1down.emplace(S::TheoryTotalSummary, summaryMap1down.at(S::TheorySignalSummary));
                summaryMapTheory1up.emplace(S::TheoryTotalSummary, summaryMap1up.at(S::TheorySignalSummary));
            }

            // Build the summary histogram
            std::stringstream label3;
            label3 << "Systematics summary";

            std::vector<TH1 *> summaryHists;
            std::vector<TH1 *> summaryHists1Down;
            std::vector<TH1 *> summaryHists1Up;
            for (const S::Summary type : summaryTypes) {
                if (!summaryMap1down.contains(type)) {
                    continue;
                }

                std::string summaryLabel = S::summaryToLabel(type);
                if (unfolded && type == S::MCStatSummary) {
                    summaryLabel.append(" + lumi.");
                }

                std::unique_ptr<TH1> hSummary = std::make_unique<TH1D>("ratiohist", summaryLabel.c_str(), static_cast<int>(binEdges.size() - 1), binEdges.data());
                std::unique_ptr<TH1> h1up = std::make_unique<TH1D>("ratiohist_1up", summaryLabel.c_str(), static_cast<int>(binEdges.size() - 1), binEdges.data());
                std::unique_ptr<TH1> h1down = std::make_unique<TH1D>("ratiohist_1down", summaryLabel.c_str(), static_cast<int>(binEdges.size() - 1), binEdges.data());
                std::unique_ptr<TGraphAsymmErrors> graphRatio;
                if (type == S::ExpectedStatSummary) {
                    graphRatio = TN::divideTGraphErrorsWithTH1(expectedBand.get(), histNominal.get());
                } else if (!unfolded && type == S::MCStatSummary) {
                    graphRatio = TN::divideTGraphErrorsWithTH1(statBand.get(), histNominal.get());
                } else {
                    graphRatio = TN::createUncertaintyBand(histNominal.get(), summaryLabel, TN::join(summaryMap1down.at(type), summaryMap1up.at(type)), !unfolded && type == S::TotalSummary);
                    if (!unfolded && hasUnfoldedSamples && type == S::TotalSummary) {
                        TN::addToBand(graphRatio.get(), expectedBand.get());
                    }
                    graphRatio = TN::divideTGraphErrorsWithTH1(graphRatio.get(), histNominal.get());
                }
                for (int i = 1; i <= hSummary->GetNbinsX(); i++) {
                    const double value = std::max(std::abs(graphRatio->GetErrorYhigh(i - 1)), std::abs(graphRatio->GetErrorYlow(i - 1)));
                    hSummary->SetBinContent(i, value);
                    h1up->SetBinContent(i, graphRatio->GetErrorYhigh(i - 1));
                    h1down->SetBinContent(i, -graphRatio->GetErrorYlow(i - 1));
                }
                for (TH1 *h : {hSummary.get(), h1up.get(), h1down.get()}) {
                    h->SetFillStyle(0);
                    h->SetFillColor(S::summaryColor.at(type));
                    h->SetLineColor(S::summaryColor.at(type));
                    h->SetLineStyle(S::summaryLine.at(type));
                    h->SetLineWidth(2);
                }
                summaryHists.push_back(hSummary.release());
                if (type == S::ExpectedStatSummary || type == S::DataStatSummary) {
                    for (TH1 *h : {h1up.get(), h1down.get()}) {
                        h->SetFillStyle(TN::FillStyle::UncertaintyBandFull);
                        h->SetFillColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel4);
                        h->SetLineWidth(0);
                    }
                } else if (type == S::TotalSummary) {
                    for (TH1 *h : {h1up.get(), h1down.get()}) {
                        h->SetFillStyle(TN::FillStyle::UncertaintyBandFull);
                        h->SetFillColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel2);
                        h->SetLineWidth(0);
                    }
                }
                summaryHists1Up.push_back(h1up.release());
                summaryHists1Down.push_back(h1down.release());
            }
            float sysMax = configMgr->jobConfig()->sysMax();
            if (hist.sysMax > 0 && hist.sysMax != sysMax) {
                sysMax = hist.sysMax;
            }
            summaryHists.front()->SetMinimum(0);
            summaryHists.front()->SetMaximum(sysMax);
            summaryHists1Up.front()->SetMinimum(-sysMax);
            summaryHists1Up.front()->SetMaximum(sysMax);
            summaryHists1Down.front()->SetMinimum(-sysMax);
            summaryHists1Down.front()->SetMaximum(sysMax);

            std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
            TN::draw1D(canvas.get(),
                       summaryHists,
                       "hist",
                       TN::Ratio::Disabled,
                       TN::Quantity::title(hist.quantity, v.channel),
                       "Relative uncertainty",
                       "Ratio",
                       0,
                       0,
                       hist.logx,
                       false,
                       false);
            TN::drawLegend(canvas.get(), summaryHists, TN::Legend::Line, LEGEND_X_SUMMARY, LEGEND_Y_SUMMARY);
            TN::drawLabels(TN::Ratio::Disabled,
                           canvas.get(),
                           configMgr->globalConfig()->publication(),
                           label1.str(),
                           label2.str(),
                           label3.str(),
                           configMgr->globalConfig()->sqrtS(),
                           TN::BaseColor::Black,
                           -1.F,
                           hist.labelsBottom ? -2.F : -1.F); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

            if (!openFiles.contains(baseNameSummary)) {
                canvas->SaveAs((baseNameSummary + ".pdf[").c_str());
                openFiles.insert(baseNameSummary);
            }

            canvas->SaveAs((baseNameSummary + ".pdf").c_str());
            canvas.reset();

            // Theory summary
            if (systematics == S::Theory) {
                std::stringstream label3;
                label3 << "Theory summary";

                std::vector<TH1 *> summaryHists;
                std::vector<TH1 *> summaryHists1up;
                std::vector<TH1 *> summaryHists1down;
                for (const S::SummaryTheory type : S::summaryTypesTheory) {
                    if (!summaryMapTheory1down.contains(type)) {
                        continue;
                    }

                    const std::string summaryLabel = S::summaryToLabelTheory(type);
                    std::unique_ptr<TH1> histRatio = std::make_unique<TH1D>("ratiohist", summaryLabel.c_str(), static_cast<int>(hist.binEdges(options).size() - 1), hist.binEdges(options).data());
                    std::unique_ptr<TH1> histRatio1up = std::make_unique<TH1D>("ratiohist1up", summaryLabel.c_str(), static_cast<int>(hist.binEdges(options).size() - 1), hist.binEdges(options).data());
                    std::unique_ptr<TH1> histRatio1down = std::make_unique<TH1D>("ratiohist1down", summaryLabel.c_str(), static_cast<int>(hist.binEdges(options).size() - 1), hist.binEdges(options).data());
                    std::unique_ptr<TGraphAsymmErrors> graphRatio;
                    graphRatio = TN::createUncertaintyBand(histNominal.get(), summaryLabel, TN::join(summaryMapTheory1down.at(type), summaryMapTheory1up.at(type)), !unfolded && type == S::TheoryTotalSummary);
                    graphRatio = TN::divideTGraphErrorsWithTH1(graphRatio.get(), histNominal.get());
                    for (int i = 1; i <= histRatio->GetNbinsX(); i++) {
                        const double value = std::max(std::abs(graphRatio->GetErrorYhigh(i - 1)), std::abs(graphRatio->GetErrorYlow(i - 1)));
                        const double value1up = std::abs(graphRatio->GetErrorYhigh(i - 1));
                        const double value1down = std::abs(graphRatio->GetErrorYlow(i - 1));
                        histRatio->SetBinContent(i, value);
                        histRatio1up->SetBinContent(i, value1up);
                        histRatio1down->SetBinContent(i, value1down);
                    }
                    for (TH1 *h : {histRatio.get(), histRatio1up.get(), histRatio1down.get()}) {
                        h->SetFillStyle(0);
                        h->SetFillColor(S::summaryColorTheory.at(type));
                        h->SetLineColor(S::summaryColorTheory.at(type));
                        h->SetLineStyle(S::summaryLineTheory.at(type));
                        h->SetLineWidth(2);
                    }
                    summaryHists.push_back(histRatio.release());
                    summaryHists1up.push_back(histRatio1up.release());
                    summaryHists1down.push_back(histRatio1down.release());
                }
                float sysMaxTheory = configMgr->jobConfig()->sysMaxTheory();
                if (hist.sysMaxTheory > 0 && hist.sysMaxTheory != sysMaxTheory) {
                    sysMaxTheory = hist.sysMaxTheory;
                }
                summaryHists.front()->SetMinimum(0);
                summaryHists1up.front()->SetMinimum(0);
                summaryHists1down.front()->SetMinimum(0);
                summaryHists.front()->SetMaximum(sysMaxTheory);
                summaryHists1up.front()->SetMaximum(sysMaxTheory);
                summaryHists1down.front()->SetMaximum(sysMaxTheory);

                canvas = TN::createCanvas(TN::PlotSize::Square);
                TN::draw1D(canvas.get(),
                           summaryHists,
                           "hist",
                           TN::Ratio::Disabled,
                           TN::Quantity::title(hist.quantity, v.channel),
                           "Relative uncertainty",
                           "Ratio",
                           0,
                           0,
                           hist.logx,
                           false,
                           false);
                TN::drawLegend(canvas.get(), summaryHists, TN::Legend::Line, LEGEND_X_SUMMARY, LEGEND_Y_SUMMARY);
                TN::drawLabels(TN::Ratio::Disabled,
                               canvas.get(),
                               configMgr->globalConfig()->publication(),
                               label1.str(),
                               label2.str(),
                               label3.str(),
                               configMgr->globalConfig()->sqrtS(),
                               TN::BaseColor::Black,
                               -1.F,
                               hist.labelsBottom ? -2.F : -1.F); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

                if (!openFiles.contains(baseNameSummary)) {
                    canvas->SaveAs((baseNameSummary + ".pdf[").c_str());
                    openFiles.insert(baseNameSummary);
                }

                canvas->SaveAs((baseNameSummary + ".pdf").c_str());
                canvas.reset();

                canvas = TN::createCanvas(TN::PlotSize::Square);
                TN::draw1D(canvas.get(),
                           summaryHists1up,
                           "hist",
                           TN::Ratio::Disabled,
                           TN::Quantity::title(hist.quantity, v.channel),
                           "Relative uncertainty",
                           "Ratio",
                           0,
                           0,
                           hist.logx,
                           false,
                           false);
                TN::drawLegend(canvas.get(), summaryHists1up, TN::Legend::Line, LEGEND_X_SUMMARY, LEGEND_Y_SUMMARY);
                TN::drawLabels(TN::Ratio::Disabled,
                               canvas.get(),
                               configMgr->globalConfig()->publication(),
                               label1.str(),
                               label2.str(),
                               label3.str() + ", +1 #sigma",
                               configMgr->globalConfig()->sqrtS(),
                               TN::BaseColor::Black,
                               -1.F,
                               hist.labelsBottom ? -2.F : -1.F); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

                if (!openFiles.contains(baseNameSummary)) {
                    canvas->SaveAs((baseNameSummary + ".pdf[").c_str());
                    openFiles.insert(baseNameSummary);
                }

                canvas->SaveAs((baseNameSummary + ".pdf").c_str());
                canvas.reset();

                canvas = TN::createCanvas(TN::PlotSize::Square);
                TN::draw1D(canvas.get(),
                           summaryHists1down,
                           "hist",
                           TN::Ratio::Disabled,
                           TN::Quantity::title(hist.quantity, v.channel),
                           "Relative uncertainty",
                           "Ratio",
                           0,
                           0,
                           hist.logx,
                           false,
                           false);
                TN::drawLegend(canvas.get(), summaryHists1down, TN::Legend::Line, LEGEND_X_SUMMARY, LEGEND_Y_SUMMARY);
                TN::drawLabels(TN::Ratio::Disabled,
                               canvas.get(),
                               configMgr->globalConfig()->publication(),
                               label1.str(),
                               label2.str(),
                               label3.str() + ", -1 #sigma",
                               configMgr->globalConfig()->sqrtS(),
                               TN::BaseColor::Black,
                               -1.F,
                               hist.labelsBottom ? -2.F : -1.F); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

                if (!openFiles.contains(baseNameSummary)) {
                    canvas->SaveAs((baseNameSummary + ".pdf[").c_str());
                    openFiles.insert(baseNameSummary);
                }

                canvas->SaveAs((baseNameSummary + ".pdf").c_str());
                canvas.reset();
            }

            // Symmetric summary
            canvas = TN::createCanvas(TN::PlotSize::Square);
            TN::draw1D(canvas.get(),
                       TN::join(summaryHists1Up, summaryHists1Down),
                       "hist",
                       TN::Ratio::Disabled,
                       TN::Quantity::title(hist.quantity, v.channel),
                       "Relative uncertainty",
                       "Ratio",
                       0,
                       0,
                       hist.logx,
                       false,
                       false);
            const std::vector<TH1 *> legendMain = {summaryHists1Up.begin(), summaryHists1Up.begin() + 2};
            const std::vector<TH1 *> legendSys = TN::join<TH1 *>({summaryHists1Up.begin() + 3, summaryHists1Up.end()}, {summaryHists1Up.begin() + 2, summaryHists1Up.begin() + 3});
            TN::drawLegend(canvas.get(), legendMain, TN::Legend::Fill, LEGEND_X_SUMMARY, LEGEND_Y_SUMMARY);
            TN::drawLegend(canvas.get(), legendSys, TN::Legend::Line, LEGEND_X_SUMMARY_SYMM, LEGEND_Y_SUMMARY_SYMM, 2, TN::Ratio::Disabled, true);
            TN::drawLabels(TN::Ratio::Disabled,
                           canvas.get(),
                           configMgr->globalConfig()->publication(),
                           label1.str(),
                           label2.str(),
                           label3.str(),
                           configMgr->globalConfig()->sqrtS(),
                           TN::BaseColor::Black,
                           -1.F,
                           hist.labelsBottom ? -2.F : -1.F); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

            canvas->SaveAs((baseNameSummary + ".pdf").c_str());
        }

        std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
        for (const std::string &fileName : openFiles) {
            canvas->SaveAs((fileName + ".pdf]").c_str());
        }
    }

    return 0;
}
