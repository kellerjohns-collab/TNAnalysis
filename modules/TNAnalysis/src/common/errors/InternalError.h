#ifndef TN_ERRORS_INTERNALERROR_
#define TN_ERRORS_INTERNALERROR_

#include <cstdint>
#include <system_error>
#include <type_traits>

namespace TNAnalysis
{

enum class InternalError : uint8_t {
    NotImplemented = 90,
    NotSupported,
    UndefinedBehaviour
};

std::error_code make_error_code(InternalError e);

} // namespace TNAnalysis

namespace std
{

template <>
struct is_error_code_enum<TNAnalysis::InternalError> : true_type {
};

} // namespace std

#endif // TN_ERRORS_INTERNALERROR_
