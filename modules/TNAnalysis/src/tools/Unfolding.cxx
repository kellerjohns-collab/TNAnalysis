#include "tools/Unfolding.h"

#include "common/Constants.h"
#include "common/SystematicsHelpers.h"
#include "common/enums/Unfolding.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "common/histograms/H2D.h"
#include "config/UnfoldingConfig.h"
#include "tools/RandomGenerator.h"

#ifdef WITH_ROOUNFOLD
#include <RooUnfoldBayes.h>
#include <RooUnfoldTUnfold.h>
#else
#include <TUnfoldDensity.h>
#endif

#include <Math/ProbFuncMathCore.h>
#include <TDecompSVD.h>
#include <TError.h>
#include <TGraph.h>
#include <TH1.h>
#include <TH2.h>
#include <TMatrixDfwd.h>
#include <TSpline.h>
#include <TUnfold.h>

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <memory>
#include <tuple>

namespace
{
constexpr TUnfold::ERegMode TUnfoldRegMode = TUnfold::kRegModeSize;
constexpr TUnfold::EConstraint TUnfoldConstraint = TUnfold::kEConstraintArea; // should not change for RooUnfold comparisons

#ifdef WITH_ROOUNFOLD
constexpr int IBU_NIterations = 4;
#endif

std::unique_ptr<TH1> backgroundSubtraction(const TH1 *data,
                                           const TH1 *background)
{
    auto hist = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(data->Clone("Unfolding_Input")));
    if (background != nullptr) {
        hist->Add(background, -1.);
    }
    return hist;
}

#ifdef WITH_ROOUNFOLD
std::unique_ptr<RooUnfoldResponse> createRooUnfoldResponse(const TH2 *migrationMatrix)
{
    auto matrix = std::unique_ptr<TH2>(dynamic_cast<TH2 *>(migrationMatrix->Clone("RooUnfold_MigrationMatrix")));
    auto fullReco = std::unique_ptr<TH1>(migrationMatrix->ProjectionX("RooUnfold_FullReco", 0, 0));
    auto fullTruth = std::unique_ptr<TH1>(migrationMatrix->ProjectionY("RooUnfold_FullTruth", 0, 0));

    for (int i = 1; i <= matrix->GetNbinsX(); ++i) {
        matrix->SetBinContent(i, 0, 0.);
        matrix->SetBinContent(i, matrix->GetNbinsY() + 1, 0.);
    }

    for (int j = 1; j <= matrix->GetNbinsY(); ++j) {
        matrix->SetBinContent(0, j, 0.);
        matrix->SetBinContent(matrix->GetNbinsX() + 1, j, 0.);
    }

    return std::make_unique<RooUnfoldResponse>(
        fullReco.get(),
        fullTruth.get(),
        matrix.get());
}
#endif

} // namespace

namespace TNAnalysis::Unfolding
{

void setupLogging()
{
    gErrorIgnoreLevel = kWarning;
}

std::unique_ptr<TH1> toyDelta(const TH1 *delta1up,
                              const TH1 *delta1down,
                              double xSys)
{
    std::unique_ptr<TH1> hist;
    if (delta1down != nullptr) {
        hist = std::unique_ptr<TH1>(dynamic_cast<TH1 *>((xSys < 0 ? delta1down : delta1up)->Clone("delta")));
    } else {
        const std::unique_ptr<TH1> symDelta1down = TNAnalysis::Systematics::symmetrizeDelta(delta1up);
        hist = std::unique_ptr<TH1>(dynamic_cast<TH1 *>((xSys < 0 ? symDelta1down.get() : delta1up)->Clone("delta")));
    }
    hist->Scale(std::abs(xSys));
    return hist;
}

std::unique_ptr<TH2> toyDelta(const TH2 *delta1up,
                              const TH2 *delta1down,
                              double xSys)
{
    std::unique_ptr<TH2> hist;
    if (delta1down != nullptr) {
        hist = std::unique_ptr<TH2>(dynamic_cast<TH2 *>((xSys < 0 ? delta1down : delta1up)->Clone("delta")));
    } else {
        const std::unique_ptr<TH2> symDelta1down = TNAnalysis::Systematics::symmetrizeDelta(delta1up);
        hist = std::unique_ptr<TH2>(dynamic_cast<TH2 *>((xSys < 0 ? symDelta1down.get() : delta1up)->Clone("delta")));
    }
    hist->Scale(std::abs(xSys));
    return hist;
}

std::unique_ptr<TH1> toyStatPoisson(const TH1 *nominal,
                                    RandomGenerator *randomGenerator)
{
    auto hist = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(nominal->Clone("toys")));
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        hist->SetBinContent(i, static_cast<double>(randomGenerator->generatePoisson(hist->GetBinContent(i))));
    }
    return hist;
}

std::unique_ptr<TH1> toyStatNormal(const TH1 *nominal,
                                   RandomGenerator *randomGenerator)
{
    auto hist = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(nominal->Clone("toys")));
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        hist->SetBinContent(i, nominal->GetBinContent(i) + (randomGenerator->generateNormal() * nominal->GetBinError(i)));
    }
    return hist;
}

std::unique_ptr<TH2> toyStatNormal(const TH2 *nominal,
                                   RandomGenerator *randomGenerator)
{
    auto matrix = std::unique_ptr<TH2>(dynamic_cast<TH2 *>(nominal->Clone("toysMatrix")));
    auto fullReco = std::unique_ptr<TH1>(nominal->ProjectionX("stat_FullReco", 0, 0));
    auto fullTruth = std::unique_ptr<TH1>(nominal->ProjectionY("stat_FullTruth", 0, 0));
    auto matchedReco = std::unique_ptr<TH1>(nominal->ProjectionX("stat_MatchedReco", nominal->GetNbinsY() + 1, nominal->GetNbinsY() + 1));
    matchedReco->Scale(-1.0);
    auto matchedTruth = std::unique_ptr<TH1>(nominal->ProjectionY("stat_MatchedTruth", nominal->GetNbinsX() + 1, nominal->GetNbinsX() + 1));
    matchedTruth->Scale(-1.0);
    auto unmatchedReco = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(matchedReco->Clone("stat_UnmatchedReco")));
    auto unmatchedTruth = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(matchedTruth->Clone("stat_UnmatchedTruth")));
    // Get unmatched reco
    for (int i = 1; i <= nominal->GetNbinsX(); i++) {
        unmatchedReco->SetBinContent(i, fullReco->GetBinContent(i) - matchedReco->GetBinContent(i));
        unmatchedReco->SetBinError(i, std::sqrt((fullReco->GetBinError(i) * fullReco->GetBinError(i)) - (matchedReco->GetBinError(i) * matchedReco->GetBinError(i))));
    }
    // Get unmatched truth
    for (int j = 1; j <= nominal->GetNbinsY(); j++) {
        unmatchedTruth->SetBinContent(j, fullTruth->GetBinContent(j) - matchedTruth->GetBinContent(j));
        unmatchedTruth->SetBinError(j, std::sqrt((fullTruth->GetBinError(j) * fullTruth->GetBinError(j)) - (matchedTruth->GetBinError(j) * matchedTruth->GetBinError(j))));
    }

    // Core of the matrix first
    for (int i = 1; i <= nominal->GetNbinsX(); i++) {
        for (int j = 1; j <= nominal->GetNbinsY(); j++) {
            matrix->SetBinContent(i, j, nominal->GetBinContent(i, j) + (randomGenerator->generateNormal() * nominal->GetBinError(i, j)));
        }
    }

    auto newMatchedReco = std::unique_ptr<TH1>(matrix->ProjectionX("stat_NewMatchedReco", 1, nominal->GetNbinsY()));
    auto newMatchedTruth = std::unique_ptr<TH1>(matrix->ProjectionY("stat_NewMatchedTruth", 1, nominal->GetNbinsX()));
    // Correct underflow and overflow for reco
    for (int i = 1; i <= nominal->GetNbinsX(); i++) {
        matrix->SetBinContent(i, 0, unmatchedReco->GetBinContent(i) + (randomGenerator->generateNormal() * unmatchedReco->GetBinError(i)) + newMatchedReco->GetBinContent(i));
        matrix->SetBinContent(i, nominal->GetNbinsY() + 1, -newMatchedReco->GetBinContent(i));
    }
    // Correct underflow and overflow for truth
    for (int j = 1; j <= nominal->GetNbinsY(); j++) {
        matrix->SetBinContent(0, j, unmatchedTruth->GetBinContent(j) + (randomGenerator->generateNormal() * unmatchedTruth->GetBinError(j)) + newMatchedTruth->GetBinContent(j));
        matrix->SetBinContent(nominal->GetNbinsX() + 1, j, -newMatchedTruth->GetBinContent(j));
    }

    return matrix;
}

std::unique_ptr<TH1> absoluteCorrection(const TH1 *nominal,
                                        const TH1 *delta)
{
    auto hist = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(nominal->Clone("delta")));
    hist->Add(delta);
    return hist;
}

std::unique_ptr<TH2> absoluteCorrection(const TH2 *nominal,
                                        const TH2 *delta)
{
    auto hist = std::unique_ptr<TH2>(dynamic_cast<TH2 *>(nominal->Clone("delta")));
    hist->Add(delta);
    return hist;
}

std::unique_ptr<TH1> relativeCorrection(const TH1 *nominal,
                                        const TH1 *delta,
                                        double scale)
{
    auto hist = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(nominal->Clone("delta")));
    for (int i = 1; i <= nominal->GetNbinsX(); i++) {
        hist->SetBinContent(i, nominal->GetBinContent(i) * (1.0 + scale * delta->GetBinContent(i)));
    }
    return hist;
}

std::unique_ptr<TH2> relativeCorrection(const TH2 *nominal,
                                        const TH2 *delta,
                                        double scale)
{
    auto hist = std::unique_ptr<TH2>(dynamic_cast<TH2 *>(nominal->Clone("delta")));
    for (int i = 0; i <= nominal->GetNbinsX() + 1; i++) {
        for (int j = 0; j <= nominal->GetNbinsY() + 1; j++) {
            hist->SetBinContent(i, j, nominal->GetBinContent(i, j) * (1.0 + scale * delta->GetBinContent(i, j)));
        }
    }
    return hist;
}

std::unique_ptr<TH1> absoluteDelta(const TH1 *nominal,
                                   const TH1 *variation)
{
    auto delta = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(variation->Clone("delta")));
    delta->Add(nominal, -1);
    return delta;
}

std::unique_ptr<TH1> relativeDelta(const TH1 *nominal,
                                   const TH1 *variation,
                                   bool isDelta)
{
    auto delta = isDelta ? std::unique_ptr<TH1>(dynamic_cast<TH1 *>(variation->Clone("delta"))) : absoluteDelta(nominal, variation);
    delta->Divide(nominal);
    return delta;
}

void normalizeResult(TH1 *result,
                     const TH1 *nominal,
                     bool removeLastBin)
{
    if (nominal != nullptr) {
        for (int i = 0; i <= result->GetNbinsX() + 1; i++) {
            const double delta = result->GetBinContent(i) - nominal->GetBinContent(i);
            const double integral = nominal->Integral(1, result->GetNbinsX() - (removeLastBin ? 1 : 0)) + delta;
            result->SetBinContent(i, result->GetBinContent(i) / integral);
        }
    } else {
        result->Scale(1.0 / result->Integral(1, result->GetNbinsX() - (removeLastBin ? 1 : 0)));
    }
}

std::unique_ptr<TH1> symmetrizeResult(const TH1 *nominal,
                                      const TH1 *up,
                                      const TH1 *down)
{
    auto out = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(nominal->Clone("symmetrized")));
    out->Reset();
    for (int i = 1; i <= nominal->GetNbinsX(); i++) {
        const double errUp = up->GetBinContent(i) - nominal->GetBinContent(i);
        const double errDown = down->GetBinContent(i) - nominal->GetBinContent(i);

        // symmetrization:
        double errOut = errUp;
        if (errUp * errDown < 0) {
            // 1. if up/down variations different signs,
            // renormalize the amplitude to the maximum of up/down amplitude
            if (std::abs(errUp) < std::abs(errDown)) {
                errOut *= std::abs(errDown) / std::abs(errUp);
            }
        } else if (errUp * errDown > 0 || errUp == 0. || errDown == 0.) {
            // 2. if up/down variations same signs or one of them is zero,
            // renormalize the amplitude to the maximum of up/down amplitude
            // and adjust the signs of the variations
            if (std::abs(errUp) < std::abs(errDown)) {
                errOut = -1 * errDown;
            }
        }
        out->SetBinContent(i, errOut + nominal->GetBinContent(i));
        out->SetBinError(i, 0);
    }

    return out;
}

void standardDeviation(const TH2 *hist,
                       TH1 *output)
{
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        output->SetBinContent(i, hist->ProjectionY("_stddev_px", i, i)->GetStdDev(1));
    }
}

std::unique_ptr<TH1> quantile(const TH2 *hist,
                              double x)
{
    return std::unique_ptr<TH1>(hist->QuantilesX(x));
}

std::tuple<double, int, double> chi2(const TH2 *covarianceMatrix,
                                     const TH1 *unfoldedFinal,
                                     const TH1 *prediction,
                                     bool normalized)
{
    const int nBins = normalized ? unfoldedFinal->GetNbinsX() - 1 : unfoldedFinal->GetNbinsX();

    std::unique_ptr<TH2> covarianceMatrixInverted = invertMatrix(covarianceMatrix, normalized);
    double value{};
    for (int i = 1; i <= nBins; i++) {
        for (int j = 1; j <= nBins; j++) {
            value += (prediction->GetBinContent(i) - unfoldedFinal->GetBinContent(i) * unfoldedFinal->GetBinWidth(i))
                     * (prediction->GetBinContent(j) - unfoldedFinal->GetBinContent(j) * unfoldedFinal->GetBinWidth(j))
                     * covarianceMatrixInverted->GetBinContent(i, j);
        }
    }
    return {value, nBins, ROOT::Math::chisquared_cdf_c(value, nBins)};
}

std::unique_ptr<TH2> covarianceMatrix(const TH1 *nominal,
                                      const TH1 *variation)
{
    auto cov = std::make_unique<TH2D>("covarianceMatrix", "", nominal->GetNbinsX(), 0, nominal->GetNbinsX(), nominal->GetNbinsX(), 0, nominal->GetNbinsX());
    if (variation == nullptr) {
        return cov;
    }

    std::unique_ptr<TH1> delta = absoluteDelta(nominal, variation);
    for (int i = 1; i <= nominal->GetNbinsX(); i++) {
        for (int j = 1; j <= nominal->GetNbinsX(); j++) {
            cov->SetBinContent(i, j, delta->GetBinContent(i) * delta->GetBinContent(j));
        }
    }

    return cov;
}

std::unique_ptr<TH2> correlationMatrix(const TH2 *covariance)
{
    auto out = std::unique_ptr<TH2>(dynamic_cast<TH2D *>(covariance->Clone()));
    for (int i = 1; i <= covariance->GetNbinsX(); i++) {
        for (int j = 1; j <= covariance->GetNbinsY(); j++) {
            const double cov_ii = covariance->GetBinContent(i, i);
            const double cov_jj = covariance->GetBinContent(j, j);
            const double cov_ij = covariance->GetBinContent(i, j);
            double corr_ij = 0;
            if (cov_ii != 0 && cov_jj != 0) {
                corr_ij = cov_ij / std::sqrt(cov_ii * cov_jj);
            }
            out->SetBinContent(i, j, corr_ij);
        }
    }
    return out;
}

std::unique_ptr<TH2> invertMatrix(const TH2 *hist,
                                  bool normalized)
{
    const int nBinsX = normalized ? hist->GetNbinsX() - 1 : hist->GetNbinsX();
    const int nBinsY = normalized ? hist->GetNbinsY() - 1 : hist->GetNbinsY();

    if (nBinsX != nBinsY) {
        std::cerr << "Non-square matrix, cannot invert!\n";
        throw RuntimeError("", InternalError::UndefinedBehaviour);
    }

    auto inverseHist = std::make_unique<TH2D>("Inverse", "Inverse", nBinsX, 0, nBinsX, nBinsY, 0, nBinsY);
    TMatrixD matrix(nBinsX, nBinsY);
    for (int i = 0; i < nBinsX; i++) {
        for (int j = 0; j < nBinsY; j++) {
            matrix(i, j) = hist->GetBinContent(i + 1, j + 1);
        }
    }

    TDecompSVD svd(matrix);
    bool ok{};
    TMatrixD inverseMatrix = svd.Invert(ok);

    for (int i = 0; i < nBinsX; i++) {
        for (int j = 0; j < nBinsY; j++) {
            inverseHist->SetBinContent(i + 1, j + 1, inverseMatrix(i, j));
        }
    }

    // Closure
    for (int i = 1; i <= inverseHist->GetNbinsX(); i++) {
        for (int j = 1; j <= inverseHist->GetNbinsY(); j++) {
            double prod_ij{};
            for (int k = 1; k <= inverseHist->GetNbinsY(); k++) {
                prod_ij += hist->GetBinContent(i, k) * inverseHist->GetBinContent(k, j);
            }

            bool error{};
            if (i == j) {
                if (std::abs(prod_ij - 1.0) > EpsilonComparison) {
                    std::cerr << "Warning: non-closure of diagonal element in matrix inversion " << std::abs(prod_ij) << " (should be 1)\n";
                    error = true;
                }
            } else {
                if (std::abs(prod_ij) > EpsilonComparison) {
                    std::cerr << "Warning: non-closure of off-diagonal element in matrix inversion " << std::abs(prod_ij) << " (should be 0)\n";
                    error = true;
                }
            }

            if (error) {
                for (int k = 1; k <= inverseHist->GetNbinsX(); k++) {
                    for (int l = 1; l <= inverseHist->GetNbinsY(); l++) {
                        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        std::cout << std::setw(10) << hist->GetBinContent(k, l);
                        if (k != inverseHist->GetNbinsY()) {
                            std::cout << " ";
                        }
                    }
                    std::cout << "             ";
                    for (int l = 1; l <= inverseHist->GetNbinsY(); l++) {
                        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        std::cout << std::setw(10) << inverseHist->GetBinContent(k, l);
                        if (k != inverseHist->GetNbinsY()) {
                            std::cout << " ";
                        } else {
                            std::cout << '\n';
                        }
                    }
                }
            }
        }
    }

    return inverseHist;
}

std::unique_ptr<TH1> acceptance(const TH2 *migrationMatrix)
{
    auto fullReco = std::unique_ptr<TH1>(migrationMatrix->ProjectionX("MM_FullReco", 0, 0));
    auto acceptance = std::unique_ptr<TH1>(migrationMatrix->ProjectionX("MM_Acceptance", migrationMatrix->GetNbinsY() + 1, migrationMatrix->GetNbinsY() + 1));
    acceptance->Divide(acceptance.get(), fullReco.get(), -1);
    return acceptance;
}

void acceptanceCorrection(TNAnalysis::Unfolding::AcceptanceMode mode,
                          const TH2 *migrationMatrix,
                          TH1 *hist)
{
    if (mode == TNAnalysis::Unfolding::AcceptanceDisabled) {
        return;
    }

    auto fullReco = std::unique_ptr<TH1>(migrationMatrix->ProjectionX("TUnfold_FullReco", 0, 0));
    if (mode == TNAnalysis::Unfolding::AcceptanceSubtractionWithScaling || mode == TNAnalysis::Unfolding::AcceptanceSubtraction) {
        auto matchedRecoInverse = std::unique_ptr<TH1>(migrationMatrix->ProjectionX("TUnfold_MatchedRecoInverse", migrationMatrix->GetNbinsY() + 1, migrationMatrix->GetNbinsY() + 1));
        auto correction = std::unique_ptr<TH1>(migrationMatrix->ProjectionX("TUnfold_AcceptanceCorrection", 0, 0));
        correction->Add(matchedRecoInverse.get());
        if (mode == TNAnalysis::Unfolding::AcceptanceSubtractionWithScaling) {
            hist->Add(correction.get(), -hist->Integral() / fullReco->Integral());
        } else if (mode == TNAnalysis::Unfolding::AcceptanceSubtraction) {
            hist->Add(correction.get(), -1);
        }
    } else if (mode == TNAnalysis::Unfolding::AcceptanceMultiplication) {
        auto correction = std::unique_ptr<TH1>(migrationMatrix->ProjectionX("TUnfold_AcceptanceCorrection", migrationMatrix->GetNbinsY() + 1, migrationMatrix->GetNbinsY() + 1));
        correction->Divide(correction.get(), fullReco.get(), -1);
        hist->Multiply(correction.get());
    }
}

std::unique_ptr<TH1> efficiency(const TH2 *migrationMatrix)
{
    auto fullTruth = std::unique_ptr<TH1>(migrationMatrix->ProjectionY("MM_FullTruth", 0, 0));
    auto efficiency = std::unique_ptr<TH1>(migrationMatrix->ProjectionY("MM_Efficiency", migrationMatrix->GetNbinsX() + 1, migrationMatrix->GetNbinsX() + 1));
    efficiency->Divide(efficiency.get(), fullTruth.get(), -1);
    return efficiency;
}

std::unique_ptr<TH2> normalizedMigrationMatrix(const TH2 *migrationMatrix,
                                               bool equidistant)
{
    auto matrix = std::unique_ptr<TH2>(dynamic_cast<TH2 *>(migrationMatrix->Clone("Normalized_MigrationMatrix")));
    auto matchedTruth = std::unique_ptr<TH1>(migrationMatrix->ProjectionY("MM_MatchedTruth", migrationMatrix->GetNbinsX() + 1, migrationMatrix->GetNbinsX() + 1));
    matchedTruth->Scale(-1.0);

    // remove special bins
    Histograms::H2D::clearUnderOverflow(matrix.get());

    // scale
    for (int i = 1; i <= matrix->GetNbinsX(); ++i) {
        for (int j = 1; j <= matrix->GetNbinsY(); ++j) {
            matrix->SetBinContent(i, j, matrix->GetBinContent(i, j) / matchedTruth->GetBinContent(j));
        }
    }

    // equidistant binning
    if (equidistant) {
        auto matrixEquidistant = std::make_unique<TH2D>("Equidistant_MigrationMatric", "", matrix->GetNbinsX(), 0, matrix->GetNbinsX(), matrix->GetNbinsY(), 0, matrix->GetNbinsY());
        for (int i = 1; i <= matrix->GetNbinsX(); ++i) {
            for (int j = 1; j <= matrix->GetNbinsY(); ++j) {
                matrixEquidistant->SetBinContent(i, j, matrix->GetBinContent(i, j));
            }
        }
        return matrixEquidistant;
    }

    return matrix;
}

std::unique_ptr<TH1> fold(const TH1 *truth,
                          const TH2 *migrationMatrix)
{
    const std::unique_ptr<TH2> matrix = normalizedMigrationMatrix(migrationMatrix);
    const std::unique_ptr<TH1> acceptanceHist = acceptance(migrationMatrix);
    const std::unique_ptr<TH1> efficiencyHist = efficiency(migrationMatrix);

    // do the actual folding
    auto truthAfterEff = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(truth->Clone("Fold_TruthAfterEfff")));
    truthAfterEff->Multiply(efficiencyHist.get());
    auto result = std::unique_ptr<TH1>(migrationMatrix->ProjectionX("Fold_Result", 0, 0));
    result->Reset();
    for (int i = 1; i <= matrix->GetNbinsX(); ++i) {
        double sum{};
        for (int j = 1; j <= matrix->GetNbinsY(); ++j) {
            sum += matrix->GetBinContent(i, j) * truthAfterEff->GetBinContent(j);
        }
        result->SetBinContent(i, sum);
    }

    result->Divide(acceptanceHist.get());

    return result;
}

std::unique_ptr<TH1> unfold(const UnfoldingConfig *config,
                            const TH1 *data,
                            const TH1 *background,
                            const TH2 *migrationMatrix,
                            double *param,
                            bool pseudoData,
                            bool verbose)
{
#ifdef WITH_ROOUNFOLD
    (void)pseudoData;
#endif

    switch (config->type()) {
#ifdef WITH_ROOUNFOLD
    case RooUnfoldWithTUnfold:
        return unfoldRooUnfoldTUnfold(config, data, background, migrationMatrix, param, verbose);
    case RooUnfoldWithIBU:
        return unfoldRooUnfoldIBU(config, data, background, migrationMatrix, verbose);
#else
    case TUnfoldStandalone:
        return unfoldTUnfoldStandalone(config, data, background, migrationMatrix, param, pseudoData, verbose);
#endif
    }

    return {};
}

std::unique_ptr<TH1> unfoldWithInversion(const UnfoldingConfig *config,
                                         const TH1 *data,
                                         const TH1 *background,
                                         const TH2 *migrationMatrix,
                                         bool verbose)
{
    if (verbose) {
        std::cout << "    Running Unfolding using matrix inversion!\n";
    }

    auto hist = backgroundSubtraction(data, background);
    // for TUnfold we need to do the acceptance correction ourselves
    acceptanceCorrection(config->acceptanceMode(), migrationMatrix, hist.get());

    // normalize the migration matrix
    const std::unique_ptr<TH2> matrix = normalizedMigrationMatrix(migrationMatrix);

    // invert the matrix
    std::unique_ptr<TH2> matrixInverted = invertMatrix(matrix.get(), false);

    // unfold and scale with efficiency
    auto result = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(hist->Clone("Unfolded")));
    result->Reset();
    for (int i = 1; i <= matrixInverted->GetNbinsX(); ++i) {
        double sum{};
        for (int j = 1; j <= matrixInverted->GetNbinsY(); ++j) {
            sum += matrixInverted->GetBinContent(i, j) * hist->GetBinContent(j);
        }
        result->SetBinContent(i, sum);
    }
    const std::unique_ptr<TH1> efficiencyHist = efficiency(migrationMatrix);
    result->Divide(efficiencyHist.get());
    result->Scale(LuminosityInverse);
    return result;
}

#ifndef WITH_ROOUNFOLD
std::unique_ptr<TH1> unfoldTUnfoldStandalone(const UnfoldingConfig *config,
                                             const TH1 *data,
                                             const TH1 *background,
                                             const TH2 *migrationMatrix,
                                             double *tau,
                                             bool pseudoData,
                                             bool verbose)
{
    if (verbose) {
        std::cout << "    Running Unfolding using standalone TUnfold!\n";
    }

    auto hist = backgroundSubtraction(data, background);
    // for TUnfold we need to do the acceptance correction ourselves
    acceptanceCorrection(config->acceptanceMode(), migrationMatrix, hist.get());

    // remove incorrect measurement underflow/overflow bins
    auto matrix = std::unique_ptr<TH2>(dynamic_cast<TH2 *>(migrationMatrix->Clone("TUnfold_MigrationMatrix")));
    for (int i = 1; i <= matrix->GetNbinsX(); ++i) {
        matrix->SetBinContent(i, 0, 0.);
        matrix->SetBinContent(i, matrix->GetNbinsY() + 1, 0.);
    }

    auto unfold = std::make_unique<TUnfoldDensity>(matrix.get(), TUnfold::kHistMapOutputVert, TUnfoldRegMode, TUnfoldConstraint);
    unfold->SetInput(hist.get(), pseudoData ? 0.0 : 1.0);

    if (tau == nullptr || *tau == 0.) {
        const int nScan{30};
        const double tauMin{};
        const double tauMax{};
        TSpline *logTauX{};
        TSpline *logTauY{};
        TGraph *lCurve{};

        const int bestIteration = unfold->ScanLcurve(nScan, tauMin, tauMax, &lCurve, &logTauX, &logTauY);
        const double bestTau = unfold->GetTau();
        if (verbose) {
            std::cout << "    Finished unfolding with best iteration " << bestIteration << " and tau: " << bestTau << '\n';
        }
        if (tau != nullptr) {
            *tau = bestTau;
        }
    } else {
        unfold->DoUnfold(*tau);
        if (verbose) {
            std::cout << "    Finished unfolding with fixed tau: " << *tau << '\n';
        }
    }

    auto output = std::unique_ptr<TH1>(unfold->GetOutput("unfolded"));
    output->Scale(LuminosityInverse);
    return output;
}
#endif

#ifdef WITH_ROOUNFOLD
std::unique_ptr<TH1> unfoldRooUnfoldTUnfold(const UnfoldingConfig *config,
                                            const TH1 *data,
                                            const TH1 *background,
                                            const TH2 *migrationMatrix,
                                            double *tau,
                                            bool verbose)
{
    if (verbose) {
        std::cout << "    Running Unfolding with RooUnfold (TUnfold backend)!\n";
    }

    auto hist = backgroundSubtraction(data, background);
    // for TUnfold we need to do the acceptance correction ourselves
    acceptanceCorrection(config->acceptanceMode(), migrationMatrix, hist.get());

    // remove incorrect measurement underflow/overflow bins
    auto matrix = std::unique_ptr<TH2>(dynamic_cast<TH2 *>(migrationMatrix->Clone("TUnfold_MigrationMatrix")));
    for (int i = 1; i <= matrix->GetNbinsX(); ++i) {
        matrix->SetBinContent(i, 0, 0.);
        matrix->SetBinContent(i, matrix->GetNbinsY() + 1, 0.);
    }

    const std::unique_ptr<RooUnfoldResponse> response = createRooUnfoldResponse(migrationMatrix);
    std::unique_ptr<RooUnfoldTUnfold> unfold = std::make_unique<RooUnfoldTUnfold>(response.get(), hist.get(), TUnfoldRegMode);
    TH1 *unfolded{};
    if (tau == nullptr || *tau == 0.) {
        unfolded = unfold->Hunfold();
        const double bestTau = unfold->GetTau();
        if (verbose) {
            std::cout << "    Finished unfolding with tau: " << bestTau << '\n';
        }
        if (tau != nullptr) {
            *tau = bestTau;
        }
    } else {
        unfold->FixTau(*tau);
        unfolded = unfold->Hunfold();
        if (verbose) {
            std::cout << "    Finished unfolding with fixed tau: " << *tau << '\n';
        }
    }

    auto output = std::unique_ptr<TH1>(unfolded);
    output->Scale(LuminosityInverse);
    return output;
}

std::unique_ptr<TH1> unfoldRooUnfoldIBU(const UnfoldingConfig *config,
                                        const TH1 *data,
                                        const TH1 *background,
                                        const TH2 *migrationMatrix,
                                        bool verbose)
{
    if (verbose) {
        std::cout << "    Running Unfolding with RooUnfold (IBU backend)!\n";
    }

    auto hist = backgroundSubtraction(data, background);
    acceptanceCorrection(config->acceptanceMode(), migrationMatrix, hist.get());

    const std::unique_ptr<RooUnfoldResponse> response = createRooUnfoldResponse(migrationMatrix);
    auto unfold = std::make_unique<RooUnfoldBayes>(response.get(), hist.get(), IBU_NIterations);
    if (!verbose) {
        unfold->SetVerbose(0);
    }
    auto output = std::unique_ptr<TH1>(unfold->Hunfold());
    output->Scale(LuminosityInverse);
    return output;
}
#endif

} // namespace TNAnalysis::Unfolding
