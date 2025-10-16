#ifndef TN_ENUMS_UNFOLDING_
#define TN_ENUMS_UNFOLDING_

#include "common/Quantity.h"

#include <cstdint>
#include <string>

namespace TNAnalysis::Unfolding
{

enum Type : uint8_t {
#ifdef WITH_ROOUNFOLD
    RooUnfoldWithTUnfold = 2,
    RooUnfoldWithIBU = 3,
#else
    TUnfoldStandalone = 1,
#endif
};

Type typeToEnum(const std::string &type);
std::string typeToString(Type type);

enum Variable : uint8_t {
    Data,
    MigrationMatrix,
    AbsDeltaMigrationMatrix,
    RelDeltaMigrationMatrix,
    PseudoData,
    FoldedPseudoData,
    AbsDeltaPseudoData,
    RelDeltaPseudoData,
    Background,
    AbsDeltaBackground,
    RelDeltaBackground,
    Signal,
    FoldedSignal,
};

enum ErrorType : uint8_t {
    Direct,
    DirectEnvelope,
    Quantile,
    QuantileNominal,
    Covariance,
};

enum HistogramType : uint8_t {
    Distribution,
    DistributionPseudoData,
    Uncertainty,
    CovarianceMatrix,
    CorrelationMatrix,
    ToyMatrix,
};

std::string errorTypeToString(ErrorType type);

std::string variableName(Variable variable,
                         Quantity::Type quantity,
                         const std::string &suffix = "");
std::string histogramName(const std::string &systematics,
                          Variable variable,
                          Quantity::Type quantity,
                          const std::string &suffix = "");
std::string unfoldedName(Quantity::Type quantity,
                         ErrorType error,
                         HistogramType histType,
                         const std::string &suffix,
                         const std::string &overrideBaseName = "");

enum SysMode : uint8_t {
    OptionA,
    OptionB,
};

std::string sysModeToString(SysMode mode);

enum TheoryMode : uint8_t {
    TheoryDirect,
    TheoryWithFoldingData,
    TheoryWithFoldingPseudoData,
    TheoryNonClosureDirect,
    TheoryNonClosureAlternative,
};

std::string theoryModeToString(TheoryMode mode);

enum AcceptanceMode : uint8_t {
    AcceptanceMultiplication,
    AcceptanceSubtraction,
    AcceptanceSubtractionWithScaling,
    AcceptanceDisabled,
};

std::string acceptanceModeToString(AcceptanceMode mode);

enum BreakdownMode : uint8_t {
    FullOnly,
    BreakdownStackDRDS,
    BreakdownStackTheory,
};

enum PlotMode : uint8_t {
    MarkerMode,
    LineMode,
    LineWithMarkerMode,
};

} // namespace TNAnalysis::Unfolding

#endif // TN_ENUMS_UNFOLDING_
