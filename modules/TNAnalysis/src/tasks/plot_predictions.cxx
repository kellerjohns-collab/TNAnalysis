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
#include "latex/Tables.h"
#include "plot/Elements.h"
#include "plot/Errors.h"
#include "plot/Plot.h"
#include "plot/Plot1D.h"
#include "plot/Setup.h"
#include "tools/Unfolding.h"

#include <TAttLine.h>
#include <TAttMarker.h>
#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH2.h>

#include <docopt/docopt_value.h>

#include <gsl/span>

#include <algorithm>
#include <cfloat>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis plot unfolded data and compare with predictions

Usage:
  tn_plot_predictions <config> <inputFolder> <outputBase> <outputPlots> <outputLatex> [--systematics <sys>] [-m=<mode> | --mode=<mode>] [--ttbar-reweighting] [--no-pub] [--archive]
  tn_plot_predictions (-h | --help)
  tn_plot_predictions --version

Options:
  -h --help                Show help screen.
     --version             Show version.
     --systematics <sys>   Systematics variation [default: all].
  -m --mode MODE           Unfolding mode [default: ].
     --ttbar-reweighting   Run using reweighted ttbar.
     --no-pub              Do not add publication label.
     --archive             Generate json metadata and individual plots.
)";

constexpr float LEGEND_X = 0.55;
constexpr float LEGEND_Y = 0.88;

const std::vector<int16_t> markerStyles = {kFullCrossX, kFullDiamond, kFullStar, kFullCross, kFullThreeTriangles};
const std::vector<int16_t> lineStyles = {kSolid, kDashed, kDashDotted, 5, 6};

} // namespace

int main(int argc, char **argv) // NOLINT(bugprone-exception-escape)
{
    namespace TN = TNAnalysis;
    namespace S = TNAnalysis::Systematics;
    namespace U = TNAnalysis::Unfolding;

    std::string config;
    std::string inputFolder;
    std::string outputBase;
    std::string outputPlots;
    std::string outputLatex;
    std::string mode;
    S::Type systematics = S::Unknown;
    bool ttbarReweighting{false};
    bool noPublicationLabel{false};
    bool archive{false};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        inputFolder = args["<inputFolder>"].asString();
        outputBase = args["<outputBase>"].asString();
        outputPlots = args["<outputPlots>"].asString();
        outputLatex = args["<outputLatex>"].asString();
        mode = args["--mode"].asString();
        ttbarReweighting = args["--ttbar-reweighting"].asBool();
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

    const std::string jobLabel = configMgr->jobConfig()->label();
    if (noPublicationLabel) {
        configMgr->globalConfig()->setPublication(TN::Publication::NoLabel);
    }

    // Unfolding config
    const TN::UnfoldingConfig *unfoldingConfig = configMgr->unfolding();
    const std::string unfoldingTypeString = unfoldingConfig->typeString();
    unfoldingConfig->print();

    TN::Histograms::Options options;
    options.removeLastBin = unfoldingConfig->removeOverflowBin();
    options.lineOnly = true;

    // Predictions sets
    std::vector<std::pair<std::string, std::vector<TN::PredictionSet>>> predictionSets = configMgr->jobConfig()->predictionSets();
    if (predictionSets.empty()) {
        return TN::returnError(TN::ConfigError::NoSamplesConfigured);
    }

    int status{};
    for (size_t i{}; i < predictionSets.size(); i++) {
        std::cout << "Prediction set " << i << ": " << predictionSets.at(i).first << "\n";
        for (TN::PredictionSet &set : predictionSets.at(i).second) {
            std::cout << "  " << set.label << '\n';
            for (TN::Histograms::Source &prediction : set.samples) {
                std::cout << "    " << prediction.sample->label << '\n';
                TN::FS::openFiles(&prediction, inputFolder, true, false, &status);
            }
        }
    }
    std::cout << '\n';

    if (status != 0) {
        return status;
    }

    // Predictions systematics
    std::set<S::Info> predictionsSystematics;
    predictionsSystematics.emplace(S::Theory, std::string(S::OutTheoryCrossSectionPrediction) + "_signal__1up", S::TheoryCrossSection);
    predictionsSystematics.emplace(S::Theory, std::string(S::OutTheoryCrossSectionPrediction) + "_signal__1down", S::TheoryCrossSection);
    predictionsSystematics.emplace(S::Theory, std::string(S::OutTheoryPDF4LHCAlphaSVariation) + "_signal__1up", S::TheoryPDF4LHCAlphaSVariation);
    predictionsSystematics.emplace(S::Theory, std::string(S::OutTheoryPDF4LHCAlphaSVariation) + "_signal__1down", S::TheoryPDF4LHCAlphaSVariation);
    // predictionsSystematics.emplace(S::Theory, std::string(S::OutTheoryScaleCombined) + "_signal__1up", S::TheoryScaleCombined);
    // predictionsSystematics.emplace(S::Theory, std::string(S::OutTheoryScaleCombined) + "_signal__1down", S::TheoryScaleCombined);
    predictionsSystematics.emplace(S::Theory, std::string(S::OutTheoryScaleRenormalisation) + "_signal__1up", S::TheoryScaleRenormalisation);
    predictionsSystematics.emplace(S::Theory, std::string(S::OutTheoryScaleRenormalisation) + "_signal__1down", S::TheoryScaleRenormalisation);
    predictionsSystematics.emplace(S::Theory, std::string(S::OutTheoryScaleFactorisation) + "_signal__1up", S::TheoryScaleFactorisation);
    predictionsSystematics.emplace(S::Theory, std::string(S::OutTheoryScaleFactorisation) + "_signal__1down", S::TheoryScaleFactorisation);

    // Initialize systematics
    const std::string nominalTree = std::string(S::TreeNominal);
    const std::string sysTotal = std::string(S::OutTotal);
    const std::string sysTotal1up = std::string(S::OutTotal) + "__1up";
    const std::string sysTotal1down = std::string(S::OutTotal) + "__1down";
    const std::string sysTotalNoDRDS1up = std::string(S::OutTotalNoDRDS) + "__1up";
    const std::string sysTotalNoDRDS1down = std::string(S::OutTotalNoDRDS) + "__1down";
    const std::string sysDetector1up = std::string(S::OutFullSysSumDetector) + "__1up";
    const std::string sysDetector1down = std::string(S::OutFullSysSumDetector) + "__1down";
    const std::string sysTheory1up = std::string(S::OutFullSysSumTheory) + "__1up";
    const std::string sysTheory1down = std::string(S::OutFullSysSumTheory) + "__1down";
    const std::string sysDataStat1up = std::string(S::OutStatData) + "__1up";
    const std::string sysDataStat1down = std::string(S::OutStatData) + "__1down";

    // Load and plot histograms
    const std::vector<TN::Histograms::H1D> &histograms1D = configMgr->jobConfig()->histograms1D({}, false, true, true);
    const std::vector<TN::Histograms::H2D> &histograms2D = configMgr->jobConfig()->histograms2D({}, false, true);
    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        if (v.truthMatch || v.disableUnfolding) {
            continue;
        }

        const std::string vPrefix = !v.name.empty() ? v.name + "_" : "";
        std::string vName = configMgr->id();
        if (!v.name.empty()) {
            vName += "_" + v.name;
        }

        const std::string unfoldingFileName = std::string(outputBase).append("/").append("unfolding_").append(vName).append("_").append(unfoldingTypeString).append(".root");
        const std::unique_ptr<TFile> unfoldingInput = TN::FS::openFile(unfoldingFileName, &status);
        if (status != 0) {
            return status;
        }

        std::map<std::pair<std::string, std::string>, double> mapChiSq;
        std::map<std::pair<std::string, std::string>, int> mapNDF;
        std::map<std::pair<std::string, std::string>, double> mapPVal;
        std::vector<std::string> observableList;
        std::vector<std::string> predictionList;

        std::unordered_set<std::string> openFiles;
        for (const TN::Histograms::H1D &hist : histograms1D) {
            if (hist.variation != &v) {
                continue;
            }

            if (hist.fit) {
                continue;
            }

            if (TN::Quantity::isTruth(hist.quantity)) {
                continue;
            }

            if (!hist.suffix.empty() && hist.suffix != "log") {
                continue;
            }

            std::vector<double> binEdges;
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
                    binEdges = hist2D.binEdgesY(options);
                    break;
                }
            }

            if (binEdges.empty()) {
                continue;
            }

            const std::vector<double> &binEdgesCov = TN::linearScale(binEdges.size() - 1, 0, static_cast<double>(binEdges.size() - 1));

            // Get smallest bin width
            double binWidth{DBL_MAX};
            for (size_t e{}; e < binEdges.size() - 1; e++) {
                binWidth = std::min(binWidth, binEdges.at(e + 1) - binEdges.at(e));
            }

            // Get unfolded data distribution
            const std::string unfoldedFinalName = U::unfoldedName(hist.quantity, U::DirectEnvelope, U::Distribution, nominalTree);
            const std::string unfoldedFinalName1up = U::unfoldedName(hist.quantity, U::DirectEnvelope, U::Distribution, sysTotal1up);
            const std::string unfoldedFinalName1down = U::unfoldedName(hist.quantity, U::DirectEnvelope, U::Distribution, sysTotal1down);
            const std::string unfoldedFinalNameNoDRDS1up = U::unfoldedName(hist.quantity, U::DirectEnvelope, U::Distribution, sysTotalNoDRDS1up);
            const std::string unfoldedFinalNameNoDRDS1down = U::unfoldedName(hist.quantity, U::DirectEnvelope, U::Distribution, sysTotalNoDRDS1down);
            const std::string unfoldedFinalNameDetector1up = U::unfoldedName(hist.quantity, U::DirectEnvelope, U::Distribution, sysDetector1up);
            const std::string unfoldedFinalNameDetector1down = U::unfoldedName(hist.quantity, U::DirectEnvelope, U::Distribution, sysDetector1down);
            const std::string unfoldedFinalNameTheory1up = U::unfoldedName(hist.quantity, U::DirectEnvelope, U::Distribution, sysTheory1up);
            const std::string unfoldedFinalNameTheory1down = U::unfoldedName(hist.quantity, U::DirectEnvelope, U::Distribution, sysTheory1down);
            const std::string unfoldedFinalStatDataName1up = U::unfoldedName(hist.quantity, U::DirectEnvelope, U::Distribution, sysDataStat1up);
            const std::string unfoldedFinalStatDataName1down = U::unfoldedName(hist.quantity, U::DirectEnvelope, U::Distribution, sysDataStat1down);
            const std::string covarianceFinalName = U::unfoldedName(hist.quantity, U::Direct, U::CovarianceMatrix, sysTotal);
            auto unfoldedFinal = std::unique_ptr<TH1>(unfoldingInput->Get<TH1>(unfoldedFinalName.c_str()));
            auto unfoldedFinal1up = std::unique_ptr<TH1>(unfoldingInput->Get<TH1>(unfoldedFinalName1up.c_str()));
            auto unfoldedFinal1down = std::unique_ptr<TH1>(unfoldingInput->Get<TH1>(unfoldedFinalName1down.c_str()));
            auto unfoldedFinalSysNoDRDS1up = std::unique_ptr<TH1>(unfoldingInput->Get<TH1>(unfoldedFinalNameNoDRDS1up.c_str()));
            auto unfoldedFinalSysNoDRDS1down = std::unique_ptr<TH1>(unfoldingInput->Get<TH1>(unfoldedFinalNameNoDRDS1down.c_str()));
            auto unfoldedFinalSysDetector1up = std::unique_ptr<TH1>(unfoldingInput->Get<TH1>(unfoldedFinalNameDetector1up.c_str()));
            auto unfoldedFinalSysDetector1down = std::unique_ptr<TH1>(unfoldingInput->Get<TH1>(unfoldedFinalNameDetector1down.c_str()));
            auto unfoldedFinalSysTheory1up = std::unique_ptr<TH1>(unfoldingInput->Get<TH1>(unfoldedFinalNameTheory1up.c_str()));
            auto unfoldedFinalSysTheory1down = std::unique_ptr<TH1>(unfoldingInput->Get<TH1>(unfoldedFinalNameTheory1down.c_str()));
            auto unfoldedFinalStatData1up = std::unique_ptr<TH1>(unfoldingInput->Get<TH1>(unfoldedFinalStatDataName1up.c_str()));
            auto unfoldedFinalStatData1down = std::unique_ptr<TH1>(unfoldingInput->Get<TH1>(unfoldedFinalStatDataName1down.c_str()));
            auto covarianceFinal = std::unique_ptr<TH2>(unfoldingInput->Get<TH2>(covarianceFinalName.c_str()));
            if (unfoldedFinal == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "unfoldedFinal");
            }
            if (unfoldedFinal1up == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "unfoldedFinal1up");
            }
            if (unfoldedFinal1down == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "unfoldedFinal1down");
            }
            if (unfoldedFinalSysNoDRDS1up == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "unfoldedFinalSysNoDRDS1up");
            }
            if (unfoldedFinalSysNoDRDS1down == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "unfoldedFinalSysNoDRDS1down");
            }
            if (unfoldedFinalSysDetector1up == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "unfoldedFinalSysDetector1up");
            }
            if (unfoldedFinalSysDetector1down == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "unfoldedFinalSysDetector1down");
            }
            if (unfoldedFinalSysTheory1up == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "unfoldedFinalSysTheory1up");
            }
            if (unfoldedFinalSysTheory1down == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "unfoldedFinalSysTheory1down");
            }
            if (unfoldedFinalStatData1up == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "unfoldedFinalStatData1up");
            }
            if (unfoldedFinalStatData1down == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "unfoldedFinalStatData1down");
            }
            if (covarianceFinal == nullptr) {
                return TN::returnError(TN::IOError::InputHistogramMissing, "covarianceFinal");
            }

            if (options.removeLastBin) {
                unfoldedFinal = TN::Histograms::H1D::removeLastBin(unfoldedFinal.get(), binEdges);
                unfoldedFinal1up = TN::Histograms::H1D::removeLastBin(unfoldedFinal1up.get(), binEdges);
                unfoldedFinal1down = TN::Histograms::H1D::removeLastBin(unfoldedFinal1down.get(), binEdges);
                unfoldedFinalSysNoDRDS1up = TN::Histograms::H1D::removeLastBin(unfoldedFinalSysNoDRDS1up.get(), binEdges);
                unfoldedFinalSysNoDRDS1down = TN::Histograms::H1D::removeLastBin(unfoldedFinalSysNoDRDS1down.get(), binEdges);
                unfoldedFinalSysDetector1up = TN::Histograms::H1D::removeLastBin(unfoldedFinalSysDetector1up.get(), binEdges);
                unfoldedFinalSysDetector1down = TN::Histograms::H1D::removeLastBin(unfoldedFinalSysDetector1down.get(), binEdges);
                unfoldedFinalSysTheory1up = TN::Histograms::H1D::removeLastBin(unfoldedFinalSysTheory1up.get(), binEdges);
                unfoldedFinalSysTheory1down = TN::Histograms::H1D::removeLastBin(unfoldedFinalSysTheory1down.get(), binEdges);
                unfoldedFinalStatData1up = TN::Histograms::H1D::removeLastBin(unfoldedFinalStatData1up.get(), binEdges);
                unfoldedFinalStatData1down = TN::Histograms::H1D::removeLastBin(unfoldedFinalStatData1down.get(), binEdges);
                covarianceFinal = TN::Histograms::H2D::removeLastBin(covarianceFinal.get(), binEdgesCov, binEdgesCov);
            }

            if (unfoldedFinal->GetNbinsX() != covarianceFinal->GetNbinsX()) {
                return TN::returnError(TN::ConfigError::HistogramBinningMismatch, "unfoldedFinal+covarianceFinal");
            }

            // Prepare unfolded data
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            const bool useFemtoBarn = !unfoldingConfig->normalized() && unfoldedFinal->GetMaximum() < 0.01;
            TN::Histograms::H1D::divideByBinWidth(unfoldedFinal.get());
            TN::Histograms::H1D::divideByBinWidth(unfoldedFinal1up.get());
            TN::Histograms::H1D::divideByBinWidth(unfoldedFinal1down.get());
            TN::Histograms::H1D::divideByBinWidth(unfoldedFinalSysNoDRDS1up.get());
            TN::Histograms::H1D::divideByBinWidth(unfoldedFinalSysNoDRDS1down.get());
            TN::Histograms::H1D::divideByBinWidth(unfoldedFinalSysDetector1up.get());
            TN::Histograms::H1D::divideByBinWidth(unfoldedFinalSysDetector1down.get());
            TN::Histograms::H1D::divideByBinWidth(unfoldedFinalSysTheory1up.get());
            TN::Histograms::H1D::divideByBinWidth(unfoldedFinalSysTheory1down.get());
            TN::Histograms::H1D::divideByBinWidth(unfoldedFinalStatData1up.get());
            TN::Histograms::H1D::divideByBinWidth(unfoldedFinalStatData1down.get());
            if (useFemtoBarn) {
                unfoldedFinal->Scale(TN::Units::Femto);
                unfoldedFinal1up->Scale(TN::Units::Femto);
                unfoldedFinal1down->Scale(TN::Units::Femto);
                unfoldedFinalSysNoDRDS1up->Scale(TN::Units::Femto);
                unfoldedFinalSysNoDRDS1down->Scale(TN::Units::Femto);
                unfoldedFinalSysDetector1up->Scale(TN::Units::Femto);
                unfoldedFinalSysDetector1down->Scale(TN::Units::Femto);
                unfoldedFinalSysTheory1up->Scale(TN::Units::Femto);
                unfoldedFinalSysTheory1down->Scale(TN::Units::Femto);
                unfoldedFinalStatData1up->Scale(TN::Units::Femto);
                unfoldedFinalStatData1down->Scale(TN::Units::Femto);
                covarianceFinal->Scale(TN::Units::Femto * TN::Units::Femto); // cov. contains uncertainty squares --> needs to be scaled by square
            }

            auto unfoldedFinalGraph = TN::createUncertaintyBand({unfoldedFinal.get(), unfoldedFinal1up.get(), unfoldedFinal1down.get()}, "", false);
            auto unfoldedFinalStatDataGraph = TN::createUncertaintyBand({unfoldedFinal.get(), unfoldedFinalStatData1up.get(), unfoldedFinalStatData1down.get()}, "", false);
            auto unfoldedFinalGraphSysNoDRDS = TN::createUncertaintyBand({unfoldedFinal.get(), unfoldedFinalSysNoDRDS1up.get(), unfoldedFinalSysNoDRDS1down.get()}, "", false);
            auto unfoldedFinalGraphSysDetector = TN::createUncertaintyBand({unfoldedFinal.get(), unfoldedFinalSysDetector1up.get(), unfoldedFinalSysDetector1down.get()}, "", false);
            auto unfoldedFinalGraphSysTheory = TN::createUncertaintyBand({unfoldedFinal.get(), unfoldedFinalSysTheory1up.get(), unfoldedFinalSysTheory1down.get(), unfoldedFinalSysDetector1up.get(), unfoldedFinalSysDetector1down.get()}, "", false);
            int16_t finalColor = TN::FillColor::UncertaintyBandUnfoldingGrayLevel2;
            if (unfoldingConfig->breakdownMode() == U::BreakdownStackTheory) {
                finalColor = TN::FillColor::UncertaintyBandUnfoldingGrayLevel1;
            } else if (unfoldingConfig->breakdownMode() == U::BreakdownStackDRDS) {
                finalColor = TN::FillColor::UncertaintyPaleRed;
            }
            unfoldedFinalGraph->SetTitle("Full uncertainty");
            unfoldedFinalGraph->SetMarkerStyle(kDot);
            unfoldedFinalGraph->SetMarkerColor(finalColor);
            unfoldedFinalGraph->SetFillStyle(TN::FillStyle::UncertaintyBandFull);
            unfoldedFinalGraph->SetFillColor(finalColor);
            unfoldedFinalGraph->SetLineWidth(0);
            unfoldedFinalGraph->SetLineColor(finalColor);
            const int16_t finalColorNoDRDS = TN::FillColor::UncertaintyPaleBlue;
            unfoldedFinalGraphSysNoDRDS->SetTitle("Full unc. w/o DR/DS");
            unfoldedFinalGraphSysNoDRDS->SetMarkerStyle(kDot);
            unfoldedFinalGraphSysNoDRDS->SetMarkerColor(finalColorNoDRDS);
            unfoldedFinalGraphSysNoDRDS->SetFillStyle(TN::FillStyle::UncertaintyBandFull);
            unfoldedFinalGraphSysNoDRDS->SetFillColor(finalColorNoDRDS);
            unfoldedFinalGraphSysNoDRDS->SetLineWidth(0);
            unfoldedFinalGraphSysNoDRDS->SetLineColor(finalColorNoDRDS);
            unfoldedFinalSysDetector1up->SetTitle("Detector uncertainties");
            unfoldedFinalSysDetector1up->SetLineColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel4);
            unfoldedFinalSysDetector1up->SetLineStyle(kDashed);
            unfoldedFinalSysDetector1down->SetTitle("Detector uncertainties");
            unfoldedFinalSysDetector1down->SetLineColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel4);
            unfoldedFinalSysDetector1down->SetLineStyle(kDashed);
            unfoldedFinalGraphSysDetector->SetTitle("Detector uncertainties");
            unfoldedFinalGraphSysDetector->SetMarkerStyle(kDot);
            unfoldedFinalGraphSysDetector->SetMarkerColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel3);
            unfoldedFinalGraphSysDetector->SetFillStyle(TN::FillStyle::UncertaintyBandFull);
            unfoldedFinalGraphSysDetector->SetFillColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel3);
            unfoldedFinalGraphSysDetector->SetLineWidth(0);
            unfoldedFinalGraphSysDetector->SetLineColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel3);
            unfoldedFinalSysTheory1up->SetTitle("Modelling uncertainties");
            unfoldedFinalSysTheory1up->SetLineColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel4);
            unfoldedFinalSysTheory1up->SetLineStyle(kDotted);
            unfoldedFinalSysTheory1down->SetTitle("Modelling uncertainties");
            unfoldedFinalSysTheory1down->SetLineColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel4);
            unfoldedFinalSysTheory1down->SetLineStyle(kDotted);
            unfoldedFinalGraphSysTheory->SetTitle("Modelling uncertainties");
            unfoldedFinalGraphSysTheory->SetMarkerStyle(kDot);
            unfoldedFinalGraphSysTheory->SetMarkerColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel2);
            unfoldedFinalGraphSysTheory->SetFillStyle(TN::FillStyle::UncertaintyBandFull);
            unfoldedFinalGraphSysTheory->SetFillColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel2);
            unfoldedFinalGraphSysTheory->SetLineWidth(0);
            unfoldedFinalGraphSysTheory->SetLineColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel2);
            unfoldedFinalStatDataGraph->SetTitle(unfoldingConfig->pseudoData() ? "Pseudo-data" : "Data");
            unfoldedFinalStatDataGraph->SetMarkerStyle(kFullCircle);
            unfoldedFinalStatDataGraph->SetMarkerColor(TN::BaseColor::Black);
            if (configMgr->unfolding()->plotMode() == U::MarkerMode) {
                unfoldedFinalStatDataGraph->SetFillStyle(TN::FillStyle::UncertaintyBandFull);
                unfoldedFinalStatDataGraph->SetFillColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel4);
                unfoldedFinalStatDataGraph->SetLineColor(TN::FillColor::UncertaintyBandUnfoldingGrayLevel4);
                unfoldedFinalStatDataGraph->SetLineWidth(4);
            } else {
                unfoldedFinalStatDataGraph->SetFillStyle(TN::FillStyle::UncertaintyBandFull);
                unfoldedFinalStatDataGraph->SetFillColor(TN::BaseColor::Black);
                unfoldedFinalStatDataGraph->SetLineColor(TN::BaseColor::Black);
            }

            if (!(std::ranges::find(observableList, TN::Quantity::name(hist.quantity)) != observableList.end())) {
                observableList.push_back(TN::Quantity::name(hist.quantity));
            }

            // Loop over prediction sets
            for (size_t i{}; i < predictionSets.size(); i++) {
                const std::string setGroupId = predictionSets.at(i).first;
                const std::vector<TN::PredictionSet> &setGroup = predictionSets.at(i).second;
                std::vector<std::unique_ptr<TH1>> predictions;
                std::vector<std::vector<std::unique_ptr<TH1>>> predictionsSys;

                std::string baseName = std::string(outputBase).append("/").append("final_").append(setGroupId).append("_").append(unfoldingTypeString);
                if (ttbarReweighting) {
                    baseName.append("_ttbarReweighting");
                }
                baseName.append("_").append(vName);

                for (const TN::PredictionSet &set : setGroup) {
                    if (ttbarReweighting && set.label.find("MiNNLO") != std::string::npos) {
                        continue;
                    }

                    std::unique_ptr<TH1> prediction;
                    for (const TN::Histograms::Source &source : set.samples) {
                        std::unique_ptr<TH1> tmp = hist.retrieveAndProcess(source, options, nominalTree);
                        if (prediction == nullptr) {
                            prediction = std::move(tmp);
                            prediction->SetTitle(set.label.c_str());
                        } else {
                            prediction->Add(tmp.get());
                        }
                    }

                    if (prediction == nullptr) {
                        return TN::returnError(TN::IOError::InputHistogramMissing, "prediction");
                    }

                    prediction->Scale(TN::LuminosityInverse);
                    if (unfoldingConfig->normalized() || configMgr->jobConfig()->normalized()) {
                        prediction->Scale(1. / prediction->Integral());
                    }

                    // Check that the unfolded distribution and the predictions have the same binning
                    if (unfoldedFinal->GetNbinsX() != prediction->GetNbinsX()) {
                        return TN::returnError(TN::ConfigError::HistogramBinningMismatch, "unfoldedFinal+prediction+" + hist.name);
                    }

                    if (useFemtoBarn) {
                        prediction->Scale(TN::Units::Femto);
                    }

                    const std::string predictionName = prediction->GetTitle();
                    auto [chi2, ndf, pValue] = U::chi2(covarianceFinal.get(), unfoldedFinal.get(), prediction.get(), unfoldingConfig->normalized());
                    const std::streamsize precision = std::cout.precision();
                    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                    std::cout << std::setprecision(5)
                              << "    " << TN::Quantity::name(hist.quantity)
                              << " | " << prediction->GetTitle()
                              << " | chi2 / NDF = " << chi2 << " / " << ndf
                              << " | p-value = " << pValue
                              << '\n'
                              << std::setprecision(static_cast<int>(precision));
                    mapChiSq[std::make_pair(predictionName, TN::Quantity::name(hist.quantity))] = chi2;
                    mapNDF[std::make_pair(predictionName, TN::Quantity::name(hist.quantity))] = ndf;
                    mapPVal[std::make_pair(predictionName, TN::Quantity::name(hist.quantity))] = pValue;

                    predictions.push_back(std::move(prediction));
                    if (!(std::ranges::find(predictionList, predictionName) != predictionList.end())) {
                        predictionList.push_back(predictionName);
                    }

                    std::vector<std::unique_ptr<TH1>> predictionsSysList;
                    for (const S::Info &sys : predictionsSystematics) {
                        std::unique_ptr<TH1> prediction;
                        for (const TN::Histograms::Source &source : set.samples) {
                            std::unique_ptr<TH1> tmp = hist.retrieveAndProcess(source, options, sys.name, "", sys.category != S::TheoryCrossSection);
                            if (tmp == nullptr) {
                                tmp = hist.retrieveAndProcess(source, options, nominalTree);
                            }
                            if (prediction == nullptr) {
                                prediction = std::move(tmp);
                                prediction->SetTitle(set.label.c_str());
                            } else {
                                prediction->Add(tmp.get());
                            }
                        }

                        if (prediction == nullptr) {
                            std::cout << "    Missing: " << sys.name << " " << set.label << '\n';
                            continue;
                        }

                        prediction->Scale(TN::LuminosityInverse);
                        if (unfoldingConfig->normalized() || configMgr->jobConfig()->normalized()) {
                            prediction->Scale(1. / prediction->Integral());
                        } else {
                            prediction->Scale(predictions.back()->Integral() / prediction->Integral());
                        }

                        if (useFemtoBarn) {
                            prediction->Scale(TN::Units::Femto);
                        }
                        predictionsSysList.push_back(std::move(prediction));
                    }
                    predictionsSys.push_back(std::move(predictionsSysList));

                    TN::Histograms::H1D::divideByBinWidth(predictions.back().get());
                    for (const std::unique_ptr<TH1> &h : predictionsSys.back()) {
                        TN::Histograms::H1D::divideByBinWidth(h.get());
                    }
                }

                // Output graphs/histograms
                std::vector<std::unique_ptr<TGraphAsymmErrors>> graphs;
                std::vector<TGraphAsymmErrors *> graphsRawPtr;
                std::vector<TGraphAsymmErrors *> graphsRawPtrLegend;
                std::vector<TH1 *> histRawPtr;
                std::vector<std::string> legendOptions;

                // Main unfolded results with systematics
                graphs.push_back(nullptr);
                graphs.push_back(nullptr);
                graphsRawPtr.push_back(unfoldedFinalGraph.get());
                graphsRawPtrLegend.push_back(unfoldedFinalStatDataGraph.get());
                graphsRawPtrLegend.push_back(unfoldedFinalGraph.get());
                if (unfoldingConfig->breakdownMode() != U::FullOnly) {
                    if (unfoldingConfig->breakdownMode() == U::BreakdownStackTheory) {
                        graphs.push_back(nullptr);
                        graphs.push_back(nullptr);
                        graphsRawPtr.push_back(unfoldedFinalGraphSysTheory.get());
                        graphsRawPtr.push_back(unfoldedFinalGraphSysDetector.get());
                        graphsRawPtrLegend.push_back(unfoldedFinalGraphSysTheory.get());
                        graphsRawPtrLegend.push_back(unfoldedFinalGraphSysDetector.get());
                    } else if (unfoldingConfig->breakdownMode() == U::BreakdownStackDRDS) {
                        graphs.push_back(nullptr);
                        graphsRawPtr.push_back(unfoldedFinalGraphSysNoDRDS.get());
                        graphsRawPtrLegend.push_back(unfoldedFinalGraphSysNoDRDS.get());
                    }
                }

                if (configMgr->unfolding()->plotMode() == U::LineMode
                    || configMgr->unfolding()->plotMode() == U::LineWithMarkerMode) {
                    for (size_t i{}; i < predictions.size(); i++) {
                        histRawPtr.push_back(predictions[i].get());
                    }
                    if (configMgr->unfolding()->plotMode() == U::LineMode) {
                        graphsRawPtrLegend.push_back(nullptr);
                    }
                    for (size_t i{}; i < histRawPtr.size(); i++) {
                        TH1 *h = histRawPtr[i];
                        if (configMgr->unfolding()->plotMode() == U::LineMode) {
                            h->SetLineStyle(lineStyles.at(i));
                            if (setGroup.at(i).colorLine != TN::BaseColor::White) {
                                h->SetLineColor(setGroup.at(i).colorLine);
                            } else {
                                h->SetLineColor(setGroup.at(i).samples.front().sample->colorLine);
                            }
                        } else {
                            if (setGroup.at(i).colorFill != TN::BaseColor::White) {
                                h->SetLineColor(setGroup.at(i).colorFill);
                            } else {
                                h->SetLineColor(setGroup.at(i).samples.front().sample->colorFill);
                            }
                        }
                        if (setGroup.at(i).widthLine > 0) {
                            h->SetLineWidth(setGroup.at(i).widthLine);
                        } else {
                            h->SetLineWidth(2);
                        }
                    }
                }
                if (configMgr->unfolding()->plotMode() == U::MarkerMode
                    || configMgr->unfolding()->plotMode() == U::LineWithMarkerMode) {
                    // Graphs
                    const size_t graphOffset = graphs.size();
                    for (size_t i{}; i < predictions.size(); i++) {
                        graphs.push_back(TN::createUncertaintyBand(predictions[i].get(), predictions[i]->GetTitle(), predictionsSys[i], true));
                        graphsRawPtr.push_back(graphs.back().get());
                        graphsRawPtrLegend.push_back(graphs.back().get());
                    }
                    // style and arrange
                    const double delta = binWidth / static_cast<double>(graphs.size()) / 2;
                    const auto EXhigh = gsl::span<double>(unfoldedFinalStatDataGraph->GetEXhigh(), unfoldedFinalStatDataGraph->GetN());
                    const auto EXlow = gsl::span<double>(unfoldedFinalStatDataGraph->GetEXlow(), unfoldedFinalStatDataGraph->GetN());
                    for (int i{}; i < unfoldedFinalStatDataGraph->GetN(); i++) {
                        if (configMgr->unfolding()->plotMode() == U::LineWithMarkerMode) {
                            EXhigh[i] = 0;
                            EXlow[i] = 0;
                        } else {
                            EXhigh[i] = delta;
                            EXlow[i] = delta;
                        }
                    }
                    for (size_t i{graphOffset}; i < graphs.size(); i++) {
                        const size_t k = i - graphOffset;
                        TGraphAsymmErrors *g = graphs[i].get();
                        g->SetMarkerStyle(markerStyles.at(k));
                        if (setGroup.at(k).colorLine != TN::BaseColor::White) {
                            g->SetMarkerColor(setGroup.at(k).colorLine);
                        } else {
                            g->SetMarkerColor(setGroup.at(k).samples.front().sample->colorLine);
                        }
                        g->SetFillStyle(TN::FillStyle::UncertaintyBandFull);
                        if (setGroup.at(k).colorFill != TN::BaseColor::White) {
                            g->SetFillColor(setGroup.at(k).colorFill);
                            g->SetLineColor(setGroup.at(k).colorFill);
                        } else {
                            g->SetFillColor(setGroup.at(k).samples.front().sample->colorFill);
                            g->SetLineColor(setGroup.at(k).samples.front().sample->colorFill);
                        }
                        g->SetLineWidth(4);

                        const auto X = gsl::span<double>(g->GetX(), g->GetN());
                        const auto EXhigh = gsl::span<double>(g->GetEXhigh(), g->GetN());
                        const auto EXlow = gsl::span<double>(g->GetEXlow(), g->GetN());
                        const auto EYhigh = gsl::span<double>(g->GetEYhigh(), g->GetN());
                        const auto EYlow = gsl::span<double>(g->GetEYlow(), g->GetN());
                        for (int j{}; j < graphs[i]->GetN(); j++) {
                            if (configMgr->unfolding()->plotMode() == U::LineWithMarkerMode) {
                                EXhigh[j] = 0;
                                EXlow[j] = 0;
                                EYhigh[j] = 0;
                                EYlow[j] = 0;
                            } else {
                                EXhigh[j] = delta;
                                EXlow[j] = delta;
                            }

                            if (i % 2 == 0) {
                                X[j] += delta * static_cast<double>(i);
                            } else {
                                X[j] -= delta * static_cast<double>(i);
                            }
                        }
                    }
                }

                graphsRawPtr.push_back(unfoldedFinalStatDataGraph.get());

                // legend
                legendOptions.resize(graphsRawPtrLegend.size(), "PE");
                const size_t graphLegendOffset = graphsRawPtrLegend.size();
                for (size_t i{1}; i < graphLegendOffset; i++) {
                    const std::string title = graphsRawPtrLegend[i]->GetTitle();
                    if (graphsRawPtrLegend[i] == nullptr) {
                        legendOptions[i] = "hist";
                    } else if (title.find("unc") != std::string::npos) {
                        legendOptions[i] = "F";
                    } else {
                        legendOptions[i] = "Pl";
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
                if (ttbarReweighting) {
                    label3 << "Reweighted t#bar{t}";
                }

                float ratioMin = configMgr->jobConfig()->ratioMin();
                float ratioMax = configMgr->jobConfig()->ratioMax();
                if (hist.ratioMin != hist.ratioMax) {
                    ratioMin = hist.ratioMin;
                    ratioMax = hist.ratioMax;
                }

                bool autoAxis = true;
                if (hist.yminUnfolded != hist.ymaxUnfolded && (!hist.logy || hist.yminUnfolded != 0)) {
                    unfoldedFinal->SetMinimum(hist.yminUnfolded);
                    unfoldedFinal->SetMaximum(hist.ymaxUnfolded);
                    autoAxis = false;
                }

                // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
                const std::string crossSectionLabel = unfoldingConfig->normalized() ? "1/#sigma d#sigma / dx [GeV^{-1}]" : (useFemtoBarn ? "d#sigma / dx [fb/GeV]" : "d#sigma / dx [pb/GeV]");
                std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
                TN::draw1D(canvas.get(),
                           unfoldedFinal.get(),
                           graphsRawPtr,
                           histRawPtr,
                           TN::Ratio::Large,
                           TN::Quantity::title(hist.quantity, v.channel),
                           crossSectionLabel,
                           "Pred. / Data",
                           ratioMin,
                           ratioMax,
                           hist.logx,
                           hist.logy,
                           autoAxis);
                TN::drawLegend(canvas.get(),
                               graphsRawPtrLegend,
                               configMgr->unfolding()->plotMode() != U::LineWithMarkerMode ? histRawPtr : std::vector<TH1 *>(),
                               legendOptions,
                               LEGEND_X,
                               LEGEND_Y,
                               1,
                               TN::Ratio::Large);
                TN::drawLabels(TN::Ratio::Large,
                               canvas.get(),
                               configMgr->globalConfig()->publication(),
                               label1.str(),
                               label2.str(),
                               label3.str(),
                               configMgr->globalConfig()->sqrtS());

                if (archive) {
                    const std::string plotPath = std::string(outputPlots).append("/").append("final_").append(setGroupId).append("_").append(unfoldingTypeString);
                    const std::string plotName = std::string(plotPath).append("/").append(hist.name);
                    std::filesystem::create_directories(plotPath);
                    canvas->SaveAs((plotName + ".eps").c_str());
                    canvas->SaveAs((plotName + ".pdf").c_str());
                    // canvas->SaveAs((plotName + ".png").c_str());
                }

                if (!openFiles.contains(baseName)) {
                    canvas->SaveAs((baseName + ".pdf[").c_str());
                    openFiles.insert(baseName);
                }

                canvas->SaveAs((baseName + ".pdf").c_str());
                canvas.reset();
            }
        }

        std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
        for (const std::string &fileName : openFiles) {
            canvas->SaveAs((fileName + ".pdf]").c_str());
        }

        std::string latexBase = std::string(outputLatex).append("/").append(vPrefix).append("chisq_").append(unfoldingTypeString);
        if (ttbarReweighting) {
            latexBase.append("_ttbarReweighting");
        }
        TN::tableChiSq(latexBase, observableList, predictionList, mapChiSq, mapNDF, mapPVal);
    }

    return 0;
}
