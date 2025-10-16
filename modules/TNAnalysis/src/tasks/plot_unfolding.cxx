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
#include "plot/Plot2D.h"
#include "plot/PlotConstants.h"
#include "plot/Setup.h"
#include "tools/Unfolding.h"

#include <TAttLine.h>
#include <TCanvas.h>
#include <TF1.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <TH2.h>

#include <docopt/docopt_value.h>

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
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
  tn_plot_unfolding <config> <metadata> <inputFolder> <outputBase> <outputPlots> <outputUnfolding> [--systematics <sys>] [-m=<mode> | --mode=<mode>] [--no-pub] [--archive]
  tn_plot_unfolding (-h | --help)
  tn_plot_unfolding --version

Options:
  -h --help                Show help screen.
     --systematics <sys>   Systematics variation [default: all].
  -m --mode MODE           Custom plotting mode [default: ].
     --version             Show version.
     --no-pub              Do not add publication label.
     --archive             Generate individual plots.
)";

constexpr float LEGEND_X = 0.6;
constexpr float LEGEND_Y = 0.88;
constexpr float LEGEND_Y_NO_RATIO = 0.90;
constexpr float LEGEND_X_SUMMARY = 0.6;
constexpr float LEGEND_Y_SUMMARY = 0.92;
constexpr float LEGEND_X_SUMMARY_SYMM = 0.325;
constexpr float LEGEND_Y_SUMMARY_SYMM = 0.25;

} // namespace

namespace TNAnalysis
{

const std::unordered_map<Unfolding::ErrorType, int16_t> errorColors{
    {Unfolding::Direct, BaseColor::Blue},
    {Unfolding::DirectEnvelope, BaseColor::Blue},
    {Unfolding::Quantile, BaseColor::Red},
    {Unfolding::QuantileNominal, BaseColor::Red},
    {Unfolding::Covariance, BaseColor::Green}};

void plotClosure(const std::string &title,
                 TH1 *histReference,
                 TH1 *hist,
                 const std::vector<TH1 *> &extraHists,
                 const std::vector<TGraphAsymmErrors *> &extraBands,
                 const std::string &Ytitle,
                 TCanvas *canvas)
{
    std::vector<TH1 *> histList = {histReference, hist};
    const double maxRatio = getMaxRatio(histList);

    histList.insert(histList.end(), extraHists.begin(), extraHists.end());

    draw1D(canvas,
           histList,
           {},
           extraBands,
           "hist",
           Ratio::Large,
           title,
           Ytitle,
           "Ratio",
           maxRatio > RATIO_SYS_RANGE_MAX ? RATIO_SYS_RANGE_MIN_LARGE : RATIO_SYS_RANGE_MIN,
           maxRatio > RATIO_SYS_RANGE_MAX ? RATIO_SYS_RANGE_MAX_LARGE : RATIO_SYS_RANGE_MAX,
           false,
           true);
    drawLegend(canvas,
               histList,
               Legend::Line,
               LEGEND_X,
               LEGEND_Y,
               1,
               Ratio::Large,
               false,
               !extraBands.empty() ? extraBands.back() : nullptr);
}

void plotSystematics(const Systematics::Info &sys,
                     const std::string &title,
                     Unfolding::ErrorType errorType,
                     const std::string &crossSectionLabel,
                     bool useFemtoBarn,
                     TH1 *histNominal,
                     const std::unordered_map<std::string, std::unique_ptr<TH1>> &histMap,
                     std::unordered_map<Systematics::Summary, std::vector<TH1 *>> &summaryMap1up,
                     std::unordered_map<Systematics::Summary, std::vector<TH1 *>> &summaryMap1down,
                     std::unordered_map<Systematics::SummaryTheory, std::vector<TH1 *>> &summaryMapTheory1up,
                     std::unordered_map<Systematics::SummaryTheory, std::vector<TH1 *>> &summaryMapTheory1down,
                     TCanvas *canvas)
{
    TH1 *hist1up = histMap.at(sys.name + "__1up").get();
    if (useFemtoBarn) {
        hist1up->Scale(Units::Femto);
    }
    hist1up->SetTitle("+1 #sigma");
    hist1up->SetFillStyle(0);
    hist1up->SetFillColor(BaseColor::Red);
    hist1up->SetLineColor(BaseColor::Red);

    TH1 *hist1down = histMap.at(sys.name + "__1down").get();
    if (useFemtoBarn) {
        hist1down->Scale(Units::Femto);
    }
    hist1down->SetTitle("-1 #sigma");
    hist1down->SetFillStyle(0);
    hist1down->SetFillColor(BaseColor::Blue);
    hist1down->SetLineColor(BaseColor::Blue);

    TH1 *histCenter{};
    auto it = histMap.find(sys.name + "__center");
    if (errorType == Unfolding::ErrorType::QuantileNominal && it != histMap.end()) {
        histCenter = it->second.get();
        if (useFemtoBarn) {
            histCenter->Scale(Units::Femto);
        }
        histCenter->SetTitle(" 0 #sigma");
        histCenter->SetFillStyle(0);
        histCenter->SetFillColor(BaseColor::Green);
        histCenter->SetLineColor(BaseColor::Green);
    }

    const std::vector<TH1 *> histListWithoutCenter = {histNominal, hist1down, hist1up};
    const std::vector<TH1 *> histListWithCenter = {histNominal, hist1down, hist1up, histCenter};
    const std::vector<TH1 *> histList = histCenter != nullptr ? histListWithCenter : histListWithoutCenter;
    const double maxRatio = getMaxRatio(histList);

    if (sys.summary != Systematics::OtherSummary) {
        auto [it1downTotal, inserted1downTotal] = summaryMap1down.emplace(Systematics::TotalSummary, std::vector<TH1 *>());
        auto [it1down, inserted1down] = summaryMap1down.emplace(sys.summary, std::vector<TH1 *>());
        it1downTotal->second.push_back(hist1down);
        it1down->second.push_back(hist1down);
        auto [it1upTotal, inserted1upTotal] = summaryMap1up.emplace(Systematics::TotalSummary, std::vector<TH1 *>());
        auto [it1up, inserted1up] = summaryMap1up.emplace(sys.summary, std::vector<TH1 *>());
        it1upTotal->second.push_back(hist1up);
        it1up->second.push_back(hist1up);

        if (sys.summary == Systematics::TheorySignalSummary && sys.summaryTheory != Systematics::TheoryOtherSummary) {
            auto [itTheory1down, insertedTheory1down] = summaryMapTheory1down.emplace(sys.summaryTheory, std::vector<TH1 *>());
            itTheory1down->second.push_back(hist1down);
            auto [itTheory1up, insertedTheory1up] = summaryMapTheory1up.emplace(sys.summaryTheory, std::vector<TH1 *>());
            itTheory1up->second.push_back(hist1up);
        }
    }

    draw1D(canvas,
           histList,
           {},
           {},
           "hist",
           Ratio::Large,
           title,
           crossSectionLabel,
           "Ratio",
           maxRatio > RATIO_SYS_RANGE_MAX ? RATIO_SYS_RANGE_MIN_LARGE : RATIO_SYS_RANGE_MIN,
           maxRatio > RATIO_SYS_RANGE_MAX ? RATIO_SYS_RANGE_MAX_LARGE : RATIO_SYS_RANGE_MAX);
    drawLegend(canvas, histList, Legend::Line, LEGEND_X, LEGEND_Y, 1, Ratio::Large);
}

void plotSystematicsError(const std::string &sysName,
                          const std::string &title,
                          const std::unordered_map<Unfolding::ErrorType, std::unordered_map<std::string, std::unique_ptr<TH1>>> &histErrorMap,
                          TCanvas *canvas)
{
    std::vector<TH1 *> histList;
    std::vector<TH1 *> ratioList;
    TH1 *histDirect1up{};
    TH1 *histDirect1down{};
    for (const Unfolding::ErrorType errorType : {Unfolding::DirectEnvelope, Unfolding::Quantile, Unfolding::Covariance}) {
        const std::unordered_map<std::string, std::unique_ptr<TH1>> &histMap = histErrorMap.at(errorType);
        const std::string label = Unfolding::errorTypeToString(errorType);
        const int16_t color = errorColors.at(errorType);

        TH1 *hist1down = histMap.at(sysName + "__1down").get();
        hist1down->SetTitle((label + " -1 #sigma").c_str());
        hist1down->SetFillStyle(0);
        hist1down->SetFillColor(color);
        hist1down->SetLineColor(color);
        histList.push_back(hist1down);
        if (histDirect1down == nullptr) {
            histDirect1down = hist1down;
        }

        auto *ratio1down = dynamic_cast<TH1 *>(hist1down->Clone((std::string(hist1down->GetName()) + "_ratio").c_str()));
        ratio1down->Divide(histDirect1down);
        ratioList.push_back(ratio1down);

        TH1 *hist1up = histMap.at(sysName + "__1up").get();
        hist1up->SetTitle((label + " +1 #sigma").c_str());
        hist1up->SetFillStyle(0);
        hist1up->SetFillColor(color);
        hist1up->SetLineColor(color);
        hist1up->SetLineStyle(2);
        histList.push_back(hist1up);
        if (histDirect1up == nullptr) {
            histDirect1up = hist1up;
        }

        auto *ratio1up = dynamic_cast<TH1 *>(hist1up->Clone((std::string(hist1up->GetName()) + "_ratio").c_str()));
        ratio1up->Divide(histDirect1up);
        ratioList.push_back(ratio1up);
    }

    const double maxRatio = getMaxRatio(histList);

    draw1D(canvas,
           histList,
           ratioList,
           {},
           "hist",
           Ratio::Large,
           title,
           "Relative Uncertainty",
           "Comparison",
           maxRatio > RATIO_SYS_RANGE_MAX ? RATIO_SYS_RANGE_MIN_LARGE : RATIO_SYS_RANGE_MIN,
           maxRatio > RATIO_SYS_RANGE_MAX ? RATIO_SYS_RANGE_MAX_LARGE : RATIO_SYS_RANGE_MAX);
    drawLegend(canvas, histList, Legend::Line, LEGEND_X, LEGEND_Y, 1, Ratio::Large);
}

void plotAcceptanceEfficiency(const Systematics::Info &sys,
                              const std::string &title,
                              bool acceptance,
                              TH2 *nominal,
                              const std::unordered_map<std::string, std::unique_ptr<TH2>> &histMap,
                              TCanvas *canvas)
{
    TH1 *histNominal = acceptance
                           ? Unfolding::acceptance(nominal).release()
                           : Unfolding::efficiency(nominal).release();
    histNominal->SetTitle("Nominal");
    histNominal->SetFillStyle(0);
    histNominal->SetFillColor(BaseColor::Black);
    histNominal->SetLineColor(BaseColor::Black);

    TH1 *hist1up = acceptance
                       ? Unfolding::acceptance(histMap.at(sys.name + "__1up").get()).release()
                       : Unfolding::efficiency(histMap.at(sys.name + "__1up").get()).release();
    hist1up->SetTitle("+1 #sigma");
    hist1up->SetFillStyle(0);
    hist1up->SetFillColor(BaseColor::Red);
    hist1up->SetLineColor(BaseColor::Red);

    TH1 *hist1down{};
    if (!sys.symmetrize) {
        hist1down = acceptance
                        ? Unfolding::acceptance(histMap.at(sys.name + "__1down").get()).release()
                        : Unfolding::efficiency(histMap.at(sys.name + "__1down").get()).release();
        hist1down->SetTitle("-1 #sigma");
        hist1down->SetFillStyle(0);
        hist1down->SetFillColor(BaseColor::Blue);
        hist1down->SetLineColor(BaseColor::Blue);
    }

    const std::vector<TH1 *> histList = !sys.symmetrize ? std::vector<TH1 *>({histNominal, hist1down, hist1up}) : std::vector<TH1 *>({histNominal, hist1up});
    const double maxValue = getMaxValue(histList);
    const double maxRatio = getMaxRatio(histList);

    draw1D(canvas,
           histList,
           {},
           {},
           "hist",
           Ratio::Large,
           title,
           acceptance ? "Acceptance" : "Efficiency",
           "Ratio",
           maxRatio > RATIO_SYS_RANGE_MAX ? RATIO_SYS_RANGE_MIN_LARGE : RATIO_SYS_RANGE_MIN,
           maxRatio > RATIO_SYS_RANGE_MAX ? RATIO_SYS_RANGE_MAX_LARGE : RATIO_SYS_RANGE_MAX,
           false,
           false,
           false);
    histNominal->SetMinimum(0);
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    histNominal->SetMaximum(getPlotLinearMax(maxValue, 1.8));
    drawLegend(canvas, histList, Legend::Line, LEGEND_X, LEGEND_Y, 1, Ratio::Large);
}

void plotNominalAcceptanceEfficiency(const std::string &title,
                                     TH2 *nominal,
                                     TCanvas *canvas)
{
    TH1 *histAcceptance = Unfolding::acceptance(nominal).release();
    histAcceptance->SetTitle("Acceptance");
    histAcceptance->SetFillStyle(0);
    histAcceptance->SetFillColor(Color::AtlasOrangeDarker);
    histAcceptance->SetLineColor(Color::AtlasOrangeDarker);

    TH1 *histEfficiency = Unfolding::efficiency(nominal).release();
    histEfficiency->SetTitle("Efficiency");
    histEfficiency->SetFillStyle(0);
    histEfficiency->SetFillColor(Color::AtlasBlueDarker);
    histEfficiency->SetLineColor(Color::AtlasBlueDarker);

    const std::vector<TH1 *> histList = {histAcceptance, histEfficiency};
    const double maxValue = getMaxValue(histList);

    draw1D(canvas,
           histList,
           {},
           {},
           "hist",
           Ratio::Disabled,
           title,
           "Fraction",
           "Ratio",
           0,
           0,
           false,
           false,
           false);
    histAcceptance->SetMinimum(0);
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    histAcceptance->SetMaximum(getPlotLinearMax(maxValue, 1.5));
    drawLegend(canvas, histList, Legend::Line, LEGEND_X, LEGEND_Y_NO_RATIO, 1, Ratio::Disabled);
}

} // namespace TNAnalysis

namespace TNAnalysis::Unfolding
{

std::pair<std::unique_ptr<TH1>, std::unordered_map<std::string, std::unique_ptr<TH1>>>
loadUnfoldedHistograms(TFile *file,
                       const Histograms::H2D &hist,
                       const Histograms::Options &options,
                       ErrorType errorType,
                       HistogramType histType,
                       const std::set<Systematics::Info> &systematicsSet)
{
    std::unique_ptr<TH1> histNominal;
    std::unordered_map<std::string, std::unique_ptr<TH1>> histMap;
    for (const Systematics::Info &sys : systematicsSet) {
        const std::string name = unfoldedName(hist.quantityX, errorType, histType, sys.name);
        if (sys.name == Systematics::TreeNominal) {
            if (histType == Distribution || histType == DistributionPseudoData) {
                histNominal = std::unique_ptr<TH1>(file->Get<TH1>(name.c_str()));
                if (histNominal == nullptr) {
                    std::cerr << "Error: Histogram '" + name + "' does not exist!\n";
                    throw RuntimeError(name, IOError::InputHistogramMissing);
                }
                if (options.removeLastBin) {
                    histNominal = Histograms::H1D::removeLastBin(histNominal.get(), hist.binEdgesY(options));
                }
                Histograms::H1D::divideByBinWidth(histNominal.get());
            }
        } else if (histType != DistributionPseudoData) {
            auto h = std::unique_ptr<TH1>(file->Get<TH1>(name.c_str()));
            if (h == nullptr) {
                std::cerr << "Error: Histogram '" + name + "' does not exist!\n";
                throw RuntimeError(name, IOError::InputHistogramMissing);
            }
            if (options.removeLastBin) {
                h = Histograms::H1D::removeLastBin(h.get(), hist.binEdgesY(options));
            }
            if (histType == Distribution) {
                Histograms::H1D::divideByBinWidth(h.get());
            }
            histMap.emplace(sys.name, std::move(h));

            if (errorType == ErrorType::QuantileNominal && sys.name.find("__1up") != std::string::npos
                && sys.name.find(Systematics::OutFullSysSum) == std::string::npos && sys.name.find(Systematics::OutTotal) == std::string::npos) {
                const std::string specialTree = replaceAll(sys.name, "__1up", "__center");
                h = std::unique_ptr<TH1>(file->Get<TH1>(unfoldedName(hist.quantityX, errorType, histType, specialTree).c_str()));
                if (h == nullptr) {
                    std::cerr << "Error: Histogram '" + unfoldedName(hist.quantityX, errorType, histType, specialTree) + "' does not exist!\n";
                    throw RuntimeError(unfoldedName(hist.quantityX, errorType, histType, specialTree), IOError::InputHistogramMissing);
                }
                if (options.removeLastBin) {
                    h = Histograms::H1D::removeLastBin(h.get(), hist.binEdgesY(options));
                }
                if (histType == Distribution) {
                    Histograms::H1D::divideByBinWidth(h.get());
                }
                histMap.emplace(specialTree, std::move(h));
            }
        }
    }

    return {std::move(histNominal), std::move(histMap)};
}

std::unordered_map<std::string, std::unique_ptr<TH2>>
loadUnfoldedMatrices(TFile *file,
                     const Histograms::H2D &hist,
                     const Histograms::Options &options,
                     ErrorType errorType,
                     HistogramType histType,
                     const std::set<Systematics::Info> &systematicsSet)
{
    const std::vector<double> &binEdges = linearScale(hist.binEdgesY(options).size() - 1, 0, static_cast<double>(hist.binEdgesY(options).size() - 1));
    std::unordered_map<std::string, std::unique_ptr<TH2>> histMap;
    for (const Systematics::Info &sys : systematicsSet) {
        if (sys.name == Systematics::TreeNominal) {
            continue;
        }

        const std::string name = unfoldedName(hist.quantityX, errorType, histType, sys.name);
        auto h = std::unique_ptr<TH2>(file->Get<TH2>(name.c_str()));
        if (h == nullptr) {
            std::cerr << "Error: Histogram '" + name + "' does not exist!\n";
            throw RuntimeError(name, IOError::InputHistogramMissing);
        }
        if (options.removeLastBin) {
            h = Histograms::H2D::removeLastBin(h.get(), binEdges, binEdges);
        }
        histMap.emplace(sys.name, std::move(h));
    }

    return histMap;
}

std::pair<std::unique_ptr<TH2>, std::unordered_map<std::string, std::unique_ptr<TH2>>>
loadMigrationMatrices(TFile *file,
                      const Histograms::H2D &hist,
                      const Histograms::Options &options,
                      const std::set<Systematics::Info> &systematicsSet)
{
    std::unique_ptr<TH2> histNominal;
    std::unordered_map<std::string, std::unique_ptr<TH2>> histMap;
    for (const Systematics::Info &sys : systematicsSet) {
        if ((sys.withoutSource && sys.symmetrize) || sys.type == Systematics::StressTest) {
            continue;
        }

        const std::string name = histogramName(sys.name, MigrationMatrix, hist.quantityX);
        if (sys.name == Systematics::TreeNominal) {
            histNominal = std::unique_ptr<TH2>(file->Get<TH2>(name.c_str()));
            if (histNominal == nullptr) {
                std::cerr << "Error: Histogram '" + name + "' does not exist!\n";
                throw RuntimeError(name, IOError::InputHistogramMissing);
            }
            if (options.removeLastBin) {
                histNominal = Histograms::H2D::removeLastBin(histNominal.get(), hist.binEdgesX(options), hist.binEdgesY(options));
            }
        } else {
            auto h = std::unique_ptr<TH2>(file->Get<TH2>(name.c_str()));
            if (h == nullptr) {
                std::cerr << "Error: Histogram '" + name + "' does not exist!\n";
                throw RuntimeError(name, IOError::InputHistogramMissing);
            }
            if (options.removeLastBin) {
                h = Histograms::H2D::removeLastBin(h.get(), hist.binEdgesX(options), hist.binEdgesY(options));
            }
            histMap.emplace(sys.name, std::move(h));
        }
    }

    return {std::move(histNominal), std::move(histMap)};
}

} // namespace TNAnalysis::Unfolding

int main(int argc, char **argv) // NOLINT(bugprone-exception-escape)
{
    namespace TN = TNAnalysis;
    namespace S = TNAnalysis::Systematics;
    namespace U = TNAnalysis::Unfolding;

    std::string config;
    std::string metadata;
    std::string inputFolder;
    std::string outputBase;
    std::string outputPlots;
    std::string outputUnfolding;
    std::string mode;
    S::Type systematics = S::Unknown;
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
        outputUnfolding = args["<outputUnfolding>"].asString();
        mode = args["--mode"].asString();
        noPublicationLabel = args["--no-pub"].asBool();
        archive = args["--archive"].asBool();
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

    // Modes
    const bool summaryOnly = mode == "summary";
    const bool nominalMMOnly = mode == "mm";
    const bool nominalAccEffOnly = mode == "acc_eff" || mode == "acceff";

    const std::string jobLabel = configMgr->jobConfig()->label();
    if (noPublicationLabel) {
        configMgr->globalConfig()->setPublication(TN::Publication::NoLabel);
    }

    // Take selected alternative
    std::vector<TN::Histograms::Source> predictions = configMgr->jobConfig()->samples();
    for (auto it = predictions.begin(); it != predictions.end();) {
        if (!it->sample->alternativeTo.empty()) {
            it = predictions.erase(it);
        } else {
            it->sample->alternative = false;
            ++it;
        }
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

    std::vector<S::Summary> summaryTypes = S::summaryTypesUnfolded;
    if (systematics == S::StressTest) {
        summaryTypes.emplace_back(S::StressTestSummary);
    }
    const std::vector<S::Summary> summaryTypesGrouped = S::summaryTypesGrouped;

    // Unfolding config
    const TN::UnfoldingConfig *unfoldingConfig = configMgr->unfolding();
    const std::string unfoldingTypeString = unfoldingConfig->typeString();
    unfoldingConfig->print();

    // Initialize systematics
    auto sysMgr = std::make_unique<TN::SystematicsManager>(configMgr.get(), systematics, inMetadata.get());
    if (systematics == S::Total || systematics == S::Theory) {
        sysMgr->loadFinalTheorySet(predictions);
    }
    if (systematics == S::Total) {
        sysMgr->loadAdditionalSystematicsSet(predictions);
    }
    std::set<S::Info> systematicsSetAll = sysMgr->getSet(systematics);
    std::set<S::Info> systematicsSetAllComplete = sysMgr->getSet(systematics);

    const S::Info sysStatData1up(S::Nominal, std::string(S::OutStatData) + "__1up", S::Generic, S::DataStatSummary);
    const S::Info sysStatData1down(S::Nominal, std::string(S::OutStatData) + "__1down", S::Generic, S::DataStatSummary);
    const S::Info sysStatMC1up(S::Nominal, std::string(S::OutStatMC) + "__1up", S::Generic, S::MCStatSummary);
    const S::Info sysStatMC1down(S::Nominal, std::string(S::OutStatMC) + "__1down", S::Generic, S::MCStatSummary);
    const S::Info sysLuminosity1up(S::Nominal, std::string(S::OutLuminosity) + "__1up", S::Generic, S::MCStatSummary);
    const S::Info sysLuminosity1down(S::Nominal, std::string(S::OutLuminosity) + "__1down", S::Generic, S::MCStatSummary);
    const S::Info sysFullSum1up(S::Nominal, std::string(S::OutFullSysSum) + "__1up", S::Generic, S::OtherSummary);
    const S::Info sysFullSum1down(S::Nominal, std::string(S::OutFullSysSum) + "__1down", S::Generic, S::OtherSummary);
    const S::Info sysFullToys1up(S::Nominal, std::string(S::OutFullSysToys) + "__1up", S::Generic, S::OtherSummary);
    const S::Info sysFullToys1down(S::Nominal, std::string(S::OutFullSysToys) + "__1down", S::Generic, S::OtherSummary);
    const S::Info sysTotalSys1up(S::Nominal, std::string(S::OutTotalSys) + "__1up", S::Generic, S::OtherSummary);
    const S::Info sysTotalSys1down(S::Nominal, std::string(S::OutTotalSys) + "__1down", S::Generic, S::OtherSummary);
    const S::Info sysTotal1up(S::Nominal, std::string(S::OutTotal) + "__1up", S::Generic, S::OtherSummary);
    const S::Info sysTotal1down(S::Nominal, std::string(S::OutTotal) + "__1down", S::Generic, S::OtherSummary);

    systematicsSetAllComplete.insert(sysStatData1up);
    systematicsSetAllComplete.insert(sysStatData1down);
    systematicsSetAllComplete.insert(sysStatMC1up);
    systematicsSetAllComplete.insert(sysStatMC1down);

    if (systematics != S::StressTest) {
        systematicsSetAllComplete.insert(sysLuminosity1up);
        systematicsSetAllComplete.insert(sysLuminosity1down);
    }

    if (systematics == S::Total || systematics == S::Detector || systematics == S::Nominal) {
        systematicsSetAllComplete.insert(sysFullSum1up);
        systematicsSetAllComplete.insert(sysFullSum1down);
        systematicsSetAllComplete.insert(sysFullToys1up);
        systematicsSetAllComplete.insert(sysFullToys1down);
        systematicsSetAllComplete.insert(sysTotalSys1up);
        systematicsSetAllComplete.insert(sysTotalSys1down);
        systematicsSetAllComplete.insert(sysTotal1up);
        systematicsSetAllComplete.insert(sysTotal1down);
    }

    const std::set<S::Info> systematicsSet = S::completeSet(systematicsSetAll, systematics);
    const std::set<S::Info> systematicsSetComplete = S::completeSet(systematicsSetAllComplete, systematics, true);
    systematicsSetAll.insert(*sysMgr->getSet(S::Nominal).begin());
    systematicsSetAllComplete.insert(*sysMgr->getSet(S::Nominal).begin());
    const std::set<S::Info> systematicsSetFiltered = S::filteredSet(systematicsSetAll);
    const std::set<S::Info> systematicsSetFilteredComplete = S::filteredSet(systematicsSetAllComplete);

    // Now close the metadata file
    inMetadata->Close();
    inMetadata.reset();

    // Load and plot histograms
    TN::Histograms::Options options;
    options.removeLastBin = unfoldingConfig->removeOverflowBin();

    std::unordered_map<TN::Palette::Type, std::vector<int>> paletteMap;
    for (const TN::Palette::Type palette : {TN::Palette::Blue, TN::Palette::Purple, TN::Palette::GreenPurple}) {
        paletteMap.emplace(palette, TN::Palette::generateAndSet(palette));
    }

    const std::vector<TN::Histograms::H2D> &histograms = configMgr->jobConfig()->histograms2D({}, false, true);
    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        if (v.truthMatch || v.disableUnfolding) {
            continue;
        }

        std::string vName = configMgr->id();
        if (!v.name.empty()) {
            vName += "_" + v.name;
        }

        const std::string migrationMatrixFileName = std::string(outputBase).append("/").append("migration_matrix_").append(vName).append(systematics == S::StressTest ? "_stress" : "").append(".root");
        const std::string unfoldingFileName = std::string(outputBase).append("/").append("unfolding_").append(vName).append("_").append(unfoldingTypeString).append(systematics == S::StressTest ? "_stress" : "").append(".root");
        const std::string reweightingFileName = std::string(outputBase).append("/").append("stress_").append(vName).append("_").append(unfoldingTypeString).append(".root");
        const std::unique_ptr<TFile> migrationInput = TN::FS::openFile(migrationMatrixFileName, &status);
        const std::unique_ptr<TFile> unfoldingInput = TN::FS::openFile(unfoldingFileName, &status);
        const std::unique_ptr<TFile> reweightingInput = systematics == S::StressTest ? TN::FS::openFile(reweightingFileName, &status) : nullptr;
        if (status != 0) {
            return status;
        }

        const std::string baseFileName = std::string(unfoldingTypeString).append("_").append(vName).append(systematics == S::StressTest ? "_stress" : "");
        const std::string baseName = std::string(outputUnfolding).append("/").append(baseFileName);
        std::string baseNameSummary = baseName + "_summary";
        if (systematics != S::Total) {
            baseNameSummary.append("_only").append(S::typeToString(systematics));
        }
        std::unordered_set<std::string> openFiles;
        for (const TN::Histograms::H2D &hist : histograms) {
            if (hist.variation != &v) {
                continue;
            }

            if (!hist.systematics || !hist.unfolded) {
                continue;
            }

            if (TN::Quantity::toTruth(hist.quantityX) != hist.quantityY) {
                continue;
            }

            std::stringstream label1;
            std::stringstream label2;
            std::stringstream label2Pure;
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
                label2Pure << label2.str();
                label2 << ", "
                       << unfoldingTypeString;
            } else {
                label2Pure << label2.str();
                label2 << unfoldingTypeString;
            }

            const std::string title = TN::Quantity::title(hist.quantityX, v.channel);

            // Nominal histograms
            // migration matrices
            auto histogramsMigration = U::loadMigrationMatrices(migrationInput.get(), hist, options, systematicsSetFiltered);
            const std::unique_ptr<TH2> migrationMatrixNominal = std::move(histogramsMigration.first);
            const std::unordered_map<std::string, std::unique_ptr<TH2>> migrationMatrixMap = std::move(histogramsMigration.second);

            std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
            const std::string categoryName = std::string(baseName).append("_").append(S::TreeNominal);
            if (!summaryOnly) {
                if (!openFiles.contains(categoryName)) {
                    canvas->SaveAs((categoryName + ".pdf[").c_str());
                    openFiles.insert(categoryName);
                }
            }
            canvas.reset();

            std::unique_ptr<TH2> matrix;
            canvas = TN::createCanvas(TN::PlotSize::Square);
            matrix = U::normalizedMigrationMatrix(migrationMatrixNominal.get(), true);
            TN::draw2D(canvas.get(),
                       matrix.get(),
                       paletteMap.at(TN::Palette::Blue),
                       "colz text",
                       TN::Quantity::title(hist.quantityX, v.channel),
                       TN::Quantity::title(hist.quantityY, v.channel),
                       "");
            TN::draw2DCustomLabels(matrix.get(), hist.binEdgesX(options), hist.binEdgesY(options));
            matrix->GetZaxis()->SetRangeUser(0, 1);

            TN::drawLabels2D(canvas.get(),
                             configMgr->globalConfig()->publication(),
                             "migration matrix",
                             !nominalMMOnly ? "Nominal" : label1.str(),
                             configMgr->globalConfig()->sqrtS());

            if (!summaryOnly && !nominalAccEffOnly) {
                canvas->SaveAs((categoryName + ".pdf").c_str());
                if (archive) {
                    const std::string plotPath = std::string(outputPlots).append("/").append(baseFileName).append("_MM");
                    const std::string plotName = std::string(plotPath).append("/").append(hist.name);
                    std::filesystem::create_directories(plotPath);
                    canvas->SaveAs((plotName + ".eps").c_str());
                    canvas->SaveAs((plotName + ".pdf").c_str());
                    // canvas->SaveAs((plotName + ".png").c_str());
                }
            }

            canvas.reset();

            canvas = TN::createCanvas(TN::PlotSize::Square);
            matrix = U::normalizedMigrationMatrix(TN::Histograms::H2D::rebin(migrationMatrixNominal.get(),
                                                                             hist.binEdgesY(options),
                                                                             hist.binEdgesY(options))
                                                      .get(),
                                                  true);
            TN::draw2D(canvas.get(),
                       matrix.get(),
                       paletteMap.at(TN::Palette::Blue),
                       "colz text",
                       TN::Quantity::title(hist.quantityX, v.channel),
                       TN::Quantity::title(hist.quantityY, v.channel),
                       "");
            TN::draw2DCustomLabels(matrix.get(), hist.binEdgesY(options), hist.binEdgesY(options));
            matrix->GetZaxis()->SetRangeUser(0, 1);

            TN::drawLabels2D(canvas.get(),
                             configMgr->globalConfig()->publication(),
                             "migration matrix (\"squared\")",
                             "Nominal",
                             configMgr->globalConfig()->sqrtS());

            if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                canvas->SaveAs((categoryName + ".pdf").c_str());
            }
            canvas.reset();

            // acceptance & efficiency
            canvas = TN::createCanvas(TN::PlotSize::Square);
            TN::plotNominalAcceptanceEfficiency(title,
                                                migrationMatrixNominal.get(),
                                                canvas.get());
            TN::drawLabels(TN::Ratio::Disabled,
                           canvas.get(),
                           configMgr->globalConfig()->publication(),
                           label1.str(),
                           label2Pure.str(),
                           !nominalAccEffOnly ? "Nominal" : "",
                           configMgr->globalConfig()->sqrtS());

            if (!summaryOnly && !nominalMMOnly) {
                canvas->SaveAs((categoryName + ".pdf").c_str());
                if (archive) {
                    const std::string plotPath = std::string(outputPlots).append("/").append(baseFileName).append("_acc_eff");
                    const std::string plotName = std::string(plotPath).append("/").append(hist.name);
                    std::filesystem::create_directories(plotPath);
                    canvas->SaveAs((plotName + ".eps").c_str());
                    canvas->SaveAs((plotName + ".pdf").c_str());
                    // canvas->SaveAs((plotName + ".png").c_str());
                }
            }

            canvas.reset();

            // Uncertainties
            std::unordered_map<U::ErrorType, std::unordered_map<std::string, std::unique_ptr<TH1>>> histErrorMap;
            std::vector<U::ErrorType> errorTypes = {U::Direct};
            if (unfoldingConfig->NToysSys() > 0 && unfoldingConfig->NToysTotal() > 0) {
                errorTypes.emplace_back(U::DirectEnvelope);
                errorTypes.emplace_back(U::Quantile);
                errorTypes.emplace_back(U::QuantileNominal);
                errorTypes.emplace_back(U::Covariance);
            }
            for (const U::ErrorType errorType : errorTypes) {
                auto histogramsData = U::loadUnfoldedHistograms(unfoldingInput.get(), hist, options, errorType, U::Distribution, systematicsSetFilteredComplete);
                auto histogramsPseudoData = U::loadUnfoldedHistograms(unfoldingInput.get(), hist, options, errorType, U::DistributionPseudoData, systematicsSetFilteredComplete);
                auto histogramsErrorData = U::loadUnfoldedHistograms(unfoldingInput.get(), hist, options, errorType, U::Uncertainty, systematicsSetFilteredComplete);

                std::unordered_map<std::string, std::unique_ptr<TH2>> histogramCovarianceData;
                std::unordered_map<std::string, std::unique_ptr<TH2>> histogramCorrelationData;
                if (errorType == U::Direct || errorType == U::Covariance) {
                    histogramCovarianceData = U::loadUnfoldedMatrices(unfoldingInput.get(), hist, options, errorType, U::CovarianceMatrix, systematicsSetComplete);
                    histogramCorrelationData = U::loadUnfoldedMatrices(unfoldingInput.get(), hist, options, errorType, U::CorrelationMatrix, systematicsSetComplete);
                }

                const std::unique_ptr<TH1> histNominal = std::move(histogramsData.first);
                const std::unique_ptr<TH1> histNominalPseudoData = std::move(histogramsPseudoData.first);
                std::unordered_map<std::string, std::unique_ptr<TH1>> histMap = std::move(histogramsData.second);
                histErrorMap.emplace(errorType, std::move(histogramsErrorData.second));

                const std::string nominalTree(S::TreeNominal);
                auto truthNominal = std::unique_ptr<TH1>(migrationInput->Get<TH1>(U::histogramName(nominalTree, U::Signal, hist.quantityY).c_str()));
                if (truthNominal == nullptr) {
                    std::cerr << "Missing histogram " << U::histogramName(nominalTree, U::Signal, hist.quantityY) << '\n';
                    return TN::returnError(TN::IOError::InputHistogramMissing);
                }
                truthNominal = TN::Histograms::H1D::rebin(truthNominal.get(), hist.binEdgesY(options));
                TN::Histograms::H1D::divideByBinWidth(truthNominal.get());
                truthNominal->Scale(TN::LuminosityInverse);

                const bool useFemtoBarn = !unfoldingConfig->normalized() && histNominal->GetMaximum() < 0.01;
                // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
                const std::string crossSectionLabel = unfoldingConfig->normalized() ? "1/#sigma d#sigma / dx [GeV^{-1}]" : (useFemtoBarn ? "d#sigma / dx [fb/GeV]" : "d#sigma / dx [pb/GeV]");

                if (useFemtoBarn) {
                    histNominal->Scale(TN::Units::Femto);
                    histNominalPseudoData->Scale(TN::Units::Femto);
                    truthNominal->Scale(TN::Units::Femto);
                }

                if (configMgr->jobConfig()->normalized()) {
                    histNominal->Scale(1. / histNominal->Integral());
                    histNominalPseudoData->Scale(1. / histNominalPseudoData->Integral());
                    truthNominal->Scale(1. / truthNominal->Integral());
                    for (const auto &[_, h] : histMap) {
                        h->Scale(1. / h->Integral());
                    }
                }

                // Summary map
                std::unordered_map<S::Summary, std::vector<TH1 *>> summaryMap1down;
                std::unordered_map<S::Summary, std::vector<TH1 *>> summaryMap1up;
                std::unordered_map<S::SummaryTheory, std::vector<TH1 *>> summaryMapTheory1down;
                std::unordered_map<S::SummaryTheory, std::vector<TH1 *>> summaryMapTheory1up;

                // Plotting
                histNominal->SetTitle("Nominal");
                histNominal->SetFillStyle(0);
                histNominal->SetFillColor(TN::BaseColor::Black);
                histNominal->SetLineColor(TN::BaseColor::Black);

                histNominalPseudoData->SetTitle("Unfolded data");
                histNominalPseudoData->SetFillStyle(0);
                histNominalPseudoData->SetFillColor(TN::BaseColor::Blue);
                histNominalPseudoData->SetLineColor(TN::BaseColor::Blue);

                truthNominal->SetTitle("Particle-level");
                truthNominal->SetFillStyle(0);
                truthNominal->SetFillColor(TN::BaseColor::Black);
                truthNominal->SetLineColor(TN::BaseColor::Black);

                // closure
                canvas = TN::createCanvas(TN::PlotSize::Square);
                TN::plotClosure(title,
                                truthNominal.get(),
                                histNominalPseudoData.get(),
                                {},
                                {},
                                crossSectionLabel,
                                canvas.get());
                TN::drawLabels(TN::Ratio::Large,
                               canvas.get(),
                               configMgr->globalConfig()->publication(),
                               label1.str(),
                               label2Pure.str(),
                               "Nominal",
                               configMgr->globalConfig()->sqrtS());

                if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                    canvas->SaveAs((categoryName + ".pdf").c_str());
                }
                canvas.reset();

                for (const S::Info &sys : systematicsSetComplete) {
                    std::stringstream label3;
                    label3 << sys.name;
                    if (unfoldingConfig->debugPlots() || errorTypes.size() > 1) {
                        label3 << ", " << U::errorTypeToString(errorType);
                    }

                    canvas = TN::createCanvas(TN::PlotSize::Square);
                    const std::string categoryName = std::string(baseName).append("_").append(sys.name);
                    if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                        if (!openFiles.contains(categoryName)) {
                            canvas->SaveAs((categoryName + ".pdf[").c_str());
                            openFiles.insert(categoryName);
                        }
                    }
                    canvas.reset();

                    if (sys.type != S::StressTest && errorType == U::Direct && systematicsSet.contains(sys)) {
                        // Migration matrices
                        std::string sysVaried;

                        const std::vector<std::string> suffixes = sys.symmetrize ? std::vector<std::string>({"__1up"}) : std::vector<std::string>({"__1up", "__1down"});
                        for (const std::string &suffix : suffixes) {
                            canvas = TN::createCanvas(TN::PlotSize::Square);
                            sysVaried = sys.name + suffix;
                            matrix = U::normalizedMigrationMatrix(migrationMatrixMap.at(sysVaried).get(), true);
                            TN::draw2D(canvas.get(),
                                       matrix.get(),
                                       paletteMap.at(TN::Palette::Blue),
                                       "colz text",
                                       TN::Quantity::title(hist.quantityX, v.channel),
                                       TN::Quantity::title(hist.quantityY, v.channel),
                                       "");
                            TN::draw2DCustomLabels(matrix.get(), hist.binEdgesX(options), hist.binEdgesY(options));
                            matrix->GetZaxis()->SetRangeUser(0, 1);

                            TN::drawLabels2D(canvas.get(),
                                             configMgr->globalConfig()->publication(),
                                             "migration matrix",
                                             sysVaried,
                                             configMgr->globalConfig()->sqrtS());

                            if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                                canvas->SaveAs((categoryName + ".pdf").c_str());
                            }
                            canvas.reset();

                            canvas = TN::createCanvas(TN::PlotSize::Square);
                            matrix = U::normalizedMigrationMatrix(TN::Histograms::H2D::rebin(migrationMatrixMap.at(sysVaried).get(),
                                                                                             hist.binEdgesY(options),
                                                                                             hist.binEdgesY(options))
                                                                      .get(),
                                                                  true);
                            TN::draw2D(canvas.get(),
                                       matrix.get(),
                                       paletteMap.at(TN::Palette::Blue),
                                       "colz text",
                                       TN::Quantity::title(hist.quantityX, v.channel),
                                       TN::Quantity::title(hist.quantityY, v.channel),
                                       "");
                            TN::draw2DCustomLabels(matrix.get(), hist.binEdgesY(options), hist.binEdgesY(options));
                            matrix->GetZaxis()->SetRangeUser(0, 1);

                            TN::drawLabels2D(canvas.get(),
                                             configMgr->globalConfig()->publication(),
                                             "migration matrix (\"squared\")",
                                             sysVaried,
                                             configMgr->globalConfig()->sqrtS());

                            if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                                canvas->SaveAs((categoryName + ".pdf").c_str());
                            }
                            canvas.reset();
                        }

                        // Acceptance & efficiency
                        canvas = TN::createCanvas(TN::PlotSize::Square);
                        TN::plotAcceptanceEfficiency(sys,
                                                     title,
                                                     true,
                                                     migrationMatrixNominal.get(),
                                                     migrationMatrixMap,
                                                     canvas.get());
                        TN::drawLabels(TN::Ratio::Large,
                                       canvas.get(),
                                       configMgr->globalConfig()->publication(),
                                       label1.str(),
                                       label2Pure.str(),
                                       sys.name,
                                       configMgr->globalConfig()->sqrtS());

                        if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                            canvas->SaveAs((categoryName + ".pdf").c_str());
                        }
                        canvas.reset();

                        canvas = TN::createCanvas(TN::PlotSize::Square);
                        TN::plotAcceptanceEfficiency(sys,
                                                     title,
                                                     false,
                                                     migrationMatrixNominal.get(),
                                                     migrationMatrixMap,
                                                     canvas.get());
                        TN::drawLabels(TN::Ratio::Large,
                                       canvas.get(),
                                       configMgr->globalConfig()->publication(),
                                       label1.str(),
                                       label2Pure.str(),
                                       sys.name,
                                       configMgr->globalConfig()->sqrtS());

                        if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                            canvas->SaveAs((categoryName + ".pdf").c_str());
                        }
                        canvas.reset();
                    }

                    // Distributions
                    if (sys.type == S::StressTest) {
                        auto migrationMatrix = std::unique_ptr<TH2>(migrationInput->Get<TH2>(U::histogramName(nominalTree, U::MigrationMatrix, hist.quantityX).c_str()));
                        if (migrationMatrix == nullptr) {
                            std::cerr << "Missing histogram " << U::histogramName(nominalTree, U::MigrationMatrix, hist.quantityX) << '\n';
                            return TN::returnError(TN::IOError::InputHistogramMissing);
                        }

                        auto dataNominal = std::unique_ptr<TH1>(migrationInput->Get<TH1>(U::histogramName(nominalTree, U::Data, hist.quantityX).c_str()));
                        if (dataNominal == nullptr) {
                            std::cerr << "Missing histogram " << U::histogramName(nominalTree, U::Data, hist.quantityX) << '\n';
                            return TN::returnError(TN::IOError::InputHistogramMissing);
                        }
                        dataNominal->SetTitle("Data (w/o bkg.)");
                        U::acceptanceCorrection(configMgr->unfolding()->acceptanceMode(), migrationMatrix.get(), dataNominal.get());
                        if (options.removeLastBin) {
                            dataNominal = TN::Histograms::H1D::removeLastBin(dataNominal.get(), hist.binEdgesX(options));
                        }

                        auto bkgNominal = std::unique_ptr<TH1>(migrationInput->Get<TH1>(U::histogramName(nominalTree, U::Background, hist.quantityX).c_str()));
                        if (bkgNominal == nullptr) {
                            std::cerr << "Missing histogram " << U::histogramName(nominalTree, U::Background, hist.quantityX) << '\n';
                            return TN::returnError(TN::IOError::InputHistogramMissing);
                        }
                        if (options.removeLastBin) {
                            bkgNominal = TN::Histograms::H1D::removeLastBin(bkgNominal.get(), hist.binEdgesX(options));
                        }
                        dataNominal->Add(bkgNominal.get(), -1);

                        std::unique_ptr<TGraphAsymmErrors> graphDataStatReco = TN::createUncertaintyBand(dataNominal.get(), "", std::vector<TH1 *>(), true);
                        graphDataStatReco->SetTitle("Data Stat. Unc.");

                        auto recoReweighted = std::unique_ptr<TH1>(migrationInput->Get<TH1>(U::histogramName(sys.name + "__1up", U::Signal, hist.quantityX, "matched").c_str()));
                        if (recoReweighted == nullptr) {
                            std::cerr << "Missing histogram " << U::histogramName(sys.name + "__1up", U::Signal, hist.quantityX, "matched") << '\n';
                            return TN::returnError(TN::IOError::InputHistogramMissing);
                        }
                        recoReweighted->SetTitle("Rew. matched reco");
                        recoReweighted->SetLineColor(TN::BaseColor::Red);
                        if (options.removeLastBin) {
                            recoReweighted = TN::Histograms::H1D::removeLastBin(recoReweighted.get(), hist.binEdgesX(options));
                        }

                        auto recoFull = std::unique_ptr<TH1>(migrationInput->Get<TH1>(U::histogramName(nominalTree, U::Signal, hist.quantityX, "matched").c_str()));
                        if (recoFull == nullptr) {
                            std::cerr << "Missing histogram " << U::histogramName(nominalTree, U::Signal, hist.quantityX, "matched") << '\n';
                            return TN::returnError(TN::IOError::InputHistogramMissing);
                        }
                        recoFull->SetTitle("Nominal matched reco");
                        recoFull->SetLineStyle(kDotted);
                        if (options.removeLastBin) {
                            recoFull = TN::Histograms::H1D::removeLastBin(recoFull.get(), hist.binEdgesX(options));
                        }

                        auto truthStress = std::unique_ptr<TH1>(migrationInput->Get<TH1>(U::histogramName(sys.name + "__1up", U::Signal, hist.quantityY).c_str()));
                        if (truthStress == nullptr) {
                            std::cerr << "Missing histogram " << U::histogramName(sys.name + "__1up", U::Signal, hist.quantityY) << '\n';
                            return TN::returnError(TN::IOError::InputHistogramMissing);
                        }
                        truthStress->SetTitle("Reweighted truth");
                        truthStress = TN::Histograms::H1D::rebin(truthStress.get(), hist.binEdgesY(options));
                        TN::Histograms::H1D::divideByBinWidth(truthStress.get());
                        truthStress->Scale(TN::LuminosityInverse);
                        if (useFemtoBarn) {
                            truthStress->Scale(TN::Units::Femto);
                        }
                        if (configMgr->jobConfig()->normalized()) {
                            truthStress->Scale(1. / truthStress->Integral());
                        }

                        TH1 *unfoldedStress = histMap.at(sys.name + "__1up").get();
                        if (useFemtoBarn) {
                            unfoldedStress->Scale(TN::Units::Femto);
                        }
                        unfoldedStress->SetTitle("Stress test result");
                        unfoldedStress->SetFillStyle(0);
                        unfoldedStress->SetFillColor(TN::BaseColor::Red);
                        unfoldedStress->SetLineColor(TN::BaseColor::Red);

                        truthNominal->SetLineStyle(kDotted);
                        truthNominal->SetTitle("Nominal truth");
                        const std::unique_ptr<TH1> mcStatRelative1up = U::relativeDelta(histNominal.get(), histMap.at(sysStatMC1up.name).get(), false);
                        const std::unique_ptr<TH1> mcStatRelative1down = U::relativeDelta(histNominal.get(), histMap.at(sysStatMC1down.name).get(), false);
                        std::vector<std::unique_ptr<TH1>> dataStat;
                        dataStat.emplace_back(U::relativeCorrection(truthStress.get(), mcStatRelative1up.get(), 1.0));
                        dataStat.emplace_back(U::relativeCorrection(truthStress.get(), mcStatRelative1down.get(), 1.0));
                        std::unique_ptr<TGraphAsymmErrors> graphMCStat = TN::createUncertaintyBand(truthStress.get(), "", dataStat, false);
                        graphMCStat->SetTitle("MC Stat. Unc.");

                        // reweighting function
                        if (sys.category == S::StressTestData) {
                            auto histReweighting = std::unique_ptr<TH1>(reweightingInput->Get<TH1>(U::unfoldedName(hist.quantityY, U::Direct, U::Distribution, nominalTree, "inversion_unfolding_ratio").c_str()));
                            if (histReweighting == nullptr) {
                                std::cerr << "Missing histogram " << U::unfoldedName(hist.quantityY, U::Direct, U::Distribution, nominalTree, "inversion_unfolding_ratio") << '\n';
                                return TN::returnError(TN::IOError::InputHistogramMissing);
                            }
                            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
                            const double minValue = TN::getMinValue({histReweighting.get()}) * TN::PLOT_DEFAULT_RANGE_SCALE_MIN;
                            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
                            const double maxValue = TN::getMaxValue({histReweighting.get()}) * TN::PLOT_DEFAULT_RANGE_SCALE_MAX;
                            histReweighting->SetMinimum(minValue);
                            histReweighting->SetMaximum(maxValue);
                            auto functionReweighting = std::unique_ptr<TF1>(reweightingInput->Get<TF1>(U::unfoldedName(hist.quantityY, U::Direct, U::Distribution, nominalTree, "inversion_weight_function").c_str()));
                            if (functionReweighting == nullptr) {
                                std::cerr << "Missing function " << U::unfoldedName(hist.quantityY, U::Direct, U::Distribution, nominalTree, "inversion_weight_function") << '\n';
                                return TN::returnError(TN::IOError::InputFunctionMissing);
                            }

                            canvas = TN::createCanvas(TN::PlotSize::Square);
                            TN::draw1D(canvas.get(),
                                       {histReweighting.get()},
                                       {},
                                       {},
                                       "hist",
                                       TN::Ratio::Disabled,
                                       title,
                                       "Ratio",
                                       "Ratio",
                                       0,
                                       0,
                                       false,
                                       false,
                                       false);
                            functionReweighting->SetLineColor(TN::BaseColor::Red);
                            functionReweighting->Draw("same");
                            TN::drawLabels(TN::Ratio::Disabled,
                                           canvas.get(),
                                           configMgr->globalConfig()->publication(),
                                           label1.str(),
                                           unfoldingConfig->debugPlots() ? label2.str() : label2Pure.str(),
                                           label3.str(),
                                           configMgr->globalConfig()->sqrtS());

                            if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                                canvas->SaveAs((categoryName + ".pdf").c_str());
                            }
                            canvas.reset();
                        }

                        // reweighting
                        canvas = TN::createCanvas(TN::PlotSize::Square);
                        TN::plotClosure(title,
                                        dataNominal.get(),
                                        recoReweighted.get(),
                                        {recoFull.get()},
                                        {graphDataStatReco.get()},
                                        "Events",
                                        canvas.get());
                        TN::drawLabels(TN::Ratio::Large,
                                       canvas.get(),
                                       configMgr->globalConfig()->publication(),
                                       label1.str(),
                                       unfoldingConfig->debugPlots() ? label2.str() : label2Pure.str(),
                                       label3.str(),
                                       configMgr->globalConfig()->sqrtS());

                        if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                            canvas->SaveAs((categoryName + ".pdf").c_str());
                        }
                        canvas.reset();

                        // closure
                        canvas = TN::createCanvas(TN::PlotSize::Square);
                        TN::plotClosure(title,
                                        truthStress.get(),
                                        unfoldedStress,
                                        {truthNominal.get()},
                                        {graphMCStat.get()},
                                        crossSectionLabel,
                                        canvas.get());
                        TN::drawLabels(TN::Ratio::Large,
                                       canvas.get(),
                                       configMgr->globalConfig()->publication(),
                                       label1.str(),
                                       unfoldingConfig->debugPlots() ? label2.str() : label2Pure.str(),
                                       label3.str(),
                                       configMgr->globalConfig()->sqrtS());

                        if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                            canvas->SaveAs((categoryName + ".pdf").c_str());
                        }
                        canvas.reset();

                        // add to summary
                        auto [itStressDown, insertedStressDown] = summaryMap1down.emplace(S::StressTestSummary, std::vector<TH1 *>());
                        auto [itStressUp, insertedStressUp] = summaryMap1up.emplace(S::StressTestSummary, std::vector<TH1 *>());
                        const std::unique_ptr<TH1> unfoldedStressRelativeDelta = U::relativeDelta(truthStress.get(), unfoldedStress, false);
                        auto [itStress1up, insertedStress1up] = histMap.emplace(sys.name + "__1up_reweighted", U::relativeCorrection(histNominal.get(), unfoldedStressRelativeDelta.get(), 1.0));
                        auto [itStress1down, insertedStress1down] = histMap.emplace(sys.name + "__1down_reweighted", S::symmetrize(histNominal.get(), itStress1up->second.get()));
                        itStressUp->second.emplace_back(itStress1up->second.get());
                        itStressDown->second.emplace_back(itStress1down->second.get());
                    } else {
                        canvas = TN::createCanvas(TN::PlotSize::Square);
                        TN::plotSystematics(sys,
                                            title,
                                            errorType,
                                            crossSectionLabel,
                                            useFemtoBarn,
                                            histNominal.get(),
                                            histMap,
                                            summaryMap1up,
                                            summaryMap1down,
                                            summaryMapTheory1up,
                                            summaryMapTheory1down,
                                            canvas.get());
                        TN::drawLabels(TN::Ratio::Large,
                                       canvas.get(),
                                       configMgr->globalConfig()->publication(),
                                       label1.str(),
                                       unfoldingConfig->debugPlots() ? label2.str() : label2Pure.str(),
                                       label3.str(),
                                       configMgr->globalConfig()->sqrtS());

                        if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                            canvas->SaveAs((categoryName + ".pdf").c_str());
                        }
                        canvas.reset();
                    }

                    // Covariance & correlation matrices
                    if (sys.type != S::StressTest && (errorType == U::Direct || errorType == U::Covariance)) {
                        canvas = TN::createCanvas(TN::PlotSize::Square);
                        TH2 *covarianceMatrix = histogramCovarianceData.at(sys.name).get();
                        TN::draw2D(canvas.get(),
                                   covarianceMatrix,
                                   paletteMap.at(TN::Palette::Purple),
                                   "colz",
                                   TN::Quantity::title(hist.quantityX, v.channel),
                                   TN::Quantity::title(hist.quantityX, v.channel),
                                   "",
                                   hist.logx,
                                   hist.logy);
                        TN::draw2DCustomLabels(covarianceMatrix, hist.binEdgesY(options), hist.binEdgesY(options));

                        TN::drawLabels2D(canvas.get(),
                                         configMgr->globalConfig()->publication(),
                                         "covariance matrix",
                                         label3.str(),
                                         configMgr->globalConfig()->sqrtS());

                        if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                            canvas->SaveAs((categoryName + ".pdf").c_str());
                        }
                        canvas.reset();

                        canvas = TN::createCanvas(TN::PlotSize::Square);
                        TH2 *correlationMatrix = histogramCorrelationData.at(sys.name).get();
                        TN::draw2D(canvas.get(),
                                   correlationMatrix,
                                   paletteMap.at(TN::Palette::GreenPurple),
                                   "colz text",
                                   TN::Quantity::title(hist.quantityX, v.channel),
                                   TN::Quantity::title(hist.quantityX, v.channel),
                                   "",
                                   hist.logx,
                                   hist.logy);
                        TN::draw2DCustomLabels(correlationMatrix, hist.binEdgesY(options), hist.binEdgesY(options));
                        correlationMatrix->GetZaxis()->SetRangeUser(-1, 1);

                        TN::drawLabels2D(canvas.get(),
                                         configMgr->globalConfig()->publication(),
                                         "correlation matrix",
                                         label3.str(),
                                         configMgr->globalConfig()->sqrtS());

                        if (!summaryOnly && !nominalMMOnly && !nominalAccEffOnly) {
                            canvas->SaveAs((categoryName + ".pdf").c_str());
                        }
                        canvas.reset();
                    }
                }

                if (nominalMMOnly || nominalAccEffOnly) {
                    continue;
                }

                // Build the summary histogram
                std::stringstream label3;
                if (unfoldingConfig->debugPlots() || errorTypes.size() > 1) {
                    label3 << ", " << U::errorTypeToString(errorType);
                }

                std::vector<TH1 *> summaryHists;
                for (const S::Summary type : summaryTypes) {
                    if (!summaryMap1down.contains(type)) {
                        continue;
                    }

                    std::string summaryLabel = S::summaryToLabel(type);
                    if (type == S::MCStatSummary && systematics != S::StressTest) {
                        summaryLabel.append(" + lumi.");
                    }
                    if (type == S::TotalSummary && systematics == S::StressTest) {
                        summaryLabel = "total stat.";
                    }

                    std::unique_ptr<TH1> hSummary = std::make_unique<TH1D>("ratiohist", summaryLabel.c_str(), static_cast<int>(hist.binEdgesY(options).size() - 1), hist.binEdgesY(options).data());
                    std::unique_ptr<TGraphAsymmErrors> graphRatio;
                    graphRatio = TN::createUncertaintyBand(histNominal.get(), summaryLabel, TN::join(summaryMap1down.at(type), summaryMap1up.at(type)), false);
                    graphRatio = TN::divideTGraphErrorsWithTH1(graphRatio.get(), histNominal.get());
                    for (int i = 1; i <= hSummary->GetNbinsX(); i++) {
                        const double value = std::max(std::abs(graphRatio->GetErrorYhigh(i - 1)), std::abs(graphRatio->GetErrorYlow(i - 1)));
                        hSummary->SetBinContent(i, value);
                    }
                    hSummary->SetFillStyle(0);
                    hSummary->SetFillColor(S::summaryColor.at(type));
                    hSummary->SetLineColor(S::summaryColor.at(type));
                    hSummary->SetLineStyle(S::summaryLine.at(type));
                    hSummary->SetLineWidth(2);
                    summaryHists.push_back(hSummary.release());
                }

                if (summaryHists.empty()) {
                    continue;
                }

                float sysMax = configMgr->jobConfig()->sysMax();
                if (hist.sysMax > 0 && hist.sysMax != sysMax) {
                    sysMax = hist.sysMax;
                }
                if (systematics == S::StressTest) {
                    sysMax = 0.2; // NOLINT(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
                }
                summaryHists.front()->SetMinimum(0);
                summaryHists.front()->SetMaximum(sysMax);

                std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
                TN::draw1D(canvas.get(),
                           summaryHists,
                           "hist",
                           TN::Ratio::Disabled,
                           TN::Quantity::title(hist.quantityX, v.channel),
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
                               unfoldingConfig->debugPlots() ? label2.str() : label2Pure.str(),
                               label3.str(),
                               configMgr->globalConfig()->sqrtS());

                if (!openFiles.contains(baseNameSummary)) {
                    canvas->SaveAs((baseNameSummary + ".pdf[").c_str());
                    openFiles.insert(baseNameSummary);
                }

                canvas->SaveAs((baseNameSummary + ".pdf").c_str());
                canvas.reset();

                // Theory summary
                if (systematics == S::Theory) {
                    summaryMapTheory1down.emplace(S::TheoryTotalSummary, summaryMap1down.at(S::TheorySignalSummary));
                    summaryMapTheory1up.emplace(S::TheoryTotalSummary, summaryMap1up.at(S::TheorySignalSummary));

                    std::stringstream label3;
                    label3 << "Theory summary";
                    if (unfoldingConfig->debugPlots() || errorTypes.size() > 1) {
                        label3 << ", " << U::errorTypeToString(errorType);
                    }

                    std::vector<TH1 *> summaryHists;
                    std::vector<TH1 *> summaryHists1up;
                    std::vector<TH1 *> summaryHists1down;
                    for (const S::SummaryTheory type : S::summaryTypesTheory) {
                        if (!summaryMapTheory1down.contains(type)) {
                            continue;
                        }

                        const std::string summaryLabel = S::summaryToLabelTheory(type);
                        std::unique_ptr<TH1> histRatio = std::make_unique<TH1D>("ratiohist", summaryLabel.c_str(), static_cast<int>(hist.binEdgesY(options).size() - 1), hist.binEdgesY(options).data());
                        std::unique_ptr<TH1> histRatio1up = std::make_unique<TH1D>("ratiohist1up", summaryLabel.c_str(), static_cast<int>(hist.binEdgesY(options).size() - 1), hist.binEdgesY(options).data());
                        std::unique_ptr<TH1> histRatio1down = std::make_unique<TH1D>("ratiohist1down", summaryLabel.c_str(), static_cast<int>(hist.binEdgesY(options).size() - 1), hist.binEdgesY(options).data());
                        std::unique_ptr<TGraphAsymmErrors> graphRatio;
                        graphRatio = TN::createUncertaintyBand(histNominal.get(), summaryLabel, TN::join(summaryMapTheory1down.at(type), summaryMapTheory1up.at(type)), false);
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
                               TN::Quantity::title(hist.quantityX, v.channel),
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
                                   unfoldingConfig->debugPlots() ? label2.str() : label2Pure.str(),
                                   label3.str(),
                                   configMgr->globalConfig()->sqrtS());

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
                               TN::Quantity::title(hist.quantityX, v.channel),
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
                                   unfoldingConfig->debugPlots() ? label2.str() : label2Pure.str(),
                                   label3.str() + ", +1 #sigma",
                                   configMgr->globalConfig()->sqrtS());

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
                               TN::Quantity::title(hist.quantityX, v.channel),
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
                                   unfoldingConfig->debugPlots() ? label2.str() : label2Pure.str(),
                                   label3.str() + ", -1 #sigma",
                                   configMgr->globalConfig()->sqrtS());

                    if (!openFiles.contains(baseNameSummary)) {
                        canvas->SaveAs((baseNameSummary + ".pdf[").c_str());
                        openFiles.insert(baseNameSummary);
                    }

                    canvas->SaveAs((baseNameSummary + ".pdf").c_str());
                    canvas.reset();
                }

                // Symmetric summary
                std::vector<TH1 *> summaryHists1Down;
                std::vector<TH1 *> summaryHists1Up;
                for (size_t s{}; s < summaryTypesGrouped.size(); s++) {
                    const S::Summary type = summaryTypesGrouped[s];

                    std::string summaryLabel = S::summaryToLabel(type);
                    if (type == S::MCStatSummary && systematics != S::StressTest) {
                        summaryLabel.append(" + lumi.");
                    }
                    if (type == S::TotalSummary && systematics == S::StressTest) {
                        summaryLabel = "total stat.";
                    }

                    std::vector<TH1 *> summaryHists;
                    if (type == S::TotalSummary) {
                        summaryHists.insert(summaryHists.end(), summaryMap1up.at(type).begin(), summaryMap1up.at(type).end());
                        summaryHists.insert(summaryHists.end(), summaryMap1down.at(type).begin(), summaryMap1down.at(type).end());
                    } else {
                        for (size_t j{}; j <= s; j++) {
                            if (summaryTypesGrouped[j] == S::DetectorSummary) {
                                for (const S::Summary detS : S::summaryTypesDetector) {
                                    if (!summaryMap1down.contains(detS)) {
                                        continue;
                                    }

                                    summaryHists.insert(summaryHists.end(), summaryMap1up.at(detS).begin(), summaryMap1up.at(detS).end());
                                    summaryHists.insert(summaryHists.end(), summaryMap1down.at(detS).begin(), summaryMap1down.at(detS).end());
                                }
                            }

                            if (!summaryMap1down.contains(summaryTypesGrouped[j])) {
                                continue;
                            }

                            summaryHists.insert(summaryHists.end(), summaryMap1up.at(summaryTypesGrouped[j]).begin(), summaryMap1up.at(summaryTypesGrouped[j]).end());
                            summaryHists.insert(summaryHists.end(), summaryMap1down.at(summaryTypesGrouped[j]).begin(), summaryMap1down.at(summaryTypesGrouped[j]).end());
                        }
                    }

                    std::unique_ptr<TH1> h1up = std::make_unique<TH1D>("ratiohist_1up", summaryLabel.c_str(), static_cast<int>(hist.binEdgesY(options).size() - 1), hist.binEdgesY(options).data());
                    std::unique_ptr<TH1> h1down = std::make_unique<TH1D>("ratiohist_1down", summaryLabel.c_str(), static_cast<int>(hist.binEdgesY(options).size() - 1), hist.binEdgesY(options).data());
                    std::unique_ptr<TGraphAsymmErrors> graphRatio;
                    graphRatio = TN::createUncertaintyBand(histNominal.get(), summaryLabel, summaryHists, false);
                    graphRatio = TN::divideTGraphErrorsWithTH1(graphRatio.get(), histNominal.get());
                    for (int i = 1; i <= h1up->GetNbinsX(); i++) {
                        h1up->SetBinContent(i, graphRatio->GetErrorYhigh(i - 1));
                        h1down->SetBinContent(i, -graphRatio->GetErrorYlow(i - 1));
                    }
                    for (TH1 *h : {h1up.get(), h1down.get()}) {
                        h->SetFillColor(S::summaryColorGrouped.at(type));
                        h->SetLineColor(S::summaryColorGroupedLine.at(type));
                    }
                    summaryHists1Up.push_back(h1up.release());
                    summaryHists1Down.push_back(h1down.release());
                }

                std::ranges::reverse(summaryHists1Up);
                std::ranges::reverse(summaryHists1Down);

                summaryHists1Up.front()->SetMinimum(-sysMax);
                summaryHists1Up.front()->SetMaximum(sysMax);
                summaryHists1Down.front()->SetMinimum(-sysMax);
                summaryHists1Down.front()->SetMaximum(sysMax);

                canvas = TN::createCanvas(TN::PlotSize::Square);
                TN::draw1D(canvas.get(),
                           TN::join(summaryHists1Up, summaryHists1Down),
                           "hist",
                           TN::Ratio::Disabled,
                           TN::Quantity::title(hist.quantityX, v.channel),
                           "Relative uncertainty",
                           "Ratio",
                           0,
                           0,
                           hist.logx,
                           false,
                           false);
                std::ranges::reverse(summaryHists1Up);
                TN::drawLegend(canvas.get(), summaryHists1Up, TN::Legend::Fill, LEGEND_X_SUMMARY_SYMM, LEGEND_Y_SUMMARY_SYMM, 2, TN::Ratio::Disabled, true);
                TN::drawLabels(TN::Ratio::Disabled,
                               canvas.get(),
                               configMgr->globalConfig()->publication(),
                               label1.str(),
                               unfoldingConfig->debugPlots() ? label2.str() : label2Pure.str(),
                               label3.str(),
                               configMgr->globalConfig()->sqrtS());

                canvas->SaveAs((baseNameSummary + ".pdf").c_str());

                if (archive) {
                    const std::string plotPath = std::string(outputPlots).append("/").append(baseFileName).append("_summary");
                    const std::string plotName = std::string(plotPath).append("/").append(hist.name);
                    std::filesystem::create_directories(plotPath);
                    canvas->SaveAs((plotName + ".eps").c_str());
                    canvas->SaveAs((plotName + ".pdf").c_str());
                    // canvas->SaveAs((plotName + ".png").c_str());
                }
            }

            if (unfoldingConfig->NToysSys() == 0 || unfoldingConfig->NToysTotal() == 0 || summaryOnly) {
                continue;
            }

            // Uncertainties comparison
            for (const S::Info &sys : systematicsSetFilteredComplete) {
                std::stringstream label3;
                label3 << sys.name;
                const std::string title = TN::Quantity::title(hist.quantityX, v.channel);

                std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);

                TN::plotSystematicsError(sys.name,
                                         title,
                                         histErrorMap,
                                         canvas.get());
                TN::drawLabels(TN::Ratio::Large,
                               canvas.get(),
                               configMgr->globalConfig()->publication(),
                               label1.str(),
                               unfoldingConfig->debugPlots() ? label2.str() : label2Pure.str(),
                               label3.str(),
                               configMgr->globalConfig()->sqrtS());

                const std::string categoryName = std::string(baseName).append("_").append(sys.name);
                if (!openFiles.contains(categoryName)) {
                    canvas->SaveAs((categoryName + ".pdf[").c_str());
                    openFiles.insert(categoryName);
                }

                canvas->SaveAs((categoryName + ".pdf").c_str());
            }
        }

        std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
        for (const std::string &fileName : openFiles) {
            canvas->SaveAs((fileName + ".pdf]").c_str());
        }
    }

    return 0;
}
