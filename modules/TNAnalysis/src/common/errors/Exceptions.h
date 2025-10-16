#ifndef TN_ERRORS_EXCEPTIONS_
#define TN_ERRORS_EXCEPTIONS_

#include <stdexcept>
#include <string>
#include <system_error>

namespace TNAnalysis
{

class RuntimeError : public std::runtime_error
{
public:
    explicit RuntimeError(const std::string &what_arg,
                          const std::error_code &error_code);
    explicit RuntimeError(const char *what_arg,
                          const std::error_code &error_code);

    [[nodiscard]] std::error_code error() const noexcept { return _error_code; }

private:
    std::error_code _error_code;
};

class LogicError : public std::logic_error
{
public:
    explicit LogicError(const std::string &what_arg,
                        const std::error_code &error_code);
    explicit LogicError(const char *what_arg,
                        const std::error_code &error_code);

    [[nodiscard]] std::error_code error() const noexcept { return _error_code; }

private:
    std::error_code _error_code;
};

class QuantityError : public LogicError
{
public:
    explicit QuantityError(const std::string &what_arg);
    explicit QuantityError(const char *what_arg);
};

class MetadataError : public LogicError
{
public:
    explicit MetadataError(const std::string &what_arg);
    explicit MetadataError(const char *what_arg);
};

} // namespace TNAnalysis

#endif // TN_ERRORS_EXCEPTIONS_
