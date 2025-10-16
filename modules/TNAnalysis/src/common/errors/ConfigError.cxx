#include "common/errors/ConfigError.h"

#include "common/errors/Utils.h"

#include <string>
#include <system_error>

namespace
{ // anonymous namespace

struct ConfigErrorCategory : std::error_category {
    [[nodiscard]] const char *name() const noexcept override;
    [[nodiscard]] std::string message(int ev) const override;
    [[nodiscard]] std::error_condition default_error_condition(int ev) const noexcept override;
};

const char *ConfigErrorCategory::name() const noexcept
{
    return "config";
}

std::string ConfigErrorCategory::message(int ev) const
{
    using TNAnalysis::ConfigError;

    switch (static_cast<ConfigError>(ev)) {

    case ConfigError::GenericConfigurationError:
        return "Configuration implementation error";

    case ConfigError::ConfigurationLoadError:
        return "Configuration load error";

    case ConfigError::UnknownQuantity:
        return "Unknown or unhandled quantity";

    case ConfigError::NoSamplesConfigured:
        return "No samples configured";

    case ConfigError::NoHistogramsConfigured:
        return "No histograms configured";

    case ConfigError::UnknownSystematics:
        return "Unknown systematics";

    case ConfigError::IncorrectSystematicsFakeFactors:
        return "Data can only be run with FakeFactors systematics";

    case ConfigError::IncorrectSystematicsFakeFactorsMissing:
        return "Fake-factors need to be defined with FakeFactors systematics";

    case ConfigError::IncorrectSystematicsTheory:
        return "Systematics is not theory systematics";

    case ConfigError::IncorrectLeptonChannelSingleLepton:
        return "Lepton channel type should be configured to single electron or single muon";

    case ConfigError::IncorrectLeptonChannelDiElectron:
        return "Lepton channel type should be configured to dielectron";

    case ConfigError::ExportIdMissing:
        return "Job exportId needs to be set";

    case ConfigError::UnknownPlotMode:
        return "Unknown plot mode";

    case ConfigError::HistogramBinningMismatch:
        return "Histogram binning mismatch";

    case ConfigError::OnlyOneAlternativeBaseAllowed:
        return "Only one sample can have alternatives";

    case ConfigError::MetadataMissing:
        return "Missing metadata";

    case ConfigError::XSectionMissing:
        return "Missing x-section(s)";

    case ConfigError::WorkingPointMisconfiguration:
        return "Working point misconfiguration";

    case ConfigError::ORSelectionMisconfiguration:
        return "Misconfiguration of overlap removal selection";

    case ConfigError::MLConfigurationError:
        return "ML configuration error";
    }

    // LCOV_EXCL_START
    return "Unrecognized error";
    // LCOV_EXCL_STOP
}

std::error_condition ConfigErrorCategory::default_error_condition(int ev) const noexcept
{
    using TNAnalysis::ConfigError;
    using TNAnalysis::ErrorSource;

    switch (static_cast<ConfigError>(ev)) {

    case ConfigError::UnknownQuantity:
    case ConfigError::NoSamplesConfigured:
    case ConfigError::NoHistogramsConfigured:
    case ConfigError::UnknownSystematics:
    case ConfigError::IncorrectSystematicsFakeFactors:
    case ConfigError::IncorrectSystematicsFakeFactorsMissing:
    case ConfigError::IncorrectSystematicsTheory:
    case ConfigError::IncorrectLeptonChannelSingleLepton:
    case ConfigError::IncorrectLeptonChannelDiElectron:
    case ConfigError::ExportIdMissing:
    case ConfigError::UnknownPlotMode:
    case ConfigError::HistogramBinningMismatch:
    case ConfigError::OnlyOneAlternativeBaseAllowed:
        return ErrorSource::BadUserInput;

    case ConfigError::MetadataMissing:
    case ConfigError::XSectionMissing:
    case ConfigError::WorkingPointMisconfiguration:
    case ConfigError::ORSelectionMisconfiguration:
        return ErrorSource::BadPhysiscsInput;

    case ConfigError::GenericConfigurationError:
    case ConfigError::MLConfigurationError:
    case ConfigError::ConfigurationLoadError:
        return ErrorSource::SystemError;
    }

    // LCOV_EXCL_START
    return {};
    // LCOV_EXCL_STOP
}

const ConfigErrorCategory theConfigErrorCategory{};

} // anonymous namespace

std::error_code TNAnalysis::make_error_code(TNAnalysis::ConfigError e)
{
    return {static_cast<int>(e), theConfigErrorCategory};
}
