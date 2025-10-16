#ifndef TN_ERRORS_TRIGGERERROR_
#define TN_ERRORS_TRIGGERERROR_

#include <cstdint>
#include <system_error>
#include <type_traits>

namespace TNAnalysis
{

enum class TriggerError : uint8_t {
    // Configuration
    CombinationError = 50,     // can not parse trigger combination
    CombinationDuplicateError, // trigger combination contains duplicates
    UnknownRunPeriodError,     // run/period not configured
    UnknownTypeError,          // unknown trigger type
    UnknownChainError,         // unknown trigger chain
    DataImportError,           // data import error
};

std::error_code make_error_code(TriggerError e);

} // namespace TNAnalysis

namespace std
{

template <>
struct is_error_code_enum<TNAnalysis::TriggerError> : true_type {
};

} // namespace std

#endif // TN_ERRORS_TRIGGERERROR_
