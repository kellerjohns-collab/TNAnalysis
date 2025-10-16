#include "common/errors/Exceptions.h"

#include "common/errors/ConfigError.h"
#include "common/errors/Utils.h"

#include <stdexcept>
#include <string>
#include <system_error>

namespace TNAnalysis
{

RuntimeError::RuntimeError(const std::string &what_arg,
                           const std::error_code &error_code)
    : std::runtime_error(errorMessage(error_code, what_arg)),
      _error_code(error_code) {}

RuntimeError::RuntimeError(const char *what_arg,
                           const std::error_code &error_code)
    : std::runtime_error(errorMessage(error_code, what_arg)),
      _error_code(error_code) {}

LogicError::LogicError(const std::string &what_arg,
                       const std::error_code &error_code)
    : std::logic_error(errorMessage(error_code, what_arg)),
      _error_code(error_code) {}

LogicError::LogicError(const char *what_arg,
                       const std::error_code &error_code)
    : std::logic_error(errorMessage(error_code, what_arg)),
      _error_code(error_code) {}

QuantityError::QuantityError(const std::string &what_arg)
    : LogicError(what_arg, ConfigError::UnknownQuantity) {}

QuantityError::QuantityError(const char *what_arg)
    : LogicError(what_arg, ConfigError::UnknownQuantity) {}

MetadataError::MetadataError(const std::string &what_arg)
    : LogicError(what_arg, ConfigError::MetadataMissing) {}

MetadataError::MetadataError(const char *what_arg)
    : LogicError(what_arg, ConfigError::MetadataMissing) {}

} // namespace TNAnalysis
