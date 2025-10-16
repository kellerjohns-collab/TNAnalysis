#include "common/errors/TaskError.h"

#include "common/errors/Utils.h"

#include <string>
#include <system_error>

namespace
{ // anonymous namespace

struct TaskErrorCategory : std::error_category {
    [[nodiscard]] const char *name() const noexcept override;
    [[nodiscard]] std::string message(int ev) const override;
    [[nodiscard]] std::error_condition default_error_condition(int ev) const noexcept override;
};

const char *TaskErrorCategory::name() const noexcept
{
    return "task";
}

std::string TaskErrorCategory::message(int ev) const
{
    using TNAnalysis::TaskError;

    switch (static_cast<TaskError>(ev)) {

    case TaskError::CommandLineParseError:
        return "Command line arguments could not be parsed";

    case TaskError::CommandLineRuntimeError:
        return "Command line arguments runtime error";
    }

    // LCOV_EXCL_START
    return "Unrecognized error";
    // LCOV_EXCL_STOP
}

std::error_condition TaskErrorCategory::default_error_condition(int ev) const noexcept
{
    using TNAnalysis::ErrorSource;
    using TNAnalysis::TaskError;

    switch (static_cast<TaskError>(ev)) {

    case TaskError::CommandLineParseError:
        return ErrorSource::BadUserInput;

    case TaskError::CommandLineRuntimeError:
        return ErrorSource::SystemError;
    }

    // LCOV_EXCL_START
    return {};
    // LCOV_EXCL_STOP
}

const TaskErrorCategory theTaskErrorCategory{};

} // anonymous namespace

std::error_code TNAnalysis::make_error_code(TNAnalysis::TaskError e)
{
    return {static_cast<int>(e), theTaskErrorCategory};
}
