#include "common/errors/Utils.h"

#include <TError.h>

#include <iostream>
#include <sstream>
#include <string>
#include <system_error>

namespace
{

/// Declare our own error handler to root during initialization
/// and save the previous handler.
void errorHandler(int level,
                  bool abort,
                  const char *location,
                  const char *msg);
const ErrorHandlerFunc_t origHandler = ::SetErrorHandler(errorHandler);

void errorHandler(int level,
                  bool abort,
                  const char *location,
                  const char *msg)
{
    // Abort for messages above warning level (SysError, Error, Fatal)
    if (level > kWarning) {
        abort = true;
    }
    // Call the original handler.
    origHandler(level, abort, location, msg);
}

class ErrorSourceCategory : public std::error_category
{
public:
    [[nodiscard]] const char *name() const noexcept override;
    [[nodiscard]] std::string message(int ev) const override;
};

// LCOV_EXCL_START
const char *ErrorSourceCategory::name() const noexcept
{
    return "source";
}
// LCOV_EXCL_STOP

std::string ErrorSourceCategory::message(int ev) const
{
    using TNAnalysis::ErrorSource;

    switch (static_cast<ErrorSource>(ev)) {
    case ErrorSource::BadUserInput:
        return "User Input Error";

    case ErrorSource::BadPhysiscsInput:
        return "Physics Error";

    case ErrorSource::IOError:
        return "I/O Error";

    case ErrorSource::SystemError:
        return "Internal Error";
    }

    // LCOV_EXCL_START
    return "Unrecognized Error";
    // LCOV_EXCL_STOP
}

const ErrorSourceCategory theErrorSourceCategory{};

} // anonymous namespace

std::error_condition TNAnalysis::make_error_condition(TNAnalysis::ErrorSource e)
{
    return {static_cast<int>(e), theErrorSourceCategory};
}

std::string TNAnalysis::errorMessage(const std::error_code &ec,
                                     const std::string &extra)
{
    const std::error_condition source = ec.default_error_condition();

    std::stringstream s;
    s << source.message() << ": " << ec
      << " \"" << ec.message() << "\"";

    if (!extra.empty()) {
        s << " \"" << extra << "\"";
    }

    return s.str();
}

int TNAnalysis::returnError(const std::error_code &ec,
                            const std::string &extra)
{
    std::cerr << errorMessage(ec, extra) << '\n';

    return ec.value();
}
