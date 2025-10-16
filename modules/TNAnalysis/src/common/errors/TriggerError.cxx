#include "common/errors/TriggerError.h"

#include "common/errors/Utils.h"

#include <string>
#include <system_error>

namespace
{ // anonymous namespace

struct TriggerErrorCategory : std::error_category {
    [[nodiscard]] const char *name() const noexcept override;
    [[nodiscard]] std::string message(int ev) const override;
    [[nodiscard]] std::error_condition default_error_condition(int ev) const noexcept override;
};

const char *TriggerErrorCategory::name() const noexcept
{
    return "config";
}

std::string TriggerErrorCategory::message(int ev) const
{
    using TNAnalysis::TriggerError;

    switch (static_cast<TriggerError>(ev)) {

    case TriggerError::CombinationError:
        return "Trigger combination could not be parsed";

    case TriggerError::CombinationDuplicateError:
        return "Trigger combination contains duplicates";

    case TriggerError::UnknownRunPeriodError:
        return "Unknown trigger run or period requested";

    case TriggerError::UnknownTypeError:
        return "Unknown trigger type";

    case TriggerError::UnknownChainError:
        return "Unknown trigger chain";

    case TriggerError::DataImportError:
        return "An issue has occured when reading trigger metadata";
    }

    // LCOV_EXCL_START
    return "Unrecognized error";
    // LCOV_EXCL_STOP
}

std::error_condition TriggerErrorCategory::default_error_condition(int ev) const noexcept
{
    using TNAnalysis::ErrorSource;
    using TNAnalysis::TriggerError;

    switch (static_cast<TriggerError>(ev)) {

    case TriggerError::CombinationError:
    case TriggerError::CombinationDuplicateError:
    case TriggerError::UnknownRunPeriodError:
    case TriggerError::UnknownTypeError:
    case TriggerError::UnknownChainError:
    case TriggerError::DataImportError:
        return ErrorSource::BadUserInput;
    }

    // LCOV_EXCL_START
    return {};
    // LCOV_EXCL_STOP
}

const TriggerErrorCategory theTriggerErrorCategory{};

} // anonymous namespace

std::error_code TNAnalysis::make_error_code(TNAnalysis::TriggerError e)
{
    return {static_cast<int>(e), theTriggerErrorCategory};
}
