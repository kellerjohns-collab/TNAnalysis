#ifndef TN_ERRORS_IOERROR_
#define TN_ERRORS_IOERROR_

#include <cstdint>
#include <system_error>
#include <type_traits>

namespace TNAnalysis
{

enum class IOError : uint8_t {
    // Input/output
    InputNotFound = 10,            // input file can not be opened
    OutputError,                   // output file can not be opened
    InputTreeMissing,              // input tree missing
    InputBranchMissing,            // input tree branch missing
    InputHistogramMissing,         // input histogram missing
    InputFunctionMissing,          // input function missing
    InputCutflowMissing,           // input cutflow missing
    IncorrectFakeFactorsHistNames, // incorrect fakes histogram names
    IncorrectMVASetup,             // incorrect MVA setup
    IncorrectWeightSetup,          // incorrect theory weight setup
};

std::error_code make_error_code(IOError e);

} // namespace TNAnalysis

namespace std
{

template <>
struct is_error_code_enum<TNAnalysis::IOError> : true_type {
};

} // namespace std

#endif // TN_ERRORS_IOERROR_
