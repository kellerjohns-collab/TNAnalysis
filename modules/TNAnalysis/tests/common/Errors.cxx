#include "common/errors/ConfigError.h"
#include "common/errors/IOError.h"
#include "common/errors/InternalError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"

#include <catch2/catch_test_macros.hpp>

#include <system_error>
#include <vector>

namespace TNAnalysis
{

TEST_CASE("Error Codes", "[errors]")
{
    SECTION("ConfigError")
    {
        const std::vector<std::error_code> errors{
            // Configuration
            ConfigError::GenericConfigurationError,
            ConfigError::ConfigurationLoadError,
            ConfigError::UnknownQuantity,
            ConfigError::NoSamplesConfigured,
            ConfigError::UnknownSystematics,
            ConfigError::IncorrectSystematicsFakeFactors,
            ConfigError::IncorrectSystematicsFakeFactorsMissing,
            ConfigError::IncorrectSystematicsTheory,
            ConfigError::IncorrectLeptonChannelSingleLepton,
            ConfigError::IncorrectLeptonChannelDiElectron,
            ConfigError::ExportIdMissing,
            ConfigError::UnknownPlotMode,
            ConfigError::HistogramBinningMismatch,
            // Physics
            ConfigError::MetadataMissing,
            ConfigError::XSectionMissing,
        };

        for (const std::error_code &ec : errors) {
            REQUIRE(ec.value() == returnError(ec));
        }
    }

    SECTION("InternalError")
    {
        const std::vector<std::error_code> errors{
            InternalError::NotImplemented,
            InternalError::NotSupported,
        };

        for (const std::error_code &ec : errors) {
            REQUIRE(ec.value() == returnError(ec));
        }
    }

    SECTION("IOError")
    {
        const std::vector<std::error_code> errors{
            IOError::InputNotFound,
            IOError::OutputError,
            IOError::InputTreeMissing,
            IOError::InputHistogramMissing,
            IOError::InputCutflowMissing,
            IOError::IncorrectFakeFactorsHistNames,
        };

        for (const std::error_code &ec : errors) {
            REQUIRE(ec.value() == returnError(ec));
        }
    }

    SECTION("TaskError")
    {
        const std::vector<std::error_code> errors{
            TaskError::CommandLineParseError,
            TaskError::CommandLineRuntimeError,
        };

        for (const std::error_code &ec : errors) {
            REQUIRE(ec.value() == returnError(ec));
        }
    }
}

} // namespace TNAnalysis
