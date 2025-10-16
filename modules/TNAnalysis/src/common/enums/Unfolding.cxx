#include "common/enums/Unfolding.h"

#include "common/Constants.h"
#include "common/Quantity.h"
#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"

#include <string>

namespace TNAnalysis::Unfolding
{

Type typeToEnum(const std::string &type)
{
#ifdef WITH_ROOUNFOLD
    if (type == "RooUnfoldWithTUnfold") {
        return Type::RooUnfoldWithTUnfold;
    }
    if (type == "RooUnfoldWithIBU") {
        return Type::RooUnfoldWithIBU;
    }
#else
    if (type == "TUnfoldStandalone") {
        return Type::TUnfoldStandalone;
    }
#endif
    throw RuntimeError("Unfolding: unknown type " + type, ConfigError::GenericConfigurationError);
}

std::string typeToString(Type type)
{
    switch (type) {
#ifdef WITH_ROOUNFOLD
    case Type::RooUnfoldWithTUnfold:
        return "RooUnfoldWithTUnfold";
    case Type::RooUnfoldWithIBU:
        return "RooUnfoldWithIBU";
#else
    case Type::TUnfoldStandalone:
        return "TUnfoldStandalone";
#endif
    }
    throw RuntimeError("Unfolding: unknown type", ConfigError::GenericConfigurationError);
}

std::string errorTypeToString(ErrorType type)
{
    switch (type) {
    case Direct:
        return "direct";
    case DirectEnvelope:
        return "direct (envelope)";
    case Quantile:
        return "toys quantile";
    case QuantileNominal:
        return "toys quantile (to nominal)";
    case Covariance:
        return "toys covariance";
    }
    throw RuntimeError("Unfolding: unknown type", ConfigError::GenericConfigurationError);
}

std::string variableName(Variable variable,
                         Quantity::Type quantity,
                         const std::string &suffix)
{
    std::string name;
    switch (variable) {
    case Data:
        name = "data";
        break;
    case MigrationMatrix:
        name = "migration_matrix";
        break;
    case AbsDeltaMigrationMatrix:
        name = "delta_migration_matrix";
        break;
    case RelDeltaMigrationMatrix:
        name = "reldelta_migration_matrix";
        break;
    case PseudoData:
        name = "pseudodata";
        break;
    case FoldedPseudoData:
        name = "folded_pseudodata";
        break;
    case AbsDeltaPseudoData:
        name = "delta_pseudodata";
        break;
    case RelDeltaPseudoData:
        name = "reldelta_pseudodata";
        break;
    case Background:
        name = "background";
        break;
    case AbsDeltaBackground:
        name = "delta_background";
        break;
    case RelDeltaBackground:
        name = "reldelta_background";
        break;
    case Signal:
        name = "signal";
        break;
    case FoldedSignal:
        name = "folded_signal";
        break;
    }

    return name + "_" + Quantity::name(quantity, suffix);
}

std::string histogramName(const std::string &systematics,
                          Variable variable,
                          Quantity::Type quantity,
                          const std::string &suffix)
{
    return systematics + "/" + variableName(variable, quantity, suffix);
}

std::string unfoldedName(Quantity::Type quantity,
                         ErrorType error,
                         HistogramType histType,
                         const std::string &suffix,
                         const std::string &overrideBaseName)
{
    std::string errorString;
    switch (error) {
    case Direct:
        errorString = "direct";
        break;
    case DirectEnvelope:
        errorString = "direct_envelope";
        break;
    case Quantile:
        errorString = "quantile";
        break;
    case QuantileNominal:
        errorString = "quantile_to_nominal";
        break;
    case Covariance:
        errorString = "covariance";
        break;
    }

    std::string name = !overrideBaseName.empty() ? overrideBaseName : "unfolding";
    if (histType == DistributionPseudoData) {
        name.append("_pseudoData");
    } else if (histType == Uncertainty) {
        name.append("_error");
    } else if (histType == CorrelationMatrix) {
        name.append("_correlation_matrix");
    } else if (histType == CovarianceMatrix) {
        name.append("_covariance_matrix");
    } else if (histType == ToyMatrix) {
        name.append("_toy_matrix");
    }
    name.append("_").append(Quantity::name(quantity)).append("_");
    if (suffix == Systematics::TreeNominal) {
        name.append(suffix);
        return name;
    }
    name.append(errorString).append("_").append(suffix);
    return name;
}

std::string sysModeToString(SysMode mode)
{
    switch (mode) {
    case SysMode::OptionA:
        return "OptionA";
    case SysMode::OptionB:
        return "OptionB";
    }

    throw RuntimeError("Unfolding: unknown systematics mode", ConfigError::GenericConfigurationError);
}

std::string theoryModeToString(TheoryMode mode)
{
    switch (mode) {
    case TheoryMode::TheoryDirect:
        return "";
    case TheoryMode::TheoryWithFoldingData:
        return "withFolding";
    case TheoryMode::TheoryWithFoldingPseudoData:
        return "withFoldingPseudoData";
    case TheoryMode::TheoryNonClosureDirect:
        return "nonClosure";
    case TheoryMode::TheoryNonClosureAlternative:
        return "nonClosureAlternative";
    }

    throw RuntimeError("Unfolding: unknown theory mode", ConfigError::GenericConfigurationError);
}

std::string acceptanceModeToString(AcceptanceMode mode)
{
    switch (mode) {
    case AcceptanceMode::AcceptanceMultiplication:
        return "";
    case AcceptanceMode::AcceptanceSubtraction:
        return "accSub";
    case AcceptanceMode::AcceptanceSubtractionWithScaling:
        return "accSubScale";
    case AcceptanceMode::AcceptanceDisabled:
        return "accDisabled";
    }

    throw RuntimeError("Unfolding: acceptance theory mode", ConfigError::GenericConfigurationError);
}

} // namespace TNAnalysis::Unfolding
