#include "common/TimeStampStreambuf.h"

#include <array>
#include <ctime>
#include <iostream>

namespace
{
constexpr size_t BUFFER_SIZE = std::size("HH:MM:SS");
}

namespace TNAnalysis
{

TimeStampStreambuf::TimeStampStreambuf(std::streambuf *dest)
    : _dest(dest), _owner(nullptr), _isAtStartOfLine(true) {}

TimeStampStreambuf::TimeStampStreambuf(std::ostream &owner)
    : _dest(owner.rdbuf()), _owner(&owner), _isAtStartOfLine(true)
{
    _owner->rdbuf(this);
}

TimeStampStreambuf::~TimeStampStreambuf()
{
    if (_owner != nullptr) {
        _owner->rdbuf(_dest);
    }
}

int TimeStampStreambuf::overflow(int ch)
{
    // To allow truly empty lines, otherwise drop the
    // first condition...
    if (ch != '\n' && _isAtStartOfLine) {
        const std::time_t t = std::time(nullptr);
        std::array<char, BUFFER_SIZE> mbptr{};
        const size_t len = std::strftime(mbptr.data(), mbptr.size(), "%T", std::localtime(&t));
        if (len != 0) {
            _dest->sputn("[", 1);
            _dest->sputn(mbptr.data(), static_cast<std::streamsize>(len));
            _dest->sputn("] ", 2);
        }
    }
    _isAtStartOfLine = ch == '\n';
    ch = _dest->sputc(static_cast<char>(ch));

    return ch;
}

} // namespace TNAnalysis
