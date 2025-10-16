#include "common/errors/IOError.h"

#include "common/errors/Utils.h"

#include <string>
#include <system_error>

namespace
{ // anonymous namespace

struct IOErrorCategory : std::error_category {
    [[nodiscard]] const char *name() const noexcept override;
    [[nodiscard]] std::string message(int ev) const override;
    [[nodiscard]] std::error_condition default_error_condition(int ev) const noexcept override;
};

const char *IOErrorCategory::name() const noexcept
{
    return "io";
}

std::string IOErrorCategory::message(int ev) const
{
    using TNAnalysis::IOError;

    switch (static_cast<IOError>(ev)) {

    case IOError::InputNotFound:
        return "Input file is missing or cannot be opened";

    case IOError::OutputError:
        return "Output file could not be written";

    case IOError::InputTreeMissing:
        return "Input tree missing";

    case IOError::InputBranchMissing:
        return "Input tree has a missing branch";

    case IOError::InputHistogramMissing:
        return "Input histogram(s) missing";

    case IOError::InputFunctionMissing:
        return "Input function(s) missing";

    case IOError::InputCutflowMissing:
        return "Input cutflow missing";

    case IOError::IncorrectFakeFactorsHistNames:
        return "Input file has incorrect fake-factor histogram names";

    case IOError::IncorrectMVASetup:
        return "Input MVA configuration is inconsistent";

    case IOError::IncorrectWeightSetup:
        return "Input file does not contain requested theory weight";
    }

    // LCOV_EXCL_START
    return "Unrecognized error";
    // LCOV_EXCL_STOP
}

std::error_condition IOErrorCategory::default_error_condition(int ev) const noexcept
{
    using TNAnalysis::ErrorSource;
    using TNAnalysis::IOError;

    switch (static_cast<IOError>(ev)) {

    case IOError::InputNotFound:
    case IOError::OutputError:
    case IOError::InputTreeMissing:
    case IOError::InputBranchMissing:
    case IOError::InputHistogramMissing:
    case IOError::InputFunctionMissing:
    case IOError::InputCutflowMissing:
    case IOError::IncorrectFakeFactorsHistNames:
    case IOError::IncorrectMVASetup:
    case IOError::IncorrectWeightSetup:
        return ErrorSource::IOError;
    }

    // LCOV_EXCL_START
    return {};
    // LCOV_EXCL_STOP
}

const IOErrorCategory theIOErrorCategory{};

} // anonymous namespace

std::error_code TNAnalysis::make_error_code(TNAnalysis::IOError e)
{
    return {static_cast<int>(e), theIOErrorCategory};
}
