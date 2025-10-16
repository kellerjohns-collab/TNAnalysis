#include "tools/Unfolding.h"
#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/SystematicsHelpers.h"
#include "common/ToolHelpers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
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
#include "config/JobConfig.h"
#include "config/UnfoldingConfig.h"
#include "fill/SystematicsManager.h"
#include "plot/Errors.h"
#include "tools/RandomGenerator.h"

#include <TF1.h>
#include <TFitResult.h>
#include <TFitResultPtr.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <TH2.h>

#include <docopt/docopt_value.h>

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis plot systematics

Usage:
  tn_unfolding <config> <metadata> <inputFolder> <outputBase> [--systematics <sys>] [-m=<mode> | --mode=<mode>] [--test]
  tn_unfolding (-h | --help)
  tn_unfolding --version

Options:
  -h --help                Show help screen.
     --version             Show version.
     --systematics <sys>   Systematics variation [default: all].
  -m --mode MODE           Unfolding mode [default: ].
     --test                Run a test (1k toys).
)";

} // namespace

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define LOAD_HISTOGRAM_1D(hist, name)                                \
    (hist) = std::unique_ptr<TH1>(inFile->Get<TH1>((name).c_str())); \
    if ((hist) == nullptr) {                                         \
        std::cerr << "Missing histogram " << (name) << '\n';         \
        return TN::returnError(TN::IOError::InputHistogramMissing);  \
    }

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define LOAD_HISTOGRAM_2D(hist, name)                                \
    (hist) = std::unique_ptr<TH2>(inFile->Get<TH2>((name).c_str())); \
    if ((hist) == nullptr) {                                         \
        std::cerr << "Missing histogram " << (name) << '\n';         \
        return TN::returnError(TN::IOError::InputHistogramMissing);  \
    }

namespace TNAnalysis::Unfolding
{

void writeCopy(const TH1 *hist,
               const std::string &label)
{
    auto out = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(hist->Clone(label.c_str())));
    out->Write();
}

void writeRelativeUncertainty(const TH1 *nominal,
                              const TH1 *delta,
                              const std::string &label)
{
    auto relative = nominal != nullptr ? relativeDelta(nominal, delta, false) : std::unique_ptr<TH1>(dynamic_cast<TH1 *>(delta->Clone(label.c_str())));
    relative->SetName(label.c_str());
    relative->SetTitle(relative->GetName());
    for (int i = 1; i <= relative->GetNbinsX(); i++) {
        relative->SetBinContent(i, std::abs(relative->GetBinContent(i)));
        relative->SetBinError(i, 0);
    }
    relative->Write();
}

void writeCovarianceCorrelationMatrix(Quantity::Type quantity,
                                      const Systematics::Info &sys,
                                      ErrorType errorType,
                                      TH2 *covarianceMatrix)
{
    covarianceMatrix->SetName(unfoldedName(quantity, errorType, CovarianceMatrix, sys.name).c_str());
    covarianceMatrix->SetTitle(covarianceMatrix->GetName());
    covarianceMatrix->Write();

    auto correlationMatrix = Unfolding::correlationMatrix(covarianceMatrix);
    correlationMatrix->SetName(unfoldedName(quantity, errorType, CorrelationMatrix, sys.name).c_str());
    correlationMatrix->SetTitle(correlationMatrix->GetName());
    correlationMatrix->Write();
}

void postprocessQuantiles(Quantity::Type quantity,
                          const Systematics::Info &sys,
                          ErrorType errorType,
                          const TH1 *unfoldedNominal,
                          const TH2 *unfoldedToyMatrix,
                          std::vector<std::unique_ptr<TH1>> &resultList,
                          bool makeCopiesForDirect = false)
{
    const std::string tree1up = sys.name + "__1up";
    const std::string tree1down = sys.name + "__1down";
    const std::string treeCenter = sys.name + "__center";

    // Get quantiles
    std::unique_ptr<TH1> unfoldedRelQuantile1up = quantile(unfoldedToyMatrix, 0.8413);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    std::unique_ptr<TH1> unfoldedRelQuantile1down = quantile(unfoldedToyMatrix, 0.1587); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    std::unique_ptr<TH1> unfoldedRelQuantileCenter = quantile(unfoldedToyMatrix, 0.5);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // Build histograms with quantiles as uncertaintes relative to nominal
    auto unfoldedToys1up = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, errorType, Distribution, tree1up).c_str())));
    unfoldedToys1up->SetTitle(unfoldedToys1up->GetName());
    auto unfoldedToys1down = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, errorType, Distribution, tree1down).c_str())));
    unfoldedToys1down->SetTitle(unfoldedToys1down->GetName());
    auto unfoldedToysCenter = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, errorType, Distribution, treeCenter).c_str())));
    unfoldedToysCenter->SetTitle(unfoldedToysCenter->GetName());
    for (int i = 1; i <= unfoldedNominal->GetNbinsX(); i++) {
        unfoldedToys1up->SetBinContent(i, unfoldedNominal->GetBinContent(i) * (1 + unfoldedRelQuantile1up->GetBinContent(i)));
        unfoldedToys1up->SetBinError(i, 0);
        unfoldedToys1down->SetBinContent(i, unfoldedNominal->GetBinContent(i) * (1 + unfoldedRelQuantile1down->GetBinContent(i)));
        unfoldedToys1down->SetBinError(i, 0);
        unfoldedToysCenter->SetBinContent(i, unfoldedNominal->GetBinContent(i) * (1 + unfoldedRelQuantileCenter->GetBinContent(i)));
        unfoldedToysCenter->SetBinError(i, 0);
    }
    unfoldedToys1up->Write();
    unfoldedToys1down->Write();
    if (errorType == QuantileNominal) {
        unfoldedToysCenter->Write();
    }

    if (makeCopiesForDirect) {
        writeCopy(unfoldedToys1up.get(), unfoldedName(quantity, Direct, Distribution, tree1up));
        writeRelativeUncertainty(nullptr, unfoldedRelQuantile1up.get(), unfoldedName(quantity, Direct, Uncertainty, tree1up));
        writeCopy(unfoldedToys1up.get(), unfoldedName(quantity, DirectEnvelope, Distribution, tree1up));
        writeRelativeUncertainty(nullptr, unfoldedRelQuantile1up.get(), unfoldedName(quantity, DirectEnvelope, Uncertainty, tree1up));
        writeCopy(unfoldedToys1down.get(), unfoldedName(quantity, Direct, Distribution, tree1down));
        writeRelativeUncertainty(nullptr, unfoldedRelQuantile1down.get(), unfoldedName(quantity, Direct, Uncertainty, tree1down));
        writeCopy(unfoldedToys1down.get(), unfoldedName(quantity, DirectEnvelope, Distribution, tree1down));
        writeRelativeUncertainty(nullptr, unfoldedRelQuantile1down.get(), unfoldedName(quantity, DirectEnvelope, Uncertainty, tree1down));
    }

    resultList.emplace_back(std::move(unfoldedToys1up));
    resultList.emplace_back(std::move(unfoldedToys1down));

    // Store absolute values
    writeRelativeUncertainty(nullptr, unfoldedRelQuantile1up.get(), unfoldedName(quantity, errorType, Uncertainty, tree1up));
    writeRelativeUncertainty(nullptr, unfoldedRelQuantile1down.get(), unfoldedName(quantity, errorType, Uncertainty, tree1down));
    if (errorType == QuantileNominal) {
        writeRelativeUncertainty(nullptr, unfoldedRelQuantileCenter.get(), unfoldedName(quantity, errorType, Uncertainty, treeCenter));
    }
}

void postprocessCovarianceMatrix(Quantity::Type quantity,
                                 const Systematics::Info &sys,
                                 const TH1 *unfoldedNominal,
                                 const TH2 *unfoldedCovarianceMatrix,
                                 std::vector<std::unique_ptr<TH1>> &resultList)
{
    const std::string tree1up = sys.name + "__1up";
    const std::string tree1down = sys.name + "__1down";

    auto unfoldedRelToys1up = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, Covariance, Uncertainty, tree1up).c_str())));
    unfoldedRelToys1up->SetTitle(unfoldedRelToys1up->GetName());
    auto unfoldedRelToys1down = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, Covariance, Uncertainty, tree1down).c_str())));
    unfoldedRelToys1down->SetTitle(unfoldedRelToys1down->GetName());
    auto unfoldedToys1up = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, Covariance, Distribution, tree1up).c_str())));
    unfoldedToys1up->SetTitle(unfoldedToys1up->GetName());
    auto unfoldedToys1down = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, Covariance, Distribution, tree1down).c_str())));
    unfoldedToys1down->SetTitle(unfoldedToys1down->GetName());
    for (int i = 1; i <= unfoldedNominal->GetNbinsX(); i++) {
        const double sigma = std::sqrt(unfoldedCovarianceMatrix->GetBinContent(i, i));
        unfoldedRelToys1up->SetBinContent(i, sigma / unfoldedNominal->GetBinContent(i));
        unfoldedRelToys1up->SetBinError(i, 0);
        unfoldedRelToys1down->SetBinContent(i, sigma / unfoldedNominal->GetBinContent(i));
        unfoldedRelToys1down->SetBinError(i, 0);
        unfoldedToys1up->SetBinContent(i, unfoldedNominal->GetBinContent(i) + sigma);
        unfoldedToys1up->SetBinError(i, 0);
        unfoldedToys1down->SetBinContent(i, unfoldedNominal->GetBinContent(i) - sigma);
        unfoldedToys1down->SetBinError(i, 0);
    }
    unfoldedRelToys1up->Write();
    unfoldedRelToys1down->Write();
    unfoldedToys1up->Write();
    unfoldedToys1down->Write();
    resultList.emplace_back(std::move(unfoldedToys1up));
    resultList.emplace_back(std::move(unfoldedToys1down));
}

void postprocessUncertaintiesSum(Quantity::Type quantity,
                                 ErrorType errorType,
                                 const TH1 *unfoldedNominal,
                                 const std::vector<std::unique_ptr<TH1>> &resultList,
                                 Systematics::Type sysType = Systematics::Unknown)
{
    std::string treeBase(Systematics::OutFullSysSum);
    if (sysType != Systematics::Unknown) {
        if (sysType == Systematics::Theory) {
            treeBase = Systematics::OutFullSysSumTheory;
        } else if (sysType == Systematics::Detector) {
            treeBase = Systematics::OutFullSysSumDetector;
        }
    }

    const std::string tree1up = treeBase + "__1up";
    const std::string tree1down = treeBase + "__1down";

    std::unique_ptr<TGraphAsymmErrors> graph = createUncertaintyBand(unfoldedNominal, "", resultList, false);
    auto unfolded1up = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, errorType, Distribution, tree1up).c_str())));
    unfolded1up->SetTitle(unfolded1up->GetName());
    auto unfolded1down = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, errorType, Distribution, tree1down).c_str())));
    unfolded1down->SetTitle(unfolded1down->GetName());
    for (int i = 1; i <= unfoldedNominal->GetNbinsX(); i++) {
        unfolded1up->SetBinContent(i, unfolded1up->GetBinContent(i) + graph->GetErrorYhigh(i - 1));
        unfolded1up->SetBinError(i, 0);
        unfolded1down->SetBinContent(i, unfolded1down->GetBinContent(i) - graph->GetErrorYlow(i - 1));
        unfolded1down->SetBinError(i, 0);
    }
    unfolded1up->Write();
    unfolded1down->Write();
    writeRelativeUncertainty(unfoldedNominal, unfolded1up.get(), unfoldedName(quantity, errorType, Uncertainty, tree1up));
    writeRelativeUncertainty(unfoldedNominal, unfolded1down.get(), unfoldedName(quantity, errorType, Uncertainty, tree1down));

    if (sysType == Systematics::Unknown && (errorType == Direct || errorType == DirectEnvelope)) {
        const Systematics::Info sysFullToys(Systematics::Nominal, std::string(Systematics::OutFullSysToys));
        const std::string tree1up = std::string(Systematics::OutFullSysToys) + "__1up";
        const std::string tree1down = std::string(Systematics::OutFullSysToys) + "__1down";

        unfolded1up->SetName(unfoldedName(quantity, errorType, Distribution, tree1up).c_str());
        unfolded1up->SetTitle(unfolded1up->GetName());
        unfolded1up->Write();
        unfolded1down->SetName(unfoldedName(quantity, errorType, Distribution, tree1down).c_str());
        unfolded1down->SetTitle(unfolded1down->GetName());
        unfolded1down->Write();
        writeRelativeUncertainty(unfoldedNominal, unfolded1up.get(), unfoldedName(quantity, errorType, Uncertainty, tree1up));
        writeRelativeUncertainty(unfoldedNominal, unfolded1down.get(), unfoldedName(quantity, errorType, Uncertainty, tree1down));
    }
}

void postprocessCovarianceSum(Quantity::Type quantity,
                              ErrorType errorType,
                              const TH1 *unfoldedNominal,
                              const std::vector<std::unique_ptr<TH2>> &resultList)
{
    const Systematics::Info sysFullSum(Systematics::Nominal, std::string(Systematics::OutFullSysSum));

    const std::unique_ptr<TH2> covarianceMatrix = Unfolding::covarianceMatrix(unfoldedNominal, nullptr);
    for (const std::unique_ptr<TH2> &covariance : resultList) {
        covarianceMatrix->Add(covariance.get());
    }

    writeCovarianceCorrelationMatrix(quantity, sysFullSum, errorType, covarianceMatrix.get());

    if (errorType == Direct) {
        const Systematics::Info sysFullToys(Systematics::Nominal, std::string(Systematics::OutFullSysToys));
        writeCovarianceCorrelationMatrix(quantity, sysFullToys, errorType, covarianceMatrix.get());
    }
}

void postprocessUncertaintiesFinal(Quantity::Type quantity,
                                   ErrorType errorType,
                                   const TH1 *unfoldedNominal,
                                   const std::vector<std::unique_ptr<TH1>> &resultListSys,
                                   const std::vector<std::unique_ptr<TH1>> &resultListStatData,
                                   const std::vector<std::unique_ptr<TH1>> &resultListStatMC)
{
    const std::string tree1up = std::string(Systematics::OutTotal) + "__1up";
    const std::string tree1down = std::string(Systematics::OutTotal) + "__1down";
    const std::string tree1upSys = std::string(Systematics::OutTotalSys) + "__1up";
    const std::string tree1downSys = std::string(Systematics::OutTotalSys) + "__1down";
    const std::string tree1upNoDRDS = std::string(Systematics::OutTotalNoDRDS) + "__1up";
    const std::string tree1downNoDRDS = std::string(Systematics::OutTotalNoDRDS) + "__1down";

    std::vector<TH1 *> resultListTotal;
    std::vector<TH1 *> resultListTotalSys;
    std::vector<TH1 *> resultListTotalNoDRDS;
    for (const std::unique_ptr<TH1> &h : resultListSys) {
        resultListTotal.emplace_back(h.get());
        resultListTotalSys.emplace_back(h.get());
        if (std::string(h->GetName()).find(Systematics::OutTheoryDRDS) == std::string::npos) {
            resultListTotalNoDRDS.emplace_back(h.get());
        }
    }
    for (const std::unique_ptr<TH1> &h : resultListStatMC) {
        resultListTotal.emplace_back(h.get());
        resultListTotalSys.emplace_back(h.get());
        resultListTotalNoDRDS.emplace_back(h.get());
    }
    for (const std::unique_ptr<TH1> &h : resultListStatData) {
        resultListTotal.emplace_back(h.get());
        resultListTotalNoDRDS.emplace_back(h.get());
    }

    std::unique_ptr<TGraphAsymmErrors> graph = createUncertaintyBand(unfoldedNominal, "", resultListTotal, false);
    std::unique_ptr<TGraphAsymmErrors> graphSys = createUncertaintyBand(unfoldedNominal, "", resultListTotalSys, false);
    std::unique_ptr<TGraphAsymmErrors> graphNoDRDS = createUncertaintyBand(unfoldedNominal, "", resultListTotalNoDRDS, false);
    auto unfolded1up = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, errorType, Distribution, tree1up).c_str())));
    unfolded1up->SetTitle(unfolded1up->GetName());
    auto unfolded1down = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, errorType, Distribution, tree1down).c_str())));
    unfolded1down->SetTitle(unfolded1down->GetName());
    auto unfolded1upSys = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, errorType, Distribution, tree1upSys).c_str())));
    unfolded1upSys->SetTitle(unfolded1upSys->GetName());
    auto unfolded1downSys = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, errorType, Distribution, tree1downSys).c_str())));
    unfolded1downSys->SetTitle(unfolded1downSys->GetName());
    auto unfolded1upNoDRDS = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, errorType, Distribution, tree1upNoDRDS).c_str())));
    unfolded1upNoDRDS->SetTitle(unfolded1upNoDRDS->GetName());
    auto unfolded1downNoDRDS = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(unfoldedName(quantity, errorType, Distribution, tree1downNoDRDS).c_str())));
    unfolded1downNoDRDS->SetTitle(unfolded1downNoDRDS->GetName());
    for (int i = 1; i <= unfoldedNominal->GetNbinsX(); i++) {
        unfolded1up->SetBinContent(i, unfolded1up->GetBinContent(i) + graph->GetErrorYhigh(i - 1));
        unfolded1up->SetBinError(i, 0);
        unfolded1down->SetBinContent(i, unfolded1down->GetBinContent(i) - graph->GetErrorYlow(i - 1));
        unfolded1down->SetBinError(i, 0);
        unfolded1upSys->SetBinContent(i, unfolded1upSys->GetBinContent(i) + graphSys->GetErrorYhigh(i - 1));
        unfolded1upSys->SetBinError(i, 0);
        unfolded1downSys->SetBinContent(i, unfolded1downSys->GetBinContent(i) - graphSys->GetErrorYlow(i - 1));
        unfolded1downSys->SetBinError(i, 0);
        unfolded1upNoDRDS->SetBinContent(i, unfolded1upNoDRDS->GetBinContent(i) + graphNoDRDS->GetErrorYhigh(i - 1));
        unfolded1upNoDRDS->SetBinError(i, 0);
        unfolded1downNoDRDS->SetBinContent(i, unfolded1downNoDRDS->GetBinContent(i) - graphNoDRDS->GetErrorYlow(i - 1));
        unfolded1downNoDRDS->SetBinError(i, 0);
    }
    unfolded1up->Write();
    unfolded1down->Write();
    unfolded1upSys->Write();
    unfolded1downSys->Write();
    unfolded1upNoDRDS->Write();
    unfolded1downNoDRDS->Write();
    writeRelativeUncertainty(unfoldedNominal, unfolded1up.get(), unfoldedName(quantity, errorType, Uncertainty, tree1up));
    writeRelativeUncertainty(unfoldedNominal, unfolded1down.get(), unfoldedName(quantity, errorType, Uncertainty, tree1down));
    writeRelativeUncertainty(unfoldedNominal, unfolded1upSys.get(), unfoldedName(quantity, errorType, Uncertainty, tree1upSys));
    writeRelativeUncertainty(unfoldedNominal, unfolded1downSys.get(), unfoldedName(quantity, errorType, Uncertainty, tree1downSys));
    writeRelativeUncertainty(unfoldedNominal, unfolded1upNoDRDS.get(), unfoldedName(quantity, errorType, Uncertainty, tree1upNoDRDS));
    writeRelativeUncertainty(unfoldedNominal, unfolded1downNoDRDS.get(), unfoldedName(quantity, errorType, Uncertainty, tree1downNoDRDS));
}

void postprocessCovarianceFinal(Quantity::Type quantity,
                                ErrorType errorType,
                                const TH1 *unfoldedNominal,
                                const std::vector<std::unique_ptr<TH2>> &resultList,
                                const std::vector<std::unique_ptr<TH2>> &resultListStatData,
                                const std::vector<std::unique_ptr<TH2>> &resultListStatMC)
{
    const Systematics::Info sysTotalSum(Systematics::Nominal, std::string(Systematics::OutTotal));
    const Systematics::Info sysTotalSumSys(Systematics::Nominal, std::string(Systematics::OutTotalSys));
    const Systematics::Info sysTotalSumNoDRDS(Systematics::Nominal, std::string(Systematics::OutTotalNoDRDS));

    const std::unique_ptr<TH2> covarianceMatrix = Unfolding::covarianceMatrix(unfoldedNominal, nullptr);
    const std::unique_ptr<TH2> covarianceMatrixSys = Unfolding::covarianceMatrix(unfoldedNominal, nullptr);
    const std::unique_ptr<TH2> covarianceMatrixNoDRDS = Unfolding::covarianceMatrix(unfoldedNominal, nullptr);
    for (const std::unique_ptr<TH2> &covariance : resultList) {
        covarianceMatrix->Add(covariance.get());
        covarianceMatrixSys->Add(covariance.get());
        if (std::string(covariance->GetName()).find(Systematics::OutTheoryDRDS) == std::string::npos) {
            covarianceMatrixNoDRDS->Add(covariance.get());
        }
    }
    for (const std::unique_ptr<TH2> &covariance : resultListStatMC) {
        covarianceMatrix->Add(covariance.get());
        covarianceMatrixSys->Add(covariance.get());
        covarianceMatrixNoDRDS->Add(covariance.get());
    }
    for (const std::unique_ptr<TH2> &covariance : resultListStatData) {
        covarianceMatrix->Add(covariance.get());
        covarianceMatrixNoDRDS->Add(covariance.get());
    }

    writeCovarianceCorrelationMatrix(quantity, sysTotalSum, errorType, covarianceMatrix.get());
    writeCovarianceCorrelationMatrix(quantity, sysTotalSumSys, errorType, covarianceMatrixSys.get());
    writeCovarianceCorrelationMatrix(quantity, sysTotalSumNoDRDS, errorType, covarianceMatrixNoDRDS.get());
}

} // namespace TNAnalysis::Unfolding

int main(int argc, char **argv) // NOLINT(bugprone-exception-escape, google-readability-function-size, readability-function-size)
{
    namespace TN = TNAnalysis;
    namespace S = TNAnalysis::Systematics;
    namespace U = TNAnalysis::Unfolding;

    std::string configFile;
    std::string metadata;
    std::string inputFolder;
    std::string outputBase;
    std::string mode;
    S::Type systematics = S::Unknown;
    bool test{};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        configFile = args["<config>"].asString();
        metadata = args["<metadata>"].asString();
        inputFolder = args["<inputFolder>"].asString();
        outputBase = args["<outputBase>"].asString();
        mode = args["--mode"].asString();
        std::vector<std::string> systematicsArgument = TN::stringSplit(args["--systematics"].asString(), '.');
        systematics = S::typeToEnum(systematicsArgument.front());
        test = args["--test"].asBool();
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    // Systematics
    if (systematics == S::Unknown) {
        return TN::returnError(TN::ConfigError::UnknownSystematics);
    }

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(configFile, "", TN::Config::Plot);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

    // Silence TUnfold for now
    U::setupLogging();

    // Unfolding config
    if (test) {
        configMgr->unfolding()->setTestMode();
    }
    const TN::UnfoldingConfig *config = configMgr->unfolding();
    TN::UnfoldingConfig configStress = *config;
    configStress.setStressTestMode();

    const std::string unfoldingTypeString = config->typeString();
    const uint32_t nToysSys = config->NToysSys();
    const uint32_t nToysStat = config->NToysStat();
    const uint32_t nToysTotal = config->NToysTotal();

    config->print(true);

    // Open input metadata
    int status{};
    std::unique_ptr<TFile> inMetadata = TN::FS::openFile(metadata, &status);
    if (status != 0) {
        return status;
    }

    // Needed for systematics resolving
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

    // Initialize systematics
    auto sysMgr = std::make_unique<TN::SystematicsManager>(configMgr.get(), systematics, inMetadata.get());
    if (systematics == S::Total || systematics == S::Theory) {
        sysMgr->loadFinalTheorySet(predictions);
    }
    if (systematics == S::Total) {
        sysMgr->loadAdditionalSystematicsSet(predictions);
    }
    const std::set<S::Info> systematicsSetAll = sysMgr->getSet(systematics);
    std::set<S::Info> systematicsSet = S::completeSet(systematicsSetAll, systematics);
    if (systematics != S::StressTest) {
        const S::Info sysLuminosity(S::Nominal, std::string(S::OutLuminosity));
        systematicsSet.insert(sysLuminosity);
    }

    // Now close the metadata file
    inMetadata->Close();
    inMetadata.reset();

    // Load and plot histograms
    const TN::Histograms::Options options;
    TN::Histograms::Options optionsNoLast;
    optionsNoLast.removeLastBin = true;
    const std::vector<TN::Histograms::H2D> &histograms = configMgr->jobConfig()->histograms2D({}, false, true);
    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        if (!v.truthMatch || v.disableUnfolding) {
            continue;
        }

        const TN::Variation unmatchedVariation = v.unmatchedVariation();

        std::string vName = configMgr->id();
        if (!unmatchedVariation.name.empty()) {
            vName += "_" + unmatchedVariation.name;
        }

        std::cout << vName << '\n';

        // Input file
        const std::string inFileName = std::string(outputBase).append("/").append("migration_matrix_").append(vName).append(systematics == S::StressTest ? "_stress" : "").append(".root");
        std::unique_ptr<TFile> inFile = TN::FS::openFile(inFileName, &status);
        if (status != 0) {
            return status;
        }

        // Output file for stress tests
        const std::string fileNameStress = std::string(outputBase).append("/").append("stress_").append(vName).append("_").append(unfoldingTypeString).append(".root");
        std::unique_ptr<TFile> outStress = TN::FS::createFile(fileNameStress, false, &status);
        if (status != 0) {
            return status;
        }

        // Output file
        const std::string fileName = std::string(outputBase).append("/").append("unfolding_").append(vName).append("_").append(unfoldingTypeString).append(systematics == S::StressTest ? "_stress" : "").append(".root");
        std::unique_ptr<TFile> out = TN::FS::createFile(fileName, false, &status);
        if (status != 0) {
            return status;
        }

        // Random generator
        TN::RandomGenerator randomGenerator(configMgr->unfolding()->seed());

        // Loop over histograms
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

            std::cout << " " << TN::Quantity::name(hist.quantityX) << '\n';

            // Unfold nominal
            const std::string nominalTree = std::string(S::TreeNominal);
            U::NominalData nominal;
            LOAD_HISTOGRAM_1D(nominal.data, U::histogramName(nominalTree, config->pseudoData() ? U::PseudoData : U::Data, hist.quantityX));
            LOAD_HISTOGRAM_1D(nominal.pseudoData, U::histogramName(nominalTree, U::PseudoData, hist.quantityX));
            LOAD_HISTOGRAM_1D(nominal.background, U::histogramName(nominalTree, U::Background, hist.quantityX));
            LOAD_HISTOGRAM_1D(nominal.truth, U::histogramName(nominalTree, U::Signal, hist.quantityY));
            nominal.truth->Scale(TN::LuminosityInverse);
            LOAD_HISTOGRAM_1D(nominal.reco, U::histogramName(nominalTree, U::Signal, hist.quantityX));
            LOAD_HISTOGRAM_1D(nominal.recoMatched, U::histogramName(nominalTree, U::Signal, hist.quantityX, "matched"));
            LOAD_HISTOGRAM_2D(nominal.migrationMatrix, U::histogramName(nominalTree, U::MigrationMatrix, hist.quantityX));

            std::unique_ptr<TH1> unfoldedNominal = U::unfold(config, nominal.data.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData(), true);
            const auto unfoldedNominalFull = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone("unfoldedNominalFull")));
            if (config->normalized()) {
                U::normalizeResult(unfoldedNominal.get());
            }
            unfoldedNominal->SetName(U::unfoldedName(hist.quantityX, U::Direct, U::Distribution, nominalTree).c_str());
            unfoldedNominal->SetTitle(unfoldedNominal->GetName());
            for (int i = 1; i <= unfoldedNominal->GetNbinsX(); i++) {
                unfoldedNominal->SetBinError(i, 0);
            }
            unfoldedNominal->Write();

            const std::unique_ptr<TH1> unfoldedPseudoData = U::unfold(config, nominal.pseudoData.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, true);
            if (config->normalized()) {
                U::normalizeResult(unfoldedPseudoData.get());
            }
            unfoldedPseudoData->SetName(U::unfoldedName(hist.quantityX, U::Direct, U::DistributionPseudoData, nominalTree).c_str());
            unfoldedPseudoData->SetTitle(unfoldedPseudoData->GetName());
            for (int i = 1; i <= unfoldedPseudoData->GetNbinsX(); i++) {
                unfoldedPseudoData->SetBinError(i, 0);
            }
            unfoldedPseudoData->Write();

            // Prepare for stress tests
            outStress->cd();
            nominal.truth->Write();
            unfoldedNominal->Write();
            unfoldedPseudoData->Write();

            const std::unique_ptr<TH1> squaredData = TN::Histograms::H1D::rebin(nominal.data.get(), hist.binEdgesY(options));
            const std::unique_ptr<TH1> squaredBackground = TN::Histograms::H1D::rebin(nominal.background.get(), hist.binEdgesY(options));
            const std::unique_ptr<TH2> squaredMatrix = TN::Histograms::H2D::rebin(nominal.migrationMatrix.get(),
                                                                                  hist.binEdgesY(options),
                                                                                  hist.binEdgesY(options));

            std::unique_ptr<TH1> unfoldedWithInverse = U::unfoldWithInversion(config, squaredData.get(), squaredBackground.get(), squaredMatrix.get());
            if (config->normalized()) {
                U::normalizeResult(unfoldedWithInverse.get());
            }
            unfoldedWithInverse->SetName(U::unfoldedName(hist.quantityX, U::Direct, U::Distribution, nominalTree, "inversion_unfolding").c_str());
            unfoldedWithInverse->SetTitle(unfoldedWithInverse->GetName());
            for (int i = 1; i <= unfoldedWithInverse->GetNbinsX(); i++) {
                unfoldedWithInverse->SetBinError(i, 0);
            }
            unfoldedWithInverse->Write();

            auto unfoldedWithInverseRatio = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedWithInverse->Clone(U::unfoldedName(hist.quantityX, U::Direct, U::Distribution, nominalTree, "inversion_unfolding_ratio").c_str())));
            unfoldedWithInverseRatio->SetTitle(unfoldedWithInverseRatio->GetName());
            unfoldedWithInverseRatio->Divide(nominal.truth.get());
            for (int i = 1; i <= unfoldedWithInverseRatio->GetNbinsX(); i++) {
                unfoldedWithInverseRatio->SetBinError(i, 0);
            }
            unfoldedWithInverseRatio = TN::Histograms::H1D::removeLastBin(unfoldedWithInverseRatio.get(), hist.binEdgesY(optionsNoLast));

            std::string selectedFunctionName;
            auto functIt = config->dataStressTestFunctionsMap().find(hist.quantityX);
            if (functIt != config->dataStressTestFunctionsMap().end()) {
                selectedFunctionName = functIt->second;
            }
            std::unique_ptr<TF1> bestFunction;
            std::unique_ptr<TF1> selectedFunction;
            TFitResultPtr bestResult{};
            TFitResultPtr selectedResult{};
            std::cout << "    Stress test preparation: Running fit on inversion ratio\n";
            for (const std::string &function : config->dataStressTestFunctions()) {
                const TFitResultPtr result = unfoldedWithInverseRatio->Fit(function.c_str(), "QWS");
                if (result < 0) {
                    continue;
                }

                if (bestResult < 0 || result->Chi2() / result->Ndf() < bestResult->Chi2() / bestResult->Ndf()) {
                    bestResult = result;
                    bestFunction = std::unique_ptr<TF1>(dynamic_cast<TF1 *>(unfoldedWithInverseRatio->GetFunction(function.c_str())->Clone()));
                }
                if (!selectedFunctionName.empty() && function == selectedFunctionName) {
                    selectedResult = result;
                    selectedFunction = std::unique_ptr<TF1>(dynamic_cast<TF1 *>(unfoldedWithInverseRatio->GetFunction(function.c_str())->Clone()));
                }
            }

            if (bestResult >= 0) {
                std::cout << "      Best fit: " << bestFunction->GetName() << "\n";
                if (!selectedFunctionName.empty()) {
                    if (selectedResult >= 0) {
                        std::cout << "      Selected fit: " << selectedFunction->GetName() << "\n";
                        bestFunction = std::move(selectedFunction);
                    } else {
                        std::cerr << "      Selected fit failed!\n";
                    }
                }

                unfoldedWithInverseRatio->Fit(bestFunction->GetName(), "QWS");
            } else {
                std::cerr << "      All fits failed!\n";
            }

            unfoldedWithInverseRatio->Write();
            unfoldedWithInverseRatio->SetName(U::unfoldedName(hist.quantityY, U::Direct, U::Distribution, nominalTree, "inversion_unfolding_ratio").c_str());
            unfoldedWithInverseRatio->SetTitle(unfoldedWithInverseRatio->GetName());
            unfoldedWithInverseRatio->Write();

            bestFunction->SetName(U::unfoldedName(hist.quantityX, U::Direct, U::Distribution, nominalTree, "inversion_weight_function").c_str());
            bestFunction->SetTitle(bestFunction->GetName());
            bestFunction->Write();
            bestFunction->SetName(U::unfoldedName(hist.quantityY, U::Direct, U::Distribution, nominalTree, "inversion_weight_function").c_str());
            bestFunction->SetTitle(bestFunction->GetName());
            bestFunction->Write();

            out->cd();

            // Load systematics data
            std::unordered_map<std::string, U::SysData> sysData;
            for (const S::Info &sys : systematicsSet) {
                if (sys.type == S::Nominal || sys.type == S::StressTest) {
                    auto [it, _] = sysData.emplace(sys.name, U::SysData());
                    if (sys.type == S::StressTest) {
                        LOAD_HISTOGRAM_1D(it->second.truth1up, U::histogramName(sys.name + "__1up", U::Signal, hist.quantityY));
                        LOAD_HISTOGRAM_1D(it->second.reco1up, U::histogramName(sys.name + "__1up", U::Signal, hist.quantityX));
                        LOAD_HISTOGRAM_1D(it->second.recoMatched1up, U::histogramName(sys.name + "__1up", U::Signal, hist.quantityX, "matched"));
                    }
                    continue;
                }

                const std::string tree1up = sys.name + "__1up";
                const std::string tree1down = sys.name + "__1down";

                U::SysData data;
                LOAD_HISTOGRAM_1D(data.pseudoData1up, U::histogramName(tree1up, U::PseudoData, hist.quantityX));
                LOAD_HISTOGRAM_1D(data.background1up, U::histogramName(tree1up, U::Background, hist.quantityX));
                LOAD_HISTOGRAM_2D(data.migrationMatrix1up, U::histogramName(tree1up, U::MigrationMatrix, hist.quantityX));
                LOAD_HISTOGRAM_1D(data.truth1up, U::histogramName(tree1up, U::Signal, hist.quantityY));
                data.truth1up->Scale(TN::LuminosityInverse);
                LOAD_HISTOGRAM_1D(data.reco1up, U::histogramName(tree1up, U::Signal, hist.quantityX));
                LOAD_HISTOGRAM_1D(data.recoMatched1up, U::histogramName(tree1up, U::Signal, hist.quantityX, "matched"));
                LOAD_HISTOGRAM_1D(data.deltaPseudoData1up, U::histogramName(tree1up, U::AbsDeltaPseudoData, hist.quantityX));
                LOAD_HISTOGRAM_1D(data.deltaBackground1up, U::histogramName(tree1up, U::AbsDeltaBackground, hist.quantityX));
                LOAD_HISTOGRAM_2D(data.deltaMigrationMatrix1up, U::histogramName(tree1up, U::AbsDeltaMigrationMatrix, hist.quantityX));
                LOAD_HISTOGRAM_1D(data.relativeDeltaPseudoData1up, U::histogramName(tree1up, U::RelDeltaPseudoData, hist.quantityX));
                LOAD_HISTOGRAM_1D(data.relativeDeltaBackground1up, U::histogramName(tree1up, U::RelDeltaBackground, hist.quantityX));
                LOAD_HISTOGRAM_2D(data.relativeDeltaMigrationMatrix1up, U::histogramName(tree1up, U::RelDeltaMigrationMatrix, hist.quantityX));

                if (!sys.symmetrize) {
                    LOAD_HISTOGRAM_1D(data.pseudoData1down, U::histogramName(tree1down, U::PseudoData, hist.quantityX));
                    LOAD_HISTOGRAM_1D(data.background1down, U::histogramName(tree1down, U::Background, hist.quantityX));
                    LOAD_HISTOGRAM_2D(data.migrationMatrix1down, U::histogramName(tree1down, U::MigrationMatrix, hist.quantityX));
                    LOAD_HISTOGRAM_1D(data.truth1down, U::histogramName(tree1down, U::Signal, hist.quantityY));
                    data.truth1down->Scale(TN::LuminosityInverse);
                    LOAD_HISTOGRAM_1D(data.reco1down, U::histogramName(tree1down, U::Signal, hist.quantityX));
                    LOAD_HISTOGRAM_1D(data.recoMatched1down, U::histogramName(tree1down, U::Signal, hist.quantityX, "matched"));
                    LOAD_HISTOGRAM_1D(data.deltaPseudoData1down, U::histogramName(tree1down, U::AbsDeltaPseudoData, hist.quantityX));
                    LOAD_HISTOGRAM_1D(data.deltaBackground1down, U::histogramName(tree1down, U::AbsDeltaBackground, hist.quantityX));
                    LOAD_HISTOGRAM_2D(data.deltaMigrationMatrix1down, U::histogramName(tree1down, U::AbsDeltaMigrationMatrix, hist.quantityX));
                    LOAD_HISTOGRAM_1D(data.relativeDeltaPseudoData1down, U::histogramName(tree1down, U::RelDeltaPseudoData, hist.quantityX));
                    LOAD_HISTOGRAM_1D(data.relativeDeltaBackground1down, U::histogramName(tree1down, U::RelDeltaBackground, hist.quantityX));
                    LOAD_HISTOGRAM_2D(data.relativeDeltaMigrationMatrix1down, U::histogramName(tree1down, U::RelDeltaMigrationMatrix, hist.quantityX));
                }

                sysData.emplace(sys.name, std::move(data));
            }

            // Toys for statistics
            std::vector<std::unique_ptr<TH1>> listUnfoldedStatQuantileData;
            std::vector<std::unique_ptr<TH1>> listUnfoldedStatQuantileMC;
            std::vector<std::unique_ptr<TH1>> listUnfoldedStatQuantileNominalData;
            std::vector<std::unique_ptr<TH1>> listUnfoldedStatQuantileNominalMC;
            std::vector<std::unique_ptr<TH1>> listUnfoldedStatCovarianceData;
            std::vector<std::unique_ptr<TH1>> listUnfoldedStatCovarianceMC;
            std::vector<std::unique_ptr<TH2>> listCovarianceStatMC;
            std::vector<std::unique_ptr<TH2>> listCovarianceStatData;
            if (nToysStat > 0) {
                const S::Info sysStatData(S::Nominal, std::string(S::OutStatData));
                const S::Info sysStatMC(S::Nominal, std::string(S::OutStatMC));

                // Create empty covariance matrix by just passing the nominal
                auto covarianceMatrixStatData = U::covarianceMatrix(unfoldedNominal.get(), nullptr);
                auto covarianceMatrixStatMC = U::covarianceMatrix(unfoldedNominal.get(), nullptr);

                // Matrix to hold toys results
                auto toyDeltaMatrixStatData = std::make_unique<TH2D>("toy_delta_matrix_stat_data", "", hist.binEdgesY(options).size() - 1, hist.binEdgesY(options).data(), 10000, -1, 1); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                auto toyDeltaMatrixStatMC = std::make_unique<TH2D>("toy_delta_matrix_stat_mc", "", hist.binEdgesY(options).size() - 1, hist.binEdgesY(options).data(), 10000, -1, 1);     // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

                // Loop over toys for data
                std::cout << "  " << sysStatData.name << '\n';
                const auto toyStartTimeData = std::chrono::steady_clock::now();
                for (uint32_t t{1}; t <= nToysStat; t++) {
                    const std::unique_ptr<TH1> toyData = U::toyStatPoisson(nominal.data.get(), &randomGenerator);
                    const std::unique_ptr<TH1> unfoldedToy = U::unfold(config, toyData.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData());
                    if (config->normalized()) {
                        U::normalizeResult(unfoldedToy.get(), unfoldedNominalFull.get());
                    }

                    const std::unique_ptr<TH1> unfoldedRelativeDelta = U::relativeDelta(unfoldedNominal.get(), unfoldedToy.get(), false);
                    for (int i = 1; i <= unfoldedRelativeDelta->GetNbinsX(); i++) {
                        toyDeltaMatrixStatData->Fill(unfoldedRelativeDelta->GetXaxis()->GetBinCenter(i), unfoldedRelativeDelta->GetBinContent(i));
                    }
                    covarianceMatrixStatData->Add(U::covarianceMatrix(unfoldedNominal.get(), unfoldedToy.get()).get());

                    // Timing
                    if (t != nToysStat && t % 1000 == 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        const auto toyEndTimeData = std::chrono::steady_clock::now();
                        const std::chrono::duration<double> toyDurationData = toyEndTimeData - toyStartTimeData;
                        std::cout << "    " << t << " / " << nToysStat << ", " << (t / toyDurationData.count()) << " toys / second\n";
                    }
                }
                // Timing
                const auto toyEndTimeData = std::chrono::steady_clock::now();
                const std::chrono::duration<double> toyDurationData = toyEndTimeData - toyStartTimeData;
                std::cout << "    " << nToysStat << " / " << nToysStat << ", " << (nToysStat / toyDurationData.count()) << " toys / second\n";

                // Loop over toys for MC
                std::cout << "  " << sysStatMC.name << '\n';
                const auto toyStartTimeMC = std::chrono::steady_clock::now();
                for (uint32_t t{1}; t <= nToysStat; t++) {
                    const std::unique_ptr<TH1> toyBackground = U::toyStatNormal(nominal.background.get(), &randomGenerator);
                    const std::unique_ptr<TH2> toyMatrix = U::toyStatNormal(nominal.migrationMatrix.get(), &randomGenerator);
                    const std::unique_ptr<TH1> unfoldedToy = U::unfold(config, nominal.data.get(), toyBackground.get(), toyMatrix.get(), nullptr, config->pseudoData());
                    if (config->normalized()) {
                        U::normalizeResult(unfoldedToy.get(), unfoldedNominalFull.get());
                    }

                    const std::unique_ptr<TH1> unfoldedRelativeDelta = U::relativeDelta(unfoldedNominal.get(), unfoldedToy.get(), false);
                    for (int i = 1; i <= unfoldedRelativeDelta->GetNbinsX(); i++) {
                        toyDeltaMatrixStatMC->Fill(unfoldedRelativeDelta->GetXaxis()->GetBinCenter(i), unfoldedRelativeDelta->GetBinContent(i));
                    }
                    covarianceMatrixStatMC->Add(U::covarianceMatrix(unfoldedNominal.get(), unfoldedToy.get()).get());

                    // Timing
                    if (t != nToysStat && t % 1000 == 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        const auto toyEndTimeMC = std::chrono::steady_clock::now();
                        const std::chrono::duration<double> toyDurationMC = toyEndTimeMC - toyStartTimeMC;
                        std::cout << "    " << t << " / " << nToysStat << ", " << (t / toyDurationMC.count()) << " toys / second\n";
                    }
                }
                // Timing
                const auto toyEndTimeMC = std::chrono::steady_clock::now();
                const std::chrono::duration<double> toyDurationMC = toyEndTimeMC - toyStartTimeMC;
                std::cout << "    " << nToysStat << " / " << nToysStat << ", " << (nToysStat / toyDurationMC.count()) << " toys / second\n";

                toyDeltaMatrixStatData->SetName(unfoldedName(hist.quantityX, U::Quantile, U::ToyMatrix, sysStatData.name).c_str());
                toyDeltaMatrixStatData->SetTitle(toyDeltaMatrixStatData->GetName());
                toyDeltaMatrixStatData->Write();

                toyDeltaMatrixStatMC->SetName(unfoldedName(hist.quantityX, U::Quantile, U::ToyMatrix, sysStatMC.name).c_str());
                toyDeltaMatrixStatMC->SetTitle(toyDeltaMatrixStatMC->GetName());
                toyDeltaMatrixStatMC->Write();

                // Get quantiles
                U::postprocessQuantiles(hist.quantityX, sysStatData, U::Quantile, unfoldedNominal.get(), toyDeltaMatrixStatData.get(), listUnfoldedStatQuantileData, true);
                U::postprocessQuantiles(hist.quantityX, sysStatData, U::QuantileNominal, unfoldedNominal.get(), toyDeltaMatrixStatData.get(), listUnfoldedStatQuantileNominalData);

                U::postprocessQuantiles(hist.quantityX, sysStatMC, U::Quantile, unfoldedNominal.get(), toyDeltaMatrixStatMC.get(), listUnfoldedStatQuantileMC, true);
                U::postprocessQuantiles(hist.quantityX, sysStatMC, U::QuantileNominal, unfoldedNominal.get(), toyDeltaMatrixStatMC.get(), listUnfoldedStatQuantileNominalMC);

                // Build final covariance matrix
                covarianceMatrixStatData->Scale(1.0 / nToysStat);
                covarianceMatrixStatMC->Scale(1.0 / nToysStat);

                U::postprocessCovarianceMatrix(hist.quantityX, sysStatData, unfoldedNominal.get(), covarianceMatrixStatData.get(), listUnfoldedStatCovarianceData);
                U::postprocessCovarianceMatrix(hist.quantityX, sysStatMC, unfoldedNominal.get(), covarianceMatrixStatMC.get(), listUnfoldedStatCovarianceMC);

                U::writeCovarianceCorrelationMatrix(hist.quantityX, sysStatData, U::Covariance, covarianceMatrixStatData.get());
                U::writeCovarianceCorrelationMatrix(hist.quantityX, sysStatMC, U::Covariance, covarianceMatrixStatMC.get());
                // for direct
                U::writeCovarianceCorrelationMatrix(hist.quantityX, sysStatData, U::Direct, covarianceMatrixStatData.get());
                U::writeCovarianceCorrelationMatrix(hist.quantityX, sysStatMC, U::Direct, covarianceMatrixStatMC.get());

                // Store for later
                listCovarianceStatData.emplace_back(std::move(covarianceMatrixStatData));
                listCovarianceStatMC.emplace_back(std::move(covarianceMatrixStatMC));
            }

            // Run uncorrelated systematics
            std::vector<std::unique_ptr<TH1>> listUnfoldedDirect;
            std::vector<std::unique_ptr<TH1>> listUnfoldedDirectDetector;
            std::vector<std::unique_ptr<TH1>> listUnfoldedDirectTheory;
            std::vector<std::unique_ptr<TH1>> listUnfoldedDirectEnvelope;
            std::vector<std::unique_ptr<TH1>> listUnfoldedDirectEnvelopeDetector;
            std::vector<std::unique_ptr<TH1>> listUnfoldedDirectEnvelopeTheory;
            std::vector<std::unique_ptr<TH1>> listUnfoldedQuantile;
            std::vector<std::unique_ptr<TH1>> listUnfoldedQuantileNominal;
            std::vector<std::unique_ptr<TH1>> listUnfoldedCovariance;
            std::vector<std::unique_ptr<TH2>> listCovarianceDirect;
            std::vector<std::unique_ptr<TH2>> listCovarianceToys;
            for (const S::Info &sys : systematicsSet) {
                std::cout << "  " << sys.name << '\n';

                const std::string tree1up = sys.name + "__1up";
                const std::string tree1down = sys.name + "__1down";

                // Get cached data
                const U::SysData &data = sysData.at(sys.name);

                // Direct unfolding
                std::unique_ptr<TH1> unfolded1up;
                std::unique_ptr<TH1> unfolded1down;
                if (sys.type == S::StressTest) {
                    unfolded1up = U::unfold(&configStress, data.reco1up.get(), nullptr, nominal.migrationMatrix.get(), nullptr, config->pseudoData());
                } else if (sys.name == S::OutLuminosity) {
                    const std::unique_ptr<TH1> background1up = U::toyDelta(nominal.background.get(), nominal.background.get(), 1.0 + TN::LuminosityUncertainty);
                    const std::unique_ptr<TH1> background1down = U::toyDelta(nominal.background.get(), nominal.background.get(), 1.0 - TN::LuminosityUncertainty);

                    unfolded1up = U::unfold(config, nominal.data.get(), background1up.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData());
                    unfolded1up->Scale(1.0 / (1.0 + TN::LuminosityUncertainty));
                    unfolded1down = U::unfold(config, nominal.data.get(), background1down.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData());
                    unfolded1down->Scale(1.0 / (1.0 - TN::LuminosityUncertainty));
                } else if (S::isSignalTheory(sys) && config->theoryMode() != U::TheoryDirect) {
                    if (config->theoryMode() == U::TheoryWithFoldingData) {
                        const std::unique_ptr<TH1> data1up = U::relativeCorrection(nominal.data.get(), data.relativeDeltaPseudoData1up.get(), 1.0);
                        unfolded1up = U::unfold(config, data1up.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData());

                        if (!sys.symmetrize) {
                            const std::unique_ptr<TH1> data1down = U::relativeCorrection(nominal.data.get(), data.relativeDeltaPseudoData1down.get(), 1.0);
                            unfolded1down = U::unfold(config, data1down.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData());
                        }
                    } else if (config->theoryMode() == U::TheoryWithFoldingPseudoData) {
                        const std::unique_ptr<TH1> data1up = U::relativeCorrection(nominal.pseudoData.get(), data.relativeDeltaPseudoData1up.get(), 1.0);
                        unfolded1up = U::unfold(config, data1up.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, true);
                        const std::unique_ptr<TH1> delta1up = U::relativeDelta(unfoldedPseudoData.get(), unfolded1up.get(), false);
                        unfolded1up = U::relativeCorrection(unfoldedNominal.get(), delta1up.get(), 1.0);

                        if (!sys.symmetrize) {
                            const std::unique_ptr<TH1> data1down = U::relativeCorrection(nominal.pseudoData.get(), data.relativeDeltaPseudoData1down.get(), 1.0);
                            unfolded1down = U::unfold(config, data1down.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, true);
                            const std::unique_ptr<TH1> delta1down = U::relativeDelta(unfoldedPseudoData.get(), unfolded1down.get(), false);
                            unfolded1down = U::relativeCorrection(unfoldedNominal.get(), delta1down.get(), 1.0);
                        }
                    } else if (config->theoryMode() == U::TheoryNonClosureDirect) {
                        unfolded1up = U::unfold(config, nominal.pseudoData.get(), nominal.background.get(), data.migrationMatrix1up.get(), nullptr, true);
                        const std::unique_ptr<TH1> delta1up = U::relativeDelta(nominal.truth.get(), unfolded1up.get(), false);
                        unfolded1up = U::relativeCorrection(unfoldedNominal.get(), delta1up.get(), 1.0);

                        if (!sys.symmetrize) {
                            unfolded1down = U::unfold(config, nominal.pseudoData.get(), nominal.background.get(), data.migrationMatrix1down.get(), nullptr, true);
                            const std::unique_ptr<TH1> delta1down = U::relativeDelta(nominal.truth.get(), unfolded1down.get(), false);
                            unfolded1down = U::relativeCorrection(unfoldedNominal.get(), delta1down.get(), 1.0);
                        }
                    } else if (config->theoryMode() == U::TheoryNonClosureAlternative) {
                        unfolded1up = U::unfold(config, data.pseudoData1up.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, true);
                        const std::unique_ptr<TH1> delta1up = U::relativeDelta(data.truth1up.get(), unfolded1up.get(), false);
                        unfolded1up = U::relativeCorrection(unfoldedNominal.get(), delta1up.get(), 1.0);

                        if (!sys.symmetrize) {
                            unfolded1down = U::unfold(config, data.pseudoData1down.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, true);
                            const std::unique_ptr<TH1> delta1down = U::relativeDelta(data.truth1down.get(), unfolded1down.get(), false);
                            unfolded1down = U::relativeCorrection(unfoldedNominal.get(), delta1down.get(), 1.0);
                        }
                    }
                } else if (config->systematicsMode() == U::OptionA) {
                    unfolded1up = U::unfold(config, nominal.data.get(), data.background1up.get(), data.migrationMatrix1up.get(), nullptr, config->pseudoData());
                    if (!sys.symmetrize) {
                        unfolded1down = U::unfold(config, nominal.data.get(), data.background1down.get(), data.migrationMatrix1down.get(), nullptr, config->pseudoData());
                    }
                } else if (config->systematicsMode() == U::OptionB) {
                    const std::unique_ptr<TH1> data1up = U::relativeCorrection(nominal.data.get(), data.relativeDeltaPseudoData1up.get(), -1.0);
                    unfolded1up = U::unfold(config, data1up.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData());

                    if (!sys.symmetrize) {
                        const std::unique_ptr<TH1> data1down = U::relativeCorrection(nominal.data.get(), data.relativeDeltaPseudoData1down.get(), -1.0);
                        unfolded1down = U::unfold(config, data1down.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData());
                    }
                } else {
                    return TN::returnError(TN::TaskError::CommandLineRuntimeError);
                }

                if (sys.symmetrize) {
                    unfolded1down = S::symmetrize(unfoldedNominal.get(), unfolded1up.get());
                }

                if (config->normalized()) {
                    U::normalizeResult(unfolded1up.get());
                    U::normalizeResult(unfolded1down.get());
                }

                unfolded1up->SetName(U::unfoldedName(hist.quantityX, U::Direct, U::Distribution, tree1up).c_str());
                unfolded1down->SetName(U::unfoldedName(hist.quantityX, U::Direct, U::Distribution, tree1down).c_str());
                unfolded1up->SetTitle(unfolded1up->GetName());
                unfolded1down->SetTitle(unfolded1down->GetName());
                for (int i = 1; i <= unfoldedNominal->GetNbinsX(); i++) {
                    unfolded1up->SetBinError(i, 0);
                    unfolded1down->SetBinError(i, 0);
                }
                unfolded1up->Write();
                unfolded1down->Write();

                U::writeRelativeUncertainty(unfoldedNominal.get(), unfolded1up.get(), U::unfoldedName(hist.quantityX, U::Direct, U::Uncertainty, tree1up));
                U::writeRelativeUncertainty(unfoldedNominal.get(), unfolded1down.get(), U::unfoldedName(hist.quantityX, U::Direct, U::Uncertainty, tree1down));

                // Store covariance/correlation matrices
                const std::unique_ptr<TH1> unfoldedSymm = U::symmetrizeResult(unfoldedNominal.get(), unfolded1up.get(), unfolded1down.get());
                std::unique_ptr<TH2> covarianceMatrix = U::covarianceMatrix(unfoldedNominal.get(), unfoldedSymm.get());
                U::writeCovarianceCorrelationMatrix(hist.quantityX, sys, U::Direct, covarianceMatrix.get());
                listCovarianceDirect.emplace_back(std::move(covarianceMatrix));

                // Envelope
                auto unfoldedEnvelope1up = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(U::unfoldedName(hist.quantityX, U::DirectEnvelope, U::Distribution, tree1up).c_str())));
                unfoldedEnvelope1up->SetTitle(unfoldedEnvelope1up->GetName());
                auto unfoldedEnvelope1down = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(unfoldedNominal->Clone(U::unfoldedName(hist.quantityX, U::DirectEnvelope, U::Distribution, tree1down).c_str())));
                unfoldedEnvelope1down->SetTitle(unfoldedEnvelope1down->GetName());

                for (int i = 1; i <= unfoldedNominal->GetNbinsX(); i++) {
                    unfoldedEnvelope1up->SetBinContent(i, unfolded1up->GetBinContent(i) >= unfolded1down->GetBinContent(i) ? unfolded1up->GetBinContent(i) : unfolded1down->GetBinContent(i));
                    unfoldedEnvelope1up->SetBinError(i, 0);
                    unfoldedEnvelope1down->SetBinContent(i, unfolded1up->GetBinContent(i) >= unfolded1down->GetBinContent(i) ? unfolded1down->GetBinContent(i) : unfolded1up->GetBinContent(i));
                    unfoldedEnvelope1down->SetBinError(i, 0);
                }

                unfoldedEnvelope1up->Write();
                unfoldedEnvelope1down->Write();

                U::writeRelativeUncertainty(unfoldedNominal.get(), unfoldedEnvelope1up.get(), U::unfoldedName(hist.quantityX, U::DirectEnvelope, U::Uncertainty, tree1up));
                U::writeRelativeUncertainty(unfoldedNominal.get(), unfoldedEnvelope1down.get(), U::unfoldedName(hist.quantityX, U::DirectEnvelope, U::Uncertainty, tree1down));

                if (sys.summary == S::TheorySignalSummary || sys.summary == S::TheoryBackgroundSummary) {
                    listUnfoldedDirectTheory.emplace_back(dynamic_cast<TH1 *>(unfolded1up->Clone(unfolded1up->GetName())));
                    listUnfoldedDirectTheory.emplace_back(dynamic_cast<TH1 *>(unfolded1down->Clone(unfolded1down->GetName())));
                    listUnfoldedDirectEnvelopeTheory.emplace_back(dynamic_cast<TH1 *>(unfolded1up->Clone(unfolded1up->GetName())));
                    listUnfoldedDirectEnvelopeTheory.emplace_back(dynamic_cast<TH1 *>(unfolded1down->Clone(unfolded1down->GetName())));
                } else {
                    listUnfoldedDirectDetector.emplace_back(dynamic_cast<TH1 *>(unfolded1up->Clone(unfolded1up->GetName())));
                    listUnfoldedDirectDetector.emplace_back(dynamic_cast<TH1 *>(unfolded1down->Clone(unfolded1down->GetName())));
                    listUnfoldedDirectEnvelopeDetector.emplace_back(dynamic_cast<TH1 *>(unfolded1up->Clone(unfolded1up->GetName())));
                    listUnfoldedDirectEnvelopeDetector.emplace_back(dynamic_cast<TH1 *>(unfolded1down->Clone(unfolded1down->GetName())));
                }

                listUnfoldedDirect.emplace_back(std::move(unfolded1up));
                listUnfoldedDirect.emplace_back(std::move(unfolded1down));
                listUnfoldedDirectEnvelope.emplace_back(std::move(unfoldedEnvelope1up));
                listUnfoldedDirectEnvelope.emplace_back(std::move(unfoldedEnvelope1down));

                // Toys for single systematics
                if (nToysSys == 0) {
                    continue;
                }

                // Create empty covariance matrix by just passing the nominal
                covarianceMatrix = U::covarianceMatrix(unfoldedNominal.get(), nullptr);

                // Matrix to hold toys results
                auto toyDeltaMatrix = std::make_unique<TH2D>("toy_delta_matrix", "", hist.binEdgesY(options).size() - 1, hist.binEdgesY(options).data(), 10000, -1, 1); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                // Loop over toys
                const auto toyStartTime = std::chrono::steady_clock::now();
                for (uint32_t t{1}; t <= nToysSys; t++) {
                    const double xSys = randomGenerator.generateNormal();
                    // std::cout << "    Toy #" << t << ": " << xSys << '\n';

                    std::unique_ptr<TH1> unfoldedToy;
                    if (sys.name == S::OutLuminosity) {
                        const std::unique_ptr<TH1> toyBackground = U::toyDelta(nominal.background.get(), nominal.background.get(), 1.0 + (xSys * TN::LuminosityUncertainty));

                        unfoldedToy = U::unfold(config, nominal.data.get(), toyBackground.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData());
                        unfoldedToy->Scale(1.0 / (1.0 + xSys * TN::LuminosityUncertainty));
                    } else if (S::isSignalTheory(sys) && config->theoryMode() != U::TheoryDirect) {
                        if (config->theoryMode() == U::TheoryWithFoldingData) {
                            const std::unique_ptr<TH1> dataToyDelta = U::toyDelta(data.deltaPseudoData1up.get(), data.deltaPseudoData1down.get(), xSys);
                            const std::unique_ptr<TH1> toyData = U::absoluteCorrection(nominal.data.get(), dataToyDelta.get());

                            unfoldedToy = U::unfold(config, toyData.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData());
                        } else if (config->theoryMode() == U::TheoryWithFoldingPseudoData) {
                            const std::unique_ptr<TH1> dataToyDelta = U::toyDelta(data.deltaPseudoData1up.get(), data.deltaPseudoData1down.get(), xSys);
                            const std::unique_ptr<TH1> toyData = U::absoluteCorrection(nominal.pseudoData.get(), dataToyDelta.get());

                            const std::unique_ptr<TH1> toy = U::unfold(config, toyData.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, true);
                            const std::unique_ptr<TH1> deltaToy = U::relativeDelta(unfoldedPseudoData.get(), toy.get(), false);
                            unfoldedToy = U::relativeCorrection(unfoldedNominal.get(), deltaToy.get(), 1.0);
                        } else if (config->theoryMode() == U::TheoryNonClosureDirect) {
                            const std::unique_ptr<TH1> toy1up = U::unfold(config, nominal.pseudoData.get(), nominal.background.get(), data.migrationMatrix1up.get(), nullptr, true);
                            const std::unique_ptr<TH1> delta1up = U::relativeDelta(nominal.truth.get(), toy1up.get(), false);

                            std::unique_ptr<TH1> deltaToy;
                            if (!sys.symmetrize) {
                                const std::unique_ptr<TH1> toy1down = U::unfold(config, nominal.pseudoData.get(), nominal.background.get(), data.migrationMatrix1down.get(), nullptr, true);
                                const std::unique_ptr<TH1> delta1down = U::relativeDelta(nominal.truth.get(), toy1down.get(), false);
                                deltaToy = U::toyDelta(delta1up.get(), delta1down.get(), xSys);
                            } else {
                                deltaToy = U::toyDelta(delta1up.get(), nullptr, xSys);
                            }
                            unfoldedToy = U::relativeCorrection(unfoldedNominal.get(), deltaToy.get(), 1.0);
                        } else if (config->theoryMode() == U::TheoryNonClosureAlternative) {
                            const std::unique_ptr<TH1> toy1up = U::unfold(config, data.pseudoData1up.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, true);
                            const std::unique_ptr<TH1> toy1down = U::unfold(config, data.pseudoData1down.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, true);

                            const std::unique_ptr<TH1> delta1up = U::relativeDelta(data.truth1up.get(), toy1up.get(), false);
                            const std::unique_ptr<TH1> delta1down = U::relativeDelta(data.truth1down.get(), toy1down.get(), false);

                            const std::unique_ptr<TH1> deltaToy = U::toyDelta(delta1up.get(), delta1down.get(), xSys);
                            unfoldedToy = U::relativeCorrection(unfoldedNominal.get(), deltaToy.get(), 1.0);
                        }
                    } else if (config->systematicsMode() == U::OptionA) {
                        const std::unique_ptr<TH2> deltaToyMigrationMatrix = U::toyDelta(data.deltaMigrationMatrix1up.get(), data.deltaMigrationMatrix1down.get(), xSys);
                        const std::unique_ptr<TH2> toyMigrationMatrix(U::absoluteCorrection(nominal.migrationMatrix.get(), deltaToyMigrationMatrix.get()));
                        const std::unique_ptr<TH1> deltaToyBackground = U::toyDelta(data.deltaBackground1up.get(), data.deltaBackground1down.get(), xSys);
                        const std::unique_ptr<TH1> toyBackground = U::absoluteCorrection(nominal.background.get(), deltaToyBackground.get());

                        unfoldedToy = U::unfold(config, nominal.data.get(), toyBackground.get(), toyMigrationMatrix.get(), nullptr, config->pseudoData());
                    } else if (config->systematicsMode() == U::OptionB) {
                        const std::unique_ptr<TH1> dataToyRelativeDelta = U::toyDelta(data.relativeDeltaPseudoData1up.get(), data.relativeDeltaPseudoData1down.get(), xSys);
                        const std::unique_ptr<TH1> toyData = U::relativeCorrection(nominal.data.get(), dataToyRelativeDelta.get(), -1.0);

                        unfoldedToy = U::unfold(config, toyData.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData());
                    } else {
                        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
                    }

                    if (config->normalized()) {
                        U::normalizeResult(unfoldedToy.get());
                    }

                    const std::unique_ptr<TH1> unfoldedRelativeDelta = U::relativeDelta(unfoldedNominal.get(), unfoldedToy.get(), false);
                    for (int i = 1; i <= unfoldedRelativeDelta->GetNbinsX(); i++) {
                        toyDeltaMatrix->Fill(unfoldedRelativeDelta->GetXaxis()->GetBinCenter(i), unfoldedRelativeDelta->GetBinContent(i));
                    }

                    // Add to covariance matrix
                    covarianceMatrix->Add(U::covarianceMatrix(unfoldedNominal.get(), unfoldedToy.get()).get());

                    // Timing
                    if (t != nToysSys && t % 1000 == 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        const auto toyEndTime = std::chrono::steady_clock::now();
                        const std::chrono::duration<double> toyDuration = toyEndTime - toyStartTime;
                        std::cout << "    " << t << " / " << nToysSys << ", " << (t / toyDuration.count()) << " toys / second\n";
                    }
                }
                // Timing
                const auto toyEndTime = std::chrono::steady_clock::now();
                const std::chrono::duration<double> toyDuration = toyEndTime - toyStartTime;
                std::cout << "    " << nToysSys << " / " << nToysSys << ", " << (nToysSys / toyDuration.count()) << " toys / second\n";

                // Get quantiles
                U::postprocessQuantiles(hist.quantityX, sys, U::Quantile, unfoldedNominal.get(), toyDeltaMatrix.get(), listUnfoldedQuantile);
                U::postprocessQuantiles(hist.quantityX, sys, U::QuantileNominal, unfoldedNominal.get(), toyDeltaMatrix.get(), listUnfoldedQuantileNominal);

                // Build final covariance matrix
                covarianceMatrix->Scale(1.0 / nToysSys);

                U::postprocessCovarianceMatrix(hist.quantityX, sys, unfoldedNominal.get(), covarianceMatrix.get(), listUnfoldedCovariance);

                // Store covariance/correlation matrices
                U::writeCovarianceCorrelationMatrix(hist.quantityX, sys, U::Covariance, covarianceMatrix.get());
                listCovarianceToys.emplace_back(std::move(covarianceMatrix));
            }

            // Direct sys
            if (!listUnfoldedDirect.empty()) {
                U::postprocessUncertaintiesSum(hist.quantityX, U::Direct, unfoldedNominal.get(), listUnfoldedDirect);
                U::postprocessCovarianceSum(hist.quantityX, U::Direct, unfoldedNominal.get(), listCovarianceDirect);

                U::postprocessUncertaintiesSum(hist.quantityX, U::Direct, unfoldedNominal.get(), listUnfoldedDirectDetector, S::Detector);
                U::postprocessUncertaintiesSum(hist.quantityX, U::Direct, unfoldedNominal.get(), listUnfoldedDirectTheory, S::Theory);
            }
            // Direct envelope
            if (!listUnfoldedDirectEnvelope.empty()) {
                U::postprocessUncertaintiesSum(hist.quantityX, U::DirectEnvelope, unfoldedNominal.get(), listUnfoldedDirectEnvelope);

                U::postprocessUncertaintiesSum(hist.quantityX, U::DirectEnvelope, unfoldedNominal.get(), listUnfoldedDirectEnvelopeDetector, S::Detector);
                U::postprocessUncertaintiesSum(hist.quantityX, U::DirectEnvelope, unfoldedNominal.get(), listUnfoldedDirectEnvelopeTheory, S::Theory);
            }
            // Toys quantiles
            if (!listUnfoldedQuantile.empty()) {
                U::postprocessUncertaintiesSum(hist.quantityX, U::Quantile, unfoldedNominal.get(), listUnfoldedQuantile);
            }
            // Toys quantiles relative to nominal
            if (!listUnfoldedQuantileNominal.empty()) {
                U::postprocessUncertaintiesSum(hist.quantityX, U::QuantileNominal, unfoldedNominal.get(), listUnfoldedQuantileNominal);
            }
            // Toys covariance
            if (!listUnfoldedCovariance.empty()) {
                U::postprocessUncertaintiesSum(hist.quantityX, U::Covariance, unfoldedNominal.get(), listUnfoldedCovariance);
                U::postprocessCovarianceSum(hist.quantityX, U::Covariance, unfoldedNominal.get(), listCovarianceToys);
            }

            // Run all systematics
            if (nToysTotal > 0) {
                const S::Info sysFullToys(S::Nominal, std::string(S::OutFullSysToys));

                // Create empty covariance matrix by just passing the nominal
                auto covarianceMatrix = U::covarianceMatrix(unfoldedNominal.get(), nullptr);

                // Matrix to hold toys results
                auto toyDeltaMatrix = std::make_unique<TH2D>("toy_delta_matrix", "", hist.binEdgesY(options).size() - 1, hist.binEdgesY(options).data(), 10000, -1, 1); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

                // Loop over toys
                std::cout << "  " << sysFullToys.name << '\n';
                const auto toyStartTime = std::chrono::steady_clock::now();
                for (uint32_t t{1}; t <= nToysTotal; t++) {
                    std::unique_ptr<TH2> deltaToyMigrationMatrix = hist.create();
                    std::unique_ptr<TH1> deltaToyBackground = std::make_unique<TH1D>("toy_delta_bkg", "", hist.binEdgesX(options).size() - 1, hist.binEdgesX(options).data());
                    std::unique_ptr<TH1> dataToyRelativeDelta = std::make_unique<TH1D>("toy_delta_data", "", hist.binEdgesX(options).size() - 1, hist.binEdgesX(options).data());
                    std::unique_ptr<TH1> truthToyRelativeDelta = std::make_unique<TH1D>("toy_delta_truth", "", hist.binEdgesY(options).size() - 1, hist.binEdgesY(options).data());
                    const double xSysLuminosity = randomGenerator.generateNormal();

                    for (const S::Info &sys : systematicsSet) {
                        if (sys.name == S::OutLuminosity) {
                            continue;
                        }

                        // Get cached data
                        const U::SysData &data = sysData.at(sys.name);
                        // Toy coefficient for sys
                        const double xSys = randomGenerator.generateNormal();

                        if (S::isSignalTheory(sys) && config->theoryMode() == U::TheoryNonClosureDirect) {
                            const std::unique_ptr<TH1> toy1up = U::unfold(config, nominal.pseudoData.get(), nominal.background.get(), data.migrationMatrix1up.get(), nullptr, true);
                            const std::unique_ptr<TH1> delta1up = U::relativeDelta(nominal.truth.get(), toy1up.get(), false);

                            std::unique_ptr<TH1> delta1down;
                            if (!sys.symmetrize) {
                                const std::unique_ptr<TH1> toy1down = U::unfold(config, nominal.pseudoData.get(), nominal.background.get(), data.migrationMatrix1down.get(), nullptr, true);
                                delta1down = U::relativeDelta(nominal.truth.get(), toy1down.get(), false);
                            }

                            truthToyRelativeDelta->Add(U::toyDelta(delta1up.get(), delta1down.get(), xSys).get());
                        } else if (S::isSignalTheory(sys) && config->theoryMode() == U::TheoryNonClosureAlternative) {
                            const std::unique_ptr<TH1> toy1up = U::unfold(config, data.pseudoData1up.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, true);
                            const std::unique_ptr<TH1> toy1down = U::unfold(config, data.pseudoData1down.get(), nominal.background.get(), nominal.migrationMatrix.get(), nullptr, true);

                            const std::unique_ptr<TH1> delta1up = U::relativeDelta(data.truth1up.get(), toy1up.get(), false);
                            const std::unique_ptr<TH1> delta1down = U::relativeDelta(data.truth1down.get(), toy1down.get(), false);

                            truthToyRelativeDelta->Add(U::toyDelta(delta1up.get(), delta1down.get(), xSys).get());
                        } else if ((S::isSignalTheory(sys) && (config->theoryMode() == U::TheoryWithFoldingData || config->theoryMode() == U::TheoryWithFoldingPseudoData)) || config->systematicsMode() == U::OptionB) {
                            dataToyRelativeDelta->Add(U::toyDelta(data.relativeDeltaPseudoData1up.get(), data.relativeDeltaPseudoData1down.get(), xSys).get());
                        } else if (config->systematicsMode() == U::OptionA) {
                            deltaToyMigrationMatrix->Add(U::toyDelta(data.relativeDeltaMigrationMatrix1up.get(), data.relativeDeltaMigrationMatrix1down.get(), xSys).get());
                            deltaToyBackground->Add(U::toyDelta(data.relativeDeltaBackground1up.get(), data.relativeDeltaBackground1down.get(), xSys).get());
                        } else {
                            return TN::returnError(TN::TaskError::CommandLineRuntimeError);
                        }
                    }

                    std::unique_ptr<TH1> unfoldedToy;
                    if (config->systematicsMode() == U::OptionA) {
                        const std::unique_ptr<TH2> toyMigrationMatrix = U::relativeCorrection(nominal.migrationMatrix.get(), deltaToyMigrationMatrix.get(), 1.0);
                        const std::unique_ptr<TH1> toyBackground = U::relativeCorrection(nominal.background.get(), deltaToyBackground.get(), 1.0);
                        toyBackground->Scale(1.0 + (xSysLuminosity * TN::LuminosityUncertainty));
                        const std::unique_ptr<TH1> toyData = U::relativeCorrection(nominal.data.get(), dataToyRelativeDelta.get(), 1.0);
                        unfoldedToy = U::unfold(config, toyData.get(), toyBackground.get(), toyMigrationMatrix.get(), nullptr, config->pseudoData());
                        unfoldedToy->Scale(1.0 / (1.0 + xSysLuminosity * TN::LuminosityUncertainty));
                    } else if (config->systematicsMode() == U::OptionB) {
                        const std::unique_ptr<TH1> toyData = U::relativeCorrection(nominal.data.get(), dataToyRelativeDelta.get(), -1.0);
                        const std::unique_ptr<TH1> toyBackground = U::toyDelta(nominal.background.get(), nominal.background.get(), 1.0 + (xSysLuminosity * TN::LuminosityUncertainty));
                        unfoldedToy = U::unfold(config, toyData.get(), toyBackground.get(), nominal.migrationMatrix.get(), nullptr, config->pseudoData());
                        unfoldedToy->Scale(1.0 / (1.0 + xSysLuminosity * TN::LuminosityUncertainty));
                    } else {
                        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
                    }

                    if (config->theoryMode() == U::TheoryNonClosureDirect || config->theoryMode() == U::TheoryNonClosureAlternative) {
                        unfoldedToy = U::relativeCorrection(unfoldedToy.get(), truthToyRelativeDelta.get(), 1.0);
                    }

                    if (config->normalized()) {
                        U::normalizeResult(unfoldedToy.get());
                    }

                    const std::unique_ptr<TH1> unfoldedRelativeDelta = U::relativeDelta(unfoldedNominal.get(), unfoldedToy.get(), false);
                    for (int i = 1; i <= unfoldedRelativeDelta->GetNbinsX(); i++) {
                        toyDeltaMatrix->Fill(unfoldedRelativeDelta->GetXaxis()->GetBinCenter(i), unfoldedRelativeDelta->GetBinContent(i));
                    }

                    // Add to covariance matrix
                    covarianceMatrix->Add(U::covarianceMatrix(unfoldedNominal.get(), unfoldedToy.get()).get());

                    // Timing
                    if (t != nToysTotal && t % 1000 == 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        const auto toyEndTime = std::chrono::steady_clock::now();
                        const std::chrono::duration<double> toyDuration = toyEndTime - toyStartTime;
                        std::cout << "    " << t << " / " << nToysTotal << ", " << (t / toyDuration.count()) << " toys / second\n";
                    }
                }
                // Timing
                const auto toyEndTime = std::chrono::steady_clock::now();
                const std::chrono::duration<double> toyDuration = toyEndTime - toyStartTime;
                std::cout << "    " << nToysTotal << " / " << nToysTotal << ", " << (nToysTotal / toyDuration.count()) << " toys / second\n";

                // Get quantiles
                std::vector<std::unique_ptr<TH1>> listUnfoldedQuantileFull;
                std::vector<std::unique_ptr<TH1>> listUnfoldedQuantileNominalFull;
                U::postprocessQuantiles(hist.quantityX, sysFullToys, U::Quantile, unfoldedNominal.get(), toyDeltaMatrix.get(), listUnfoldedQuantileFull);
                U::postprocessQuantiles(hist.quantityX, sysFullToys, U::QuantileNominal, unfoldedNominal.get(), toyDeltaMatrix.get(), listUnfoldedQuantileNominalFull);

                // Build final covariance matrix
                covarianceMatrix->Scale(1.0 / nToysTotal);
                std::vector<std::unique_ptr<TH1>> listUnfoldedCovarianceFull;
                U::postprocessCovarianceMatrix(hist.quantityX, sysFullToys, unfoldedNominal.get(), covarianceMatrix.get(), listUnfoldedCovarianceFull);

                // Store covariance/correlation matrices
                std::vector<std::unique_ptr<TH2>> listCovarianceFull;
                U::writeCovarianceCorrelationMatrix(hist.quantityX, sysFullToys, U::Covariance, covarianceMatrix.get());
                listCovarianceFull.emplace_back(std::move(covarianceMatrix));

                // Final uncertainties
                U::postprocessUncertaintiesFinal(hist.quantityX, U::Quantile, unfoldedNominal.get(), listUnfoldedQuantileFull, listUnfoldedStatQuantileData, listUnfoldedStatQuantileMC);
                U::postprocessUncertaintiesFinal(hist.quantityX, U::QuantileNominal, unfoldedNominal.get(), listUnfoldedQuantileNominalFull, listUnfoldedStatQuantileNominalData, listUnfoldedStatQuantileNominalMC);
                U::postprocessUncertaintiesFinal(hist.quantityX, U::Covariance, unfoldedNominal.get(), listUnfoldedCovarianceFull, listUnfoldedStatCovarianceData, listUnfoldedStatCovarianceMC);
                U::postprocessCovarianceFinal(hist.quantityX, U::Covariance, unfoldedNominal.get(), listCovarianceFull, listCovarianceStatData, listCovarianceStatData);
            }

            // Final uncertainties
            U::postprocessUncertaintiesFinal(hist.quantityX, U::Direct, unfoldedNominal.get(), listUnfoldedDirect, listUnfoldedStatQuantileData, listUnfoldedStatQuantileMC);
            U::postprocessUncertaintiesFinal(hist.quantityX, U::DirectEnvelope, unfoldedNominal.get(), listUnfoldedDirectEnvelope, listUnfoldedStatQuantileData, listUnfoldedStatQuantileMC);
            U::postprocessCovarianceFinal(hist.quantityX, U::Direct, unfoldedNominal.get(), listCovarianceDirect, listCovarianceStatData, listCovarianceStatData);
        }

        out->Close();
    }

    return 0;
}
