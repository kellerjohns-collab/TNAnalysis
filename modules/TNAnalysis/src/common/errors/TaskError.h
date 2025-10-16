#ifndef TN_ERRORS_TASKERROR_
#define TN_ERRORS_TASKERROR_

#include <cstdint>
#include <system_error>
#include <type_traits>

namespace TNAnalysis
{

enum class TaskError : uint8_t {
    // Command line parsing
    CommandLineParseError = 80, // could not parse arguments
    CommandLineRuntimeError,    // command line runtime error
};

std::error_code make_error_code(TaskError e);

} // namespace TNAnalysis

namespace std
{

template <>
struct is_error_code_enum<TNAnalysis::TaskError> : true_type {
};

} // namespace std

#endif // TN_ERRORS_TASKERROR_
