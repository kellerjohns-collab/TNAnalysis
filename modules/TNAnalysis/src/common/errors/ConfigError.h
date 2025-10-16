#ifndef TN_ERRORS_CONFIGERROR_
#define TN_ERRORS_CONFIGERROR_

#include <cstdint>
#include <system_error>
#include <type_traits>

namespace TNAnalysis
{

enum class ConfigError : uint8_t {
    // Configuration
    GenericConfigurationError = 20,         // generic configuration error
    ConfigurationLoadError,                 // could not load configuration
    UnknownQuantity,                        // unknown quantity
    NoSamplesConfigured,                    // no samples configured
    NoHistogramsConfigured,                 // no histograms configured
    UnknownSystematics,                     // unknown systematics
    IncorrectSystematicsFakeFactors,        // only fakes systematics are supported
    IncorrectSystematicsFakeFactorsMissing, // missing fake-factors definition
    IncorrectSystematicsTheory,             // only theory systematics are supported
    IncorrectLeptonChannelSingleLepton,     // incorrect lepton channel
    IncorrectLeptonChannelDiElectron,       // incorrect lepton channel
    ExportIdMissing,                        // export ID missing
    UnknownPlotMode,                        // unknown plot mode
    HistogramBinningMismatch,               // histogram binning mismatch
    OnlyOneAlternativeBaseAllowed,          // only one alternative sample base is allowed
    // Physics
    MetadataMissing,              // missing metadata
    XSectionMissing,              // missing x-section
    WorkingPointMisconfiguration, // misconfiguration of defined working points
    ORSelectionMisconfiguration,  // misconfiguration of overlap removal selection
    // ML
    MLConfigurationError,
};

std::error_code make_error_code(ConfigError e);

} // namespace TNAnalysis

namespace std
{

template <>
struct is_error_code_enum<TNAnalysis::ConfigError> : true_type {
};

} // namespace std

#endif // TN_ERRORS_CONFIGERROR_
