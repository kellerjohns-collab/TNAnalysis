#ifndef TN_SAMPLE_
#define TN_SAMPLE_

#include <TColor.h>

#include <cstdint>
#include <string>
#include <utility>

namespace TNAnalysis
{
struct Sample {
    explicit Sample(std::string id_,
                    std::string label_ = "",
                    int16_t colorFill_ = 597, // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                    int16_t colorLine_ = 597, // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                    int16_t lineStyle_ = 1,
                    int16_t lineWidth_ = 2, // "2" is the default line width in ROOT
                    double scale_ = 1.0)
        : id(std::move(id_)), label(std::move(label_)),
          colorFill(colorFill_), colorLine(colorLine_),
          lineStyle(lineStyle_), lineWidth(lineWidth_),
          scale(scale_)
    {
        if (colorLine == colorFill) {
            colorLine = static_cast<int16_t>(TColor::GetColorDark(colorFill));
        }
    }

    void setAsAltenativeTo(const std::string &sampleId,
                           const std::string &suffix)
    {
        alternative = true;
        alternativeTo = sampleId;
        alternativeSuffix = suffix;
    }

    std::string id;
    std::string label;
    std::string long_label;
    int16_t colorFill;
    int16_t colorLine;
    int16_t lineStyle;
    int16_t lineWidth;
    double scale;

    bool alternative{};
    std::string alternativeTo;
    std::string alternativeSuffix;

    bool unfoldingSignal{false};
    bool hasTheorySys{true};
    bool hasNormalizedSys{false};
};

} // namespace TNAnalysis

#endif // TN_SAMPLE_
