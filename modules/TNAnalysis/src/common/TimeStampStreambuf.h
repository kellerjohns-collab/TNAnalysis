#ifndef TN_TIMESTAMPSTREAMBUF_
#define TN_TIMESTAMPSTREAMBUF_

#include <ostream>
#include <streambuf>

namespace TNAnalysis
{

class TimeStampStreambuf final : public std::streambuf
{
public:
    explicit TimeStampStreambuf(std::streambuf *dest);
    explicit TimeStampStreambuf(std::ostream &owner);
    explicit TimeStampStreambuf(const TimeStampStreambuf &buf) = delete;
    ~TimeStampStreambuf() override;

    TimeStampStreambuf &operator=(const TimeStampStreambuf &q) = delete;

protected:
    int overflow(int ch) final;

private:
    std::streambuf *_dest;
    std::ostream *_owner;
    bool _isAtStartOfLine;
};

} // namespace TNAnalysis

#endif // TN_TIMESTAMPSTREAMBUF_
