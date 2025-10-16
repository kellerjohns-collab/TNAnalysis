#ifndef TN_ERRORS_UTILS_
#define TN_ERRORS_UTILS_

#include <cstdint>
#include <string>
#include <system_error>
#include <type_traits>

namespace TNAnalysis
{

enum class ErrorSource : uint8_t {
    BadUserInput = 1, // no 0
    BadPhysiscsInput,
    IOError,
    SystemError,
};

std::error_condition make_error_condition(ErrorSource e);

std::string errorMessage(const std::error_code &ec,
                         const std::string &extra = "");
int returnError(const std::error_code &ec,
                const std::string &extra = "");

} // namespace TNAnalysis

namespace std
{

template <>
struct is_error_condition_enum<TNAnalysis::ErrorSource> : true_type {
};

} // namespace std

#endif // TN_ERRORS_UTILS_
