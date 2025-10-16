#ifndef TN_UNFOLDING_
#define TN_UNFOLDING_

#include "common/enums/Unfolding.h"

#include <TH1.h>
#include <TH2.h>

#include <memory>
#include <tuple>

namespace TNAnalysis
{
class RandomGenerator;
class UnfoldingConfig;
} // namespace TNAnalysis

namespace TNAnalysis::Unfolding
{

struct NominalData {
    std::unique_ptr<TH1> data;
    std::unique_ptr<TH1> pseudoData;
    std::unique_ptr<TH1> background;
    std::unique_ptr<TH2> migrationMatrix;
    std::unique_ptr<TH1> truth;
    std::unique_ptr<TH1> reco;
    std::unique_ptr<TH1> recoMatched;
};

struct SysData {
    std::unique_ptr<TH1> pseudoData1up;
    std::unique_ptr<TH1> pseudoData1down;
    std::unique_ptr<TH1> background1up;
    std::unique_ptr<TH1> background1down;
    std::unique_ptr<TH2> migrationMatrix1up;
    std::unique_ptr<TH2> migrationMatrix1down;
    std::unique_ptr<TH1> truth1up;
    std::unique_ptr<TH1> truth1down;
    std::unique_ptr<TH1> reco1up;
    std::unique_ptr<TH1> recoMatched1up;
    std::unique_ptr<TH1> reco1down;
    std::unique_ptr<TH1> recoMatched1down;
    std::unique_ptr<TH1> deltaPseudoData1up;
    std::unique_ptr<TH1> deltaPseudoData1down;
    std::unique_ptr<TH1> deltaBackground1up;
    std::unique_ptr<TH1> deltaBackground1down;
    std::unique_ptr<TH2> deltaMigrationMatrix1up;
    std::unique_ptr<TH2> deltaMigrationMatrix1down;
    std::unique_ptr<TH1> relativeDeltaPseudoData1up;
    std::unique_ptr<TH1> relativeDeltaPseudoData1down;
    std::unique_ptr<TH1> relativeDeltaBackground1up;
    std::unique_ptr<TH1> relativeDeltaBackground1down;
    std::unique_ptr<TH2> relativeDeltaMigrationMatrix1up;
    std::unique_ptr<TH2> relativeDeltaMigrationMatrix1down;
};

void setupLogging();

std::unique_ptr<TH1> toyDelta(const TH1 *delta1up,
                              const TH1 *delta1down,
                              double xSys);
std::unique_ptr<TH2> toyDelta(const TH2 *delta1up,
                              const TH2 *delta1down,
                              double xSys);
std::unique_ptr<TH1> toyStatPoisson(const TH1 *nominal,
                                    RandomGenerator *randomGenerator);
std::unique_ptr<TH1> toyStatNormal(const TH1 *nominal,
                                   RandomGenerator *randomGenerator);
std::unique_ptr<TH2> toyStatNormal(const TH2 *nominal,
                                   RandomGenerator *randomGenerator);
std::unique_ptr<TH1> absoluteCorrection(const TH1 *nominal,
                                        const TH1 *delta);
std::unique_ptr<TH2> absoluteCorrection(const TH2 *nominal,
                                        const TH2 *delta);
std::unique_ptr<TH1> relativeCorrection(const TH1 *nominal,
                                        const TH1 *delta,
                                        double scale);
std::unique_ptr<TH2> relativeCorrection(const TH2 *nominal,
                                        const TH2 *delta,
                                        double scale);
std::unique_ptr<TH1> absoluteDelta(const TH1 *nominal,
                                   const TH1 *variation);
std::unique_ptr<TH1> relativeDelta(const TH1 *nominal,
                                   const TH1 *variation,
                                   bool isDelta);
void normalizeResult(TH1 *result,
                     const TH1 *nominal = nullptr,
                     bool removeLastBin = true);
std::unique_ptr<TH1> symmetrizeResult(const TH1 *nominal,
                                      const TH1 *up,
                                      const TH1 *down);

void standardDeviation(const TH2 *hist,
                       TH1 *output);

std::unique_ptr<TH1> quantile(const TH2 *hist,
                              double x);

std::tuple<double, int, double> chi2(const TH2 *covarianceMatrix,
                                     const TH1 *unfoldedFinal,
                                     const TH1 *prediction,
                                     bool normalized = false);

std::unique_ptr<TH2> covarianceMatrix(const TH1 *nominal,
                                      const TH1 *variation);
std::unique_ptr<TH2> correlationMatrix(const TH2 *covariance);
std::unique_ptr<TH2> invertMatrix(const TH2 *hist,
                                  bool normalized = false);

std::unique_ptr<TH1> acceptance(const TH2 *migrationMatrix);
void acceptanceCorrection(AcceptanceMode mode,
                          const TH2 *migrationMatrix,
                          TH1 *hist);
std::unique_ptr<TH1> efficiency(const TH2 *migrationMatrix);
std::unique_ptr<TH2> normalizedMigrationMatrix(const TH2 *migrationMatrix,
                                               bool equidistant = false);

std::unique_ptr<TH1> fold(const TH1 *truth,
                          const TH2 *migrationMatrix);

std::unique_ptr<TH1> unfold(const UnfoldingConfig *config,
                            const TH1 *data,
                            const TH1 *background,
                            const TH2 *migrationMatrix,
                            double *param,
                            bool pseudoData = false,
                            bool verbose = false);

std::unique_ptr<TH1> unfoldWithInversion(const UnfoldingConfig *config,
                                         const TH1 *data,
                                         const TH1 *background,
                                         const TH2 *migrationMatrix,
                                         bool verbose = false);

#ifndef WITH_ROOUNFOLD
std::unique_ptr<TH1> unfoldTUnfoldStandalone(const UnfoldingConfig *config,
                                             const TH1 *data,
                                             const TH1 *background,
                                             const TH2 *migrationMatrix,
                                             double *tau,
                                             bool pseudoData,
                                             bool verbose);
#endif

#ifdef WITH_ROOUNFOLD
std::unique_ptr<TH1> unfoldRooUnfoldTUnfold(const UnfoldingConfig *config,
                                            const TH1 *data,
                                            const TH1 *background,
                                            const TH2 *migrationMatrix,
                                            double *tau,
                                            bool verbose);
std::unique_ptr<TH1> unfoldRooUnfoldIBU(const UnfoldingConfig *config,
                                        const TH1 *data,
                                        const TH1 *background,
                                        const TH2 *migrationMatrix,
                                        bool verbose);
#endif

} // namespace TNAnalysis::Unfolding

#endif // TN_UNFOLDING_
