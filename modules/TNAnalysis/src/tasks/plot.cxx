#include "plot/Plot.h"
#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/QuantityRange.h"
#include "common/SystematicsHelpers.h"
#include "common/ToolHelpers.h"
#include "common/Variation.h"
#include "common/enums/Colors.h"
#include "common/enums/Config.h"
#include "common/enums/Plotting.h"
#include "common/enums/Systematics.h"
#include "common/enums/WorkingPoints.h"
#include "common/errors/ConfigError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/H1D.h"
#include "common/histograms/Helpers.h"
#include "common/histograms/Source.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "config/UnfoldingConfig.h"
#include "fill/SystematicsManager.h"
#include "latex/Tables.h"
#include "plot/Comparison.h"
#include "plot/Elements.h"
#include "plot/Errors.h"
#include "plot/PlotConstants.h"
#include "plot/Setup.h"
#include "tools/SimpleFit.h"

#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <THStack.h>
#include <TKey.h>
#include <TObject.h>

#include <docopt/docopt_value.h>

#include <libs/json.hpp>

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis plot

Usage:
  tn_plot <config> <metadata> <inputFolder> <outputBase> <outputPlots> <outputLatex> [--systematics <sys>] [--no-fakes] [-m=<mode> | --mode=<mode>] [-o | --overlay] [--significance] [-f | --fit] [--fit-input <path>] [--scale] [--no-pub] [--archive]
  tn_plot (-h | --help)
  tn_plot --version

Options:
  -h --help              Show help screen.
     --version           Show version.
     --no-fakes          Disable fakes processing.
     --systematics SYS   Systematics variation [default: nominal].
  -m --mode MODE         Custom plotting mode, 'diag/diagnostics', 'sysonly', 'noalternatives/noalt' or 'truth'.
  -o --overlay           Overlay signal.
     --significance      Plot signal significance.
  -f --fit               Make simple fit.
     --fit-input <path>  Enable information from the fit in path [default: ].
     --scale             Enable scaling from config.
     --no-pub            Do not add publication label.
     --archive           Generate json metadata and individual plots.
)";
} // namespace

namespace TNAnalysis
{

void addHistogram(json *j,
                  const Histograms::H1D &histogram,
                  const Variation &variation)
{
    json &hist = j->emplace_back(json::object());
    hist.emplace("name", histogram.name);
    hist.emplace("channel", LeptonChannel::id(variation.channel));
    hist.emplace("sign", LeptonSign::string(variation.sign));
    hist.emplace("quantity", Quantity::name(histogram.quantity));
    hist.emplace("label", Quantity::latex(histogram.quantity));
    hist.emplace("logy", histogram.logy);
}

void generateMetadata(json *j,
                      const ConfigManager *cfgMgr,
                      const Variation &variation)
{
    auto [metaIt, metaStatus] = j->emplace("metadata", json::object());
    auto &metadata = *metaIt;

    auto [objectIt, objectStatus] = metadata.emplace("object_definition", json::object());
    auto &objectDefinition = *objectIt;
    objectDefinition.emplace("jet_pt_min", cfgMgr->globalConfig()->jetPtMin());
    objectDefinition.emplace("jet_eta_max", cfgMgr->globalConfig()->jetEtaMax());
    objectDefinition.emplace("electron_pt_min", cfgMgr->globalConfig()->electronPtMin());
    objectDefinition.emplace("electron_ID_loose", ElectronID::string(cfgMgr->globalConfig()->electronIdTight()));
    objectDefinition.emplace("electron_ID_tight", ElectronID::string(cfgMgr->globalConfig()->electronIdTight()));
    objectDefinition.emplace("electron_isolation", ElectronIsolation::string(cfgMgr->globalConfig()->electronIsolation()));
    objectDefinition.emplace("muon_pt_min", cfgMgr->globalConfig()->muonPtMin());
    objectDefinition.emplace("muon_reco_loose", MuonReco::string(cfgMgr->globalConfig()->muonRecoTight()));
    objectDefinition.emplace("muon_reco_tight", MuonReco::string(cfgMgr->globalConfig()->muonRecoTight()));
    objectDefinition.emplace("muon_isolation", MuonIsolation::string(cfgMgr->globalConfig()->muonIsolation()));
    objectDefinition.emplace("flavour_tagging", FlavourTagging::string(cfgMgr->globalConfig()->flavourTagging(), cfgMgr->globalConfig()->flavourTaggingEff()));
    objectDefinition.emplace("hadronic_W", HadronicWEstimation::string(cfgMgr->jobConfig()->hadronicWEstimationMode()));
    objectDefinition.emplace("hadronic_top", HadronicTopEstimation::string(cfgMgr->jobConfig()->hadronicTopEstimationMode()));
    objectDefinition.emplace("ttbar_reweighting", TTbarReweighting::string(cfgMgr->jobConfig()->ttbarReweightingMode()));

    auto [selectionIt, selectionStatus] = metadata.emplace("selection", json::array());
    auto &selection = *selectionIt;
    if (cfgMgr->jobConfig()->minJets() > 0 || cfgMgr->jobConfig()->maxJets() != -1) {
        json &rangeObj = selection.emplace_back(json::object());
        rangeObj.emplace("quantity", Quantity::name(Quantity::NJets));
        rangeObj.emplace("label", Quantity::latex(Quantity::NJets));
        rangeObj.emplace("lower", cfgMgr->jobConfig()->minJets() == 0 ? DBL_MIN : cfgMgr->jobConfig()->minJets());
        rangeObj.emplace("upper", cfgMgr->jobConfig()->maxJets() == -1 ? DBL_MAX : cfgMgr->jobConfig()->maxJets());
        rangeObj.emplace("inversed", false);
    }
    for (const Quantity::Range &range : variation.ranges) {
        json &rangeObj = selection.emplace_back(json::object());
        rangeObj.emplace("quantity", Quantity::name(range.quantity));
        rangeObj.emplace("label", Quantity::latex(range.quantity));
        rangeObj.emplace("lower", range.lower);
        rangeObj.emplace("upper", range.upper);
        rangeObj.emplace("inversed", range.inversed);
        rangeObj.emplace("optional", range.optional);
    }
}

std::vector<std::unique_ptr<THStack>> processSystematics(const std::set<Systematics::Info> &systematicsSet,
                                                         const THStack *nominalStack,
                                                         std::unordered_map<std::string, std::unique_ptr<THStack>> &sysStacks)
{
    std::vector<std::unique_ptr<THStack>> stacks;
    for (const Systematics::Info &sys : systematicsSet) {
        if (!sysStacks.contains(sys.name + "__1up")) {
            continue;
        }

        std::unique_ptr<THStack> stack1up = std::move(sysStacks.at(sys.name + "__1up"));
        if (sys.symmetrize) {
            stacks.emplace_back(Systematics::symmetrize(nominalStack, stack1up.get()));
            continue;
        }

        std::unique_ptr<THStack> stack1down = std::move(sysStacks.at(sys.name + "__1down"));
        if (sys.delta && !sys.deltaName.empty() && sysStacks.contains(sys.deltaName + "__1up")) {
            stacks.emplace_back(Systematics::delta(nominalStack, sysStacks.at(sys.deltaName + "__1up").get(), stack1up.get()));
            stacks.emplace_back(Systematics::delta(nominalStack, sysStacks.at(sys.deltaName + "__1down").get(), stack1down.get()));
            continue;
        }

        stacks.emplace_back(std::move(stack1up));
        stacks.emplace_back(std::move(stack1down));
    }

    return stacks;
}

} // namespace TNAnalysis

int main(int argc, char **argv) // NOLINT(bugprone-exception-escape)
{
    namespace TN = TNAnalysis;

    std::string config;
    std::string metadata;
    std::string inputFolder;
    std::string outputBase;
    std::string outputPlots;
    std::string outputLatex;
    std::string plotMode;
    bool overlaySignal{false};
    bool noFakes{false};
    TN::Systematics::Type systematics = TN::Systematics::Unknown;
    TN::SignificancePlot::Type significance{TN::SignificancePlot::Disabled};
    std::string fitInput;
    bool enableFit{false};
    bool enableScaling{false};
    bool noPublicationLabel{false};
    bool archive{false};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        metadata = args["<metadata>"].asString();
        inputFolder = args["<inputFolder>"].asString();
        outputBase = args["<outputBase>"].asString();
        outputPlots = args["<outputPlots>"].asString();
        outputLatex = args["<outputLatex>"].asString();
        plotMode = args["--mode"].asString();
        overlaySignal = args["--overlay"].asBool();
        noFakes = args["--no-fakes"].asBool();
        if (args["--significance"].asBool()) {
            significance = TN::SignificancePlot::IntegratedSignificance;
        }
        std::vector<std::string> systematicsArgument = TN::stringSplit(args["--systematics"].asString(), '.');
        systematics = TN::Systematics::typeToEnum(systematicsArgument.front());
        fitInput = args["--fit-input"].asString();
        enableFit = args["--fit"].asBool();
        enableScaling = args["--scale"].asBool();
        noPublicationLabel = args["--no-pub"].asBool();
        archive = args["--archive"].asBool();
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    // Systematics
    if (systematics == TN::Systematics::Unknown) {
        return TN::returnError(TN::ConfigError::UnknownSystematics);
    }

    const bool truthMode = plotMode.find("truth") != std::string::npos;
    const bool disableAlternatives = plotMode.find("noalt") != std::string::npos;
    const bool sysOnly = plotMode.find("sysonly") != std::string::npos;
    const bool diagnostics = plotMode.find("diag") != std::string::npos;
    const bool fullSys = plotMode.find("full") != std::string::npos;

    // Global configuration
    TN::setupPlotting();

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(config, "", TN::Config::Plot);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

    const std::string jobLabel = configMgr->jobConfig()->label();
    if (noPublicationLabel) {
        configMgr->globalConfig()->setPublication(TN::Publication::NoLabel);
    }
    const TN::Publication::Type publication = configMgr->globalConfig()->publication();
    if (publication == TN::Publication::NoLabel && significance != TN::SignificancePlot::Disabled) {
        significance = TN::SignificancePlot::Significance;
    }

    noFakes = noFakes || configMgr->globalConfig()->truthMode() == TN::Truth::AllMC;
    const bool readData = (!truthMode && !configMgr->jobConfig()->blinded()) || !noFakes;
    const bool fakeComposition = !noFakes && configMgr->globalConfig()->truthMode() == TN::Truth::FakeOnly;
    const double fakeError = configMgr->globalConfig()->fakeError();
    TN::Histograms::Options options;
    options.disableOverflow = configMgr->jobConfig()->disableOverflow();
    options.divideByBinWidth = configMgr->jobConfig()->divideByBinWidth();
    options.removeLastBin = configMgr->unfolding()->removeOverflowBin();
    TN::Histograms::Options optionsLine = options;
    optionsLine.lineOnly = true;
    std::vector<TN::Histograms::Source> predictions = configMgr->jobConfig()->samples();
    std::vector<TN::Histograms::Source> signals;
    if (overlaySignal || configMgr->jobConfig()->signalMC()) {
        if (publication == TN::Publication::Internal || publication == TN::Publication::SimulationInternal) {
            signals = configMgr->jobConfig()->signals(false);
        } else {
            signals = configMgr->jobConfig()->signals(true);
        }
    }
    TN::Histograms::Source data = TN::JobConfig::data();

    // Check for samples size
    if (predictions.empty() && signals.empty()) {
        return TN::returnError(TN::ConfigError::NoSamplesConfigured);
    }

    // Disable alternatives if requested
    if (disableAlternatives) {
        for (auto it = predictions.begin(); it != predictions.end();) {
            if (!it->sample->alternativeTo.empty()) {
                it = predictions.erase(it);
            } else {
                it->sample->alternative = false;
                ++it;
            }
        }
    }

    if (!fitInput.empty()) {
        std::cout << "Using information from the fit: " << fitInput << "\n\n";
    }

    int status{};
    std::unique_ptr<TFile> inMetadata = TN::FS::openFile(metadata, &status);
    if (status != 0) {
        return status;
    }
    if (readData) {
        TN::FS::openFiles(&data, inputFolder, systematics != TN::Systematics::Nominal, false, &status);
    }

    std::vector<size_t> fit;
    size_t fakesIndex{};
    std::vector<std::string> alternatives;
    std::unordered_map<std::string, std::string> alternativesSuffixes;
    std::unordered_map<std::string, int16_t> alternativesLineColor;
    std::unordered_map<std::string, int16_t> alternativesFillColor;
    std::string alternativeBase;
    for (size_t i = 0; i < predictions.size(); i++) {
        if (enableFit && predictions[i].fit) {
            fit.push_back(i);
        }

        if (predictions[i].sample->id == "fakes") {
            fakesIndex = i;
            continue;
        }

        TN::FS::openFiles(&predictions[i], inputFolder, systematics != TN::Systematics::Nominal, truthMode, &status);

        if (!predictions[i].sample->alternativeTo.empty()) {
            if (!alternativeBase.empty() && alternativeBase != predictions[i].sample->alternativeTo) {
                return TN::returnError(TN::ConfigError::OnlyOneAlternativeBaseAllowed);
            }
            if (alternativeBase.empty()) {
                alternativeBase = predictions[i].sample->alternativeTo;
            }
            alternatives.push_back(predictions[i].sample->id);
            alternativesSuffixes.emplace(predictions[i].sample->id, predictions[i].sample->alternativeSuffix);
            alternativesFillColor.emplace(predictions[i].sample->id, predictions[i].sample->colorFill);
            alternativesLineColor.emplace(predictions[i].sample->id, predictions[i].sample->colorLine);
        }
    }
    if (alternatives.empty()) {
        alternatives.emplace_back("");
    } else {
        alternatives.insert(alternatives.begin(), alternativeBase);
        for (const TN::Histograms::Source &source : predictions) {
            if (source.sample->id == alternativeBase) {
                alternativesSuffixes.emplace(alternativeBase, source.sample->alternativeSuffix);
                alternativesFillColor.emplace(alternativeBase, source.sample->colorFill);
                alternativesLineColor.emplace(alternativeBase, source.sample->colorLine);
                break;
            }
        }
    }
    if (truthMode) {
        for (auto it = predictions.begin(); it != predictions.end();) {
            if (it->files.empty()) {
                it = predictions.erase(it);
            } else {
                ++it;
            }
        }
    }

    for (TN::Histograms::Source &source : signals) {
        TN::FS::openFiles(&source, inputFolder, systematics != TN::Systematics::Nominal, false, &status);
    }

    if (status != 0) {
        return status;
    }

    // Make sure we do not use double ratio in case we do not have alternatives or signal
    bool disableDoubleRatio{};
    if (signals.empty()) {
        if (disableAlternatives || alternatives.size() == 1) {
            disableDoubleRatio = true;
        }
    }

    // Load histograms
    const std::vector<TN::Histograms::H1D> &histograms = configMgr->jobConfig()->histograms1D({}, false, systematics != TN::Systematics::Nominal || sysOnly, disableDoubleRatio);

    // Initialize systematics
    auto sysMgr = std::make_unique<TN::SystematicsManager>(configMgr.get(), systematics, inMetadata.get());
    if (systematics == TN::Systematics::Total || systematics == TN::Systematics::Theory) {
        sysMgr->loadFinalTheorySet(predictions);
    }
    if (systematics == TN::Systematics::Total) {
        sysMgr->loadAdditionalSystematicsSet(predictions);
    }
    std::set<TN::Systematics::Info> systematicsSetAll = TN::Systematics::filteredSet(sysMgr->getSet(systematics));
    const std::set<TN::Systematics::Info> systematicsSet = TN::Systematics::completeSet(systematicsSetAll, systematics);
    systematicsSetAll.insert(*sysMgr->getSet(TN::Systematics::Nominal).begin());

    // Now close the metadata file
    inMetadata->Close();
    inMetadata.reset();

    // Helpers
    const size_t printIndex = fakeComposition ? 6 : 1;
    const std::vector<TN::Quantity::Range> &nominalRanges = configMgr->jobConfig()->variations()[0].ranges;

    // Plot suffix
    std::string plotSuffix;
    if (configMgr->jobConfig()->blinded()) {
        plotSuffix.append("_blinded");
    }
    if (enableFit) {
        plotSuffix.append("_fitted");
    }
    if (enableScaling) {
        plotSuffix.append("_scaled");
    }
    if (truthMode) {
        plotSuffix.append("_truth");
    }
    if (disableAlternatives) {
        plotSuffix.append("_noalt");
    }
    if (fullSys) {
        plotSuffix.append("_full");
    }
    if (systematics != TN::Systematics::Nominal) {
        plotSuffix.append("_sys");
    }

    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        if (v.truthMatch) {
            continue;
        }

        std::string variationNameFit = !configMgr->jobConfig()->exportId().empty() ? configMgr->jobConfig()->exportId() : configMgr->id();
        if (!v.name.empty()) {
            variationNameFit += "_" + TN::replaceAll(TN::replaceAll(v.name, "_nominal", ""), "_matched", "");
        }

        std::vector<double> scales;
        if (enableScaling) {
            fit.clear();
            for (size_t i = 0; i < predictions.size(); i++) {
                const std::string scaleId = configMgr->jobConfig()->getSampleCustomName(predictions[i].sample->id, v.channel);
                const double scale = configMgr->jobConfig()->getSampleScale(scaleId);
                if (scale != 1) {
                    fit.push_back(i);
                    scales.push_back(scale);
                }
            }
        }
        const std::string vPrefix = !v.name.empty() ? v.name + "_" : "";
        std::string vName = configMgr->id();
        if (!v.name.empty()) {
            vName += "_" + v.name;
        }

        // Make final json
        json finalJson = json::object();
        json histogramsJson = json::array();

        // Diagnostics
        std::unordered_map<std::string, double> maxFraction;
        std::unordered_map<std::string, std::pair<double, std::string>> maxFractionPerBin;

        const std::string baseName = std::string(outputBase).append("/").append(vName).append(plotSuffix);
        bool outputFileOpen{};
        unsigned int k{};
        for (const TN::Histograms::H1D &hist : histograms) {
            if (hist.variation != &v) {
                continue;
            }

            if (hist.fit) {
                if (!enableFit || fit.empty()) {
                    continue;
                }
            }

            if (truthMode && TN::Quantity::isTruth(hist.quantity)) {
                continue;
            }

            // TODO(tadej): Make this configurable
            if (!fitInput.empty() && hist.name.find("unfolding") == std::string::npos) {
                continue;
            }

            std::cout << "=== " << hist.name << '\n';

            std::unique_ptr<TH1> nominalData;
            std::vector<std::unique_ptr<TH1>> histCache;
            std::unordered_map<std::string, std::vector<TH1 *>> nominalMC;
            std::unordered_map<std::string, std::unique_ptr<THStack>> nominalStacks;
            std::unordered_map<std::string, std::unordered_map<std::string, std::unique_ptr<THStack>>> sysStacks;
            std::vector<std::unique_ptr<TH1>> signalHists;

            for (const std::string &alternative : alternatives) {
                nominalMC.emplace(alternative, std::vector<TH1 *>());
                nominalStacks.emplace(alternative, nullptr);
                sysStacks.emplace(alternative, std::unordered_map<std::string, std::unique_ptr<THStack>>());
            }

            for (const TN::Systematics::Info &sys : systematicsSetAll) {
                if (sys.withoutSource || (!fullSys && TN::Systematics::isSignalTheory(sys))) {
                    continue;
                }

                const std::string &tree = sys.name;
                const std::string nominalTree = std::string(TN::Systematics::TreeNominal);
                const std::string dataTree = TN::Systematics::dataTree(tree);

                if (!truthMode && !fakeComposition && !configMgr->jobConfig()->blinded() && tree == TN::Systematics::TreeNominal) {
                    nominalData = hist.retrieveAndProcess(data, options, dataTree);

                    if (k == printIndex) {
                        std::cout << v.name << " - Data count: " << nominalData->Integral() << '\n';
                    }
                }

                std::unordered_map<std::string, std::unique_ptr<THStack>> stacks;
                for (const std::string &alternative : alternatives) {
                    stacks.emplace(alternative, std::make_unique<THStack>(("stack" + alternative).c_str(), ""));
                }

                std::unordered_map<std::string, std::unique_ptr<TH1>> fakeHists;
                if (!noFakes) {
                    for (const std::string &alternative : alternatives) {
                        auto tmp = hist.retrieveAndProcess(data, options, dataTree, "fakes");
                        tmp->SetName(TN::replaceAll(tmp->GetName(), "data", "fakes").c_str());
                        if (fakeComposition) {
                            tmp->SetTitle("DD fakes");
                        }
                        fakeHists.emplace(alternative, std::move(tmp));
                    }

                    for (const TN::Histograms::Source &source : predictions) {
                        if (source.sample->id == "fakes") {
                            for (auto &[_, fhist] : fakeHists) {
                                fhist->SetTitle(source.sample->label.c_str());
                                fhist->SetFillColor(source.sample->colorFill);
                                fhist->SetLineColor(source.sample->colorLine);
                            }
                            continue;
                        }

                        if (source.sample->alternative) {
                            fakeHists[source.sample->id]->Add(hist.retrieveAndProcess(source, options, dataTree, "fakes").get(), -1);
                        } else {
                            for (auto &[_, fhist] : fakeHists) {
                                fhist->Add(hist.retrieveAndProcess(source, options, dataTree, "fakes").get(), -1);
                            }
                        }
                    }

                    for (auto &[_, fhist] : fakeHists) {
                        TN::Histograms::processFakeUncertainty(fakeError, fhist.get());
                    }

                    if (alternatives.size() == 1) {
                        auto f = std::ranges::find(fit, fakesIndex);
                        if (!scales.empty() && f != fit.end()) {
                            fakeHists[""]->Scale(scales[f - fit.begin()]);
                        }
                    }

                    if (tree == TN::Systematics::TreeNominal && k == printIndex) {
                        for (auto &[alternative, fhist] : fakeHists) {
                            std::cout << v.name << " - Fakes"
                                      << (alternative.empty() ? " count" : " " + alternativesSuffixes[alternative]) << ": "
                                      << fhist->Integral() << '\n';
                        }
                    }
                }

                for (size_t i = 0; i < predictions.size(); i++) {
                    if (predictions[i].sample->id == "fakes") {
                        if (noFakes) {
                            continue;
                        }

                        for (const std::string &alternative : alternatives) {
                            stacks[alternative]->Add(fakeHists[alternative].get());

                            if (tree == TN::Systematics::TreeNominal) {
                                nominalMC[alternative].emplace_back(fakeHists[alternative].get());
                                histCache.emplace_back(std::move(fakeHists[alternative]));
                            } else {
                                fakeHists[alternative].release()->SetBit(kCanDelete);
                            }
                        }

                        continue;
                    }

                    std::string currentSuffix = TN::Systematics::validTheorySys(sys, predictions[i].sample.get()) ? hist.suffix : "";
                    currentSuffix = TN::replaceAll(currentSuffix, "_log", "");
                    currentSuffix = TN::replaceAll(currentSuffix, "log", "");
                    const std::string sampleTree = TN::Systematics::sampleTree(tree, sys, predictions[i].sample.get());
                    std::unique_ptr<TH1> tmp = hist.retrieveAndProcess(predictions[i], options, sampleTree, currentSuffix);
                    if (predictions[i].sample->hasNormalizedSys) {
                        if (!fitInput.empty()) {
                            std::string sysFromFit = sys.name;
                            if (sampleTree == TN::Systematics::TreeNominal) {
                                sysFromFit = sampleTree;
                            }
                            if (sys.type == TN::Systematics::FakeFactors || sys.type == TN::Systematics::WMassVar) {
                                sysFromFit = TN::Systematics::TreeNominal;
                            }

                            // Read the JSON config file
                            const std::string jsonFile = std::string(fitInput)
                                                             .append("/Systematics_")
                                                             .append(variationNameFit)
                                                             .append("_")
                                                             .append(TN::Quantity::name(hist.quantity, "unfolding"))
                                                             .append("_")
                                                             .append(predictions[i].sample->id)
                                                             .append("_Post.json");

                            std::ifstream inputStream(jsonFile);
                            if (!inputStream.is_open()) {
                                std::cerr << jsonFile << '\n';
                                return TN::returnError(TN::ConfigError::ConfigurationLoadError);
                            }

                            json yields;
                            try {
                                inputStream >> yields;
                            } catch (...) {
                                return TN::returnError(TN::ConfigError::ConfigurationLoadError);
                            }

                            if (!yields.is_object()) {
                                return TN::returnError(TN::ConfigError::ConfigurationLoadError);
                            }

                            if (!yields.contains(sysFromFit)) {
                                std::cerr << "Missing systematic " << sysFromFit << " in " << jsonFile << '\n';
                                return TN::returnError(TN::ConfigError::ConfigurationLoadError);
                            }

                            std::vector<double> values = yields[sysFromFit].get<std::vector<double>>();
                            if (values.empty()) {
                                std::cerr << "Missing systematic " << sysFromFit << " in " << jsonFile << '\n';
                                return TN::returnError(TN::ConfigError::ConfigurationLoadError);
                            }

                            if (sys.type == TN::Systematics::WMassVar) {
                                const std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(predictions[i], options, nominalTree);
                                for (int i = 1; i <= tmp->GetNbinsX(); i++) {
                                    tmp->SetBinContent(i, values[i] * tmp->GetBinContent(i) / tmpNominal->GetBinContent(i));
                                }
                            } else {
                                for (int i = 1; i <= tmp->GetNbinsX(); i++) {
                                    tmp->SetBinContent(i, values[i]);
                                }
                            }
                        } else if (sys.type != TN::Systematics::Theory || sys.category != TN::Systematics::TheoryCrossSection) {
                            const std::unique_ptr<TH1> tmpNominal = hist.retrieveAndProcess(predictions[i], options, dataTree);
                            tmp->Scale(tmpNominal->Integral() / tmp->Integral());
                        }
                    }

                    auto f = std::ranges::find(fit, i);
                    if (!scales.empty() && f != fit.end()) {
                        tmp->Scale(scales[f - fit.begin()]);
                    }

                    if (tmp->Integral() == 0) {
                        continue;
                    }

                    if (predictions[i].sample->alternative) {
                        if (alternatives.size() > 1) {
                            tmp->SetFillColor(0);
                        }
                        stacks[predictions[i].sample->id]->Add(tmp.get());
                    } else {
                        for (auto &[_, stack] : stacks) {
                            stack->Add(tmp.get());
                        }
                    }

                    if (tree == TN::Systematics::TreeNominal) {
                        if (predictions[i].sample->alternative) {
                            if (k == printIndex) {
                                std::cout << v.name << " - " << predictions[i].sample->label << ": "
                                          << tmp->Integral() << '\n';
                            }
                            nominalMC[predictions[i].sample->id].emplace_back(tmp.get());
                            histCache.emplace_back(std::move(tmp));
                        } else {
                            for (auto &[_, list] : nominalMC) {
                                list.emplace_back(tmp.get());
                            }
                            histCache.emplace_back(std::move(tmp));
                        }
                    } else {
                        tmp.release()->SetBit(kCanDelete);
                    }
                }

                if (!noFakes && fakeComposition) {
                    nominalData = std::move(fakeHists[alternatives[0]]);
                }

                if (tree == TN::Systematics::TreeNominal) {
                    size_t c{};
                    for (const TN::Histograms::Source &source : signals) {
                        signalHists.emplace_back(hist.retrieveAndProcess(source, optionsLine, tree));
                        if (publication != TN::Publication::Internal && publication != TN::Publication::SimulationInternal) {
                            signalHists.back()->SetLineColor(TN::LINE_COLORS[c]);
                            signalHists.back()->SetLineWidth(3);
                        }

                        if (k == printIndex) {
                            for (auto &[alternative, stack] : stacks) {
                                if (stack->GetMaximum() <= 0) {
                                    continue;
                                }
                                auto *histAll = dynamic_cast<TH1 *>(stack->GetStack()->Last());
                                std::unique_ptr<TH1> cutFlowWeighted = TN::Histograms::retrieveCutflow(source, tree, vPrefix + "cutflow_fill_weighted");

                                std::cout << v.name << " - Signal count, " << source.sample->id << ": " << signalHists.back()->Integral() / source.sample->scale;
                                std::cout << ", sig=" << signalHists.back()->Integral() / source.sample->scale / std::sqrt(histAll->Integral());
                                std::cout << ", eff=" << cutFlowWeighted->GetBinContent(cutFlowWeighted->GetNbinsX()) / cutFlowWeighted->GetBinContent(1);
                                if (!alternative.empty()) {
                                    std::cout << " " << alternativesSuffixes[alternative];
                                }
                                std::cout << '\n';
                            }
                        }

                        c++;
                    }
                }

                if (tree == TN::Systematics::TreeNominal) {
                    if (k == printIndex) {
                        for (auto &[alternative, stack] : stacks) {
                            if (stack->GetMaximum() <= 0) {
                                continue;
                            }
                            auto *histAll = dynamic_cast<TH1 *>(stack->GetStack()->Last());
                            std::cout << v.name << " - Total MC"
                                      << (alternative.empty() ? " count" : " " + alternativesSuffixes[alternative]) << ": "
                                      << histAll->Integral() << '\n';
                        }
                    }

                    for (auto &[alternative, stack] : stacks) {
                        nominalStacks[alternative] = std::move(stack);
                    }
                } else {
                    for (auto &[alternative, stack] : stacks) {
                        sysStacks[alternative].emplace(tree, std::move(stack));
                    }
                }

                if (tree == TN::Systematics::TreeNominal && k == printIndex) {
                    // Write out yields summary
                    const std::string latexBase = std::string(outputLatex).append("/").append(vPrefix);

                    // Write out cutflow summaries
                    std::unique_ptr<TH1> cutFlow;
                    std::unique_ptr<TH1> cutFlowWeighted;
                    if (!truthMode && !configMgr->jobConfig()->blinded()) {
                        cutFlow = retrieveCutflow(data, dataTree, vPrefix + "cutflow_fill");
                        cutFlowWeighted = retrieveCutflow(data, dataTree, vPrefix + "cutflow_fill_weighted");
                        TN::tableCutflow(v.channel, v.sign, latexBase + "cutflow", "data", cutFlow.get(), cutFlowWeighted.get());
                    }

                    for (const TN::Histograms::Source &source : predictions) {
                        if (source.sample->id == "fakes") {
                            continue;
                        }

                        cutFlow = retrieveCutflow(source, tree, vPrefix + "cutflow_fill");
                        cutFlowWeighted = retrieveCutflow(source, tree, vPrefix + "cutflow_fill_weighted");
                        TN::tableCutflow(v.channel, v.sign, latexBase + "cutflow", source.sample->id, cutFlow.get(), cutFlowWeighted.get());
                    }

                    for (const TN::Histograms::Source &source : signals) {
                        cutFlow = retrieveCutflow(source, tree, vPrefix + "cutflow_fill");
                        cutFlowWeighted = retrieveCutflow(source, tree, vPrefix + "cutflow_fill_weighted");
                        TN::tableCutflow(v.channel, v.sign, latexBase + "cutflow", source.sample->id, cutFlow.get(), cutFlowWeighted.get());
                    }
                }
            }

            bool emptyHist = false;
            for (auto &[_, stack] : nominalStacks) {
                if (stack->GetMaximum() <= 0) {
                    emptyHist = true;
                    break;
                }
            }

            if (emptyHist) {
                continue;
            }

            if (enableFit && hist.fit && alternatives.size() == 1) {
                std::cout << "Fitting ...\n";
                auto min = std::make_unique<TN::SimpleFit>(std::move(nominalMC[""]), std::move(nominalData), fit);
                scales = min->results();
            } else {
                // Background fractions
                if (diagnostics && !hist.logyAuto && !TN::Quantity::isTruth(hist.quantity)) {
                    for (auto &[alternative, stack] : nominalStacks) {
                        std::string quantityName = TN::Quantity::name(hist.quantity);
                        if (!hist.suffix.empty()) {
                            quantityName.append("_").append(hist.suffix);
                        }
                        std::cout << "=== " << quantityName << " " << alternative << '\n';
                        auto *hTotal = dynamic_cast<TH1 *>(stack->GetStack()->Last());
                        const double integral = hTotal->Integral();
                        for (const TH1 *h : nominalMC[alternative]) {
                            const std::string sample = TN::replaceAll(h->GetName(), v.name + "_" + quantityName + "_", "");
                            double maxFractionSample{};
                            for (int i = 1; i <= h->GetNbinsX(); i++) {
                                const double fraction = h->GetBinContent(i) / hTotal->GetBinContent(i);
                                maxFractionSample = std::max(maxFractionSample, fraction);
                            }
                            const double fraction = h->Integral() / integral;
                            std::cout << fraction << '\t' << maxFractionSample << '\t' << sample << '\n';

                            if (!maxFraction.contains(sample)) {
                                maxFraction[sample] = 0;
                            }

                            if (alternative == alternativeBase) {
                                maxFraction[sample] = std::max(maxFraction[sample], h->Integral() / integral);
                                if (maxFractionSample > maxFractionPerBin[sample].first) {
                                    std::string distributionName = std::string(quantityName).append("+").append(alternative);
                                    maxFractionPerBin[sample] = std::make_pair(maxFractionSample, std::move(distributionName));
                                }
                            }
                        }
                        std::cout << '\n';
                    }
                }

                const bool labelledHist = TN::Quantity::isLabelled(hist.quantity);
                if (labelledHist) {
                    bool labelledValid{true};
                    for (auto &[_, stack] : nominalStacks) {
                        if (stack->GetNhists() == 0) {
                            labelledValid = false;
                            continue;
                        }

                        auto *h = dynamic_cast<TH1 *>(stack->GetStack()->Last());
                        const double scale = 1. / h->Integral();
                        for (TObject *obj : *stack->GetStack()) {
                            dynamic_cast<TH1 *>(obj)->Scale(scale);
                        }
                    }
                    if (!labelledValid) {
                        continue;
                    }
                }
                if (configMgr->jobConfig()->normalized()) {
                    for (auto &[_, stack] : nominalStacks) {
                        if (stack->GetNhists() == 0) {
                            continue;
                        }

                        auto *h = dynamic_cast<TH1 *>(stack->GetStack()->Last());
                        const double scale = 1. / h->Integral();
                        for (TObject *obj : *stack->GetStack()) {
                            dynamic_cast<TH1 *>(obj)->Scale(scale);
                        }
                    }
                    for (auto &[_, stacks] : sysStacks) {
                        for (auto &[_, stack] : stacks) {
                            if (stack->GetNhists() == 0) {
                                continue;
                            }

                            auto *h = dynamic_cast<TH1 *>(stack->GetStack()->Last());
                            const double scale = 1. / h->Integral();
                            for (TObject *obj : *stack->GetStack()) {
                                dynamic_cast<TH1 *>(obj)->Scale(scale);
                            }
                        }
                    }
                    // data
                    if (nominalData != nullptr) {
                        nominalData->Scale(1. / nominalData->Integral());
                    }
                }

                std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> expectedBands;
                std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> uncertaintyBands;
                for (const std::string &alternative : alternatives) {
                    if (!labelledHist && configMgr->jobConfig()->blinded()) {
                        const std::unique_ptr<TH1> histNominalPseudoData = TN::Systematics::pseudoData(nominalStacks[alternative].get());
                        expectedBands[alternative] = TN::createUncertaintyBand({histNominalPseudoData.get()}, "Expected", true);
                        if (alternatives.size() > 1) {
                            expectedBands[alternative]->SetMarkerColor(alternativesLineColor[alternative]);
                            expectedBands[alternative]->SetLineColor(alternativesLineColor[alternative]);
                            expectedBands[alternative]->SetFillColor(alternativesFillColor[alternative]);
                        }
                    } else {
                        expectedBands[alternative] = nullptr;
                    }
                    if (labelledHist) {
                        uncertaintyBands[alternative] = nullptr;
                    } else if (!sysStacks[alternative].empty()) {
                        uncertaintyBands[alternative] = TN::createUncertaintyBand(nominalStacks[alternative].get(), fullSys ? "Full unc." : "Unc.", TN::processSystematics(systematicsSet, nominalStacks[alternative].get(), sysStacks[alternative]), true);
                        if (alternatives.size() > 1) {
                            uncertaintyBands[alternative]->SetMarkerColor(alternativesLineColor[alternative]);
                            uncertaintyBands[alternative]->SetLineColor(alternativesLineColor[alternative]);
                            uncertaintyBands[alternative]->SetFillColor(alternativesFillColor[alternative]);
                        }
                    } else {
                        uncertaintyBands[alternative] = TN::createUncertaintyBand(nominalStacks[alternative].get(), "MC Stat.", true);
                        if (alternatives.size() > 1) {
                            uncertaintyBands[alternative]->SetMarkerColor(alternativesLineColor[alternative]);
                            uncertaintyBands[alternative]->SetLineColor(alternativesLineColor[alternative]);
                            uncertaintyBands[alternative]->SetFillColor(alternativesFillColor[alternative]);
                        }
                    }
                }
                for (size_t i = 0; i < alternatives.size(); i++) {
                    if (uncertaintyBands[alternatives[i]] != nullptr) {
                        if (i % 2 == 0) {
                            uncertaintyBands[alternatives[i]]->SetFillStyle(TN::FillStyle::UncertaintyBandMirrored);
                        } else {
                            uncertaintyBands[alternatives[i]]->SetFillStyle(TN::FillStyle::UncertaintyBand);
                        }
                    }
                }

                std::stringstream label1;
                std::stringstream label2;
                std::stringstream label3;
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
                }
                if (truthMode) {
                    label3 << "Truth information";
                }

                if (!fit.empty() && !scales.empty()) {
                    label3 << std::fixed << std::setprecision(2);
                    if (enableFit) {
                        label3 << "fit: ";
                    }
                    if (publication == TN::Publication::NoLabel) {
                        label3 << "post-fit normalisation";
                    } else {
                        for (size_t i = 0; i < fit.size(); i++) {
                            if (i > 0) {
                                label3 << ", ";
                            }
                            label3 << scales[i] << " x " << predictions[fit[i]].sample->label;
                        }
                    }
                }

                // Do not plot data on MCEventWeight, Lepton classes or Truth info
                if (TN::Quantity::isTruth(hist.quantity)) {
                    nominalData.reset();
                }

                // yields summary
                if (k == printIndex) {
                    const std::string latexBase = std::string(outputLatex).append("/").append(vPrefix);
                    std::unordered_map<std::string, TH1 *> totalPredictionMap;
                    for (const std::string &alternative : alternatives) {
                        if (nominalStacks[alternative] == nullptr) {
                            continue;
                        }

                        totalPredictionMap.emplace(alternative, dynamic_cast<TH1 *>(nominalStacks[alternative]->GetStack()->Last()));
                    }
                    TN::tableYields(v.channel,
                                    v.sign,
                                    latexBase + "yields",
                                    hist.name + "_",
                                    alternativeBase,
                                    alternativesSuffixes,
                                    nominalData.get(),
                                    totalPredictionMap,
                                    predictions,
                                    nominalMC,
                                    signals,
                                    signalHists);
                }

                // Make the plot
                std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
                TN::drawComparison(hist,
                                   options,
                                   canvas,
                                   nominalStacks,
                                   nominalData,
                                   signalHists,
                                   uncertaintyBands,
                                   expectedBands,
                                   alternatives,
                                   alternativesSuffixes,
                                   significance,
                                   TN::Quantity::title(hist.quantity, v.channel),
                                   configMgr->jobConfig()->normalized() ? "Normalized Events" : "Events",
                                   configMgr->jobConfig()->ratioMin(),
                                   configMgr->jobConfig()->ratioMax(),
                                   configMgr->jobConfig()->ratioDivisions(),
                                   configMgr->jobConfig()->ratioLabel(),
                                   disableAlternatives);
                TN::plotN1Threshold(hist, options, canvas, nominalRanges);
                TN::drawLegend(hist, canvas, publication, nominalStacks, nominalData, signalHists, uncertaintyBands, expectedBands, alternatives, alternativesSuffixes);
                TN::Coordinates l = TN::drawLabels(hist.ratio,
                                                   canvas.get(),
                                                   publication,
                                                   label1.str(),
                                                   label2.str(),
                                                   label3.str(),
                                                   configMgr->globalConfig()->sqrtS(),
                                                   TN::BaseColor::Black,
                                                   -1.F,
                                                   hist.labelsBottom ? -2.F : -1.F); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                if (!signalHists.empty() && hist.legendSignalLeft) {
                    TN::drawLegendSignal(hist, canvas, signalHists, std::get<0>(l), std::get<0>(l) + TN::DEFAULT_LEGEND_WIDTH, std::get<1>(l));
                }

                if (archive) {
                    addHistogram(&histogramsJson, hist, v);

                    const std::string plotPath = std::string(outputPlots).append("/distributions");
                    const std::string plotName = std::string(plotPath).append("/").append(hist.name).append(plotSuffix);
                    std::filesystem::create_directories(plotPath);
                    canvas->SaveAs((plotName + ".eps").c_str());
                    canvas->SaveAs((plotName + ".pdf").c_str());
                    // canvas->SaveAs((plotName + ".png").c_str());
                }

                if (!outputFileOpen) {
                    canvas->SaveAs((baseName + ".pdf[").c_str());
                    outputFileOpen = true;
                }
                canvas->SaveAs((baseName + ".pdf").c_str());

                k++;
            }
        }

        if (outputFileOpen) {
            std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
            canvas->SaveAs((baseName + ".pdf]").c_str());
        }

        if (diagnostics) {
            std::cout << "=== Overall\n";
            for (const auto &[sample, value] : maxFraction) {
                if (value == 0) {
                    continue;
                }
                const auto &[valuePerBin, distribution] = maxFractionPerBin[sample];
                std::cout << value << '\t' << valuePerBin << '\t' << sample << "\t(" << distribution << ")\n";
            }
        }

        // Prepare final JSON
        if (!archive) {
            continue;
        }

        finalJson.emplace("configuration", configMgr->id());
        finalJson.emplace("channel", TN::LeptonChannel::id(v.channel));
        finalJson.emplace("sign", TN::LeptonSign::string(v.sign));
        finalJson.emplace("variation", v.id);
        finalJson.emplace("variation_label", v.label);
        finalJson.emplace("histograms", histogramsJson);
        generateMetadata(&finalJson, configMgr.get(), v);

        // Write JSON to the output file
        std::string outputFile = outputPlots;
        outputFile.append("/").append(vName).append(".json");
        std::ofstream output(outputFile);
        output << finalJson << '\n';
    }

    return 0;
}
