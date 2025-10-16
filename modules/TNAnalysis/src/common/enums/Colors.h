#ifndef TN_ENUMS_COLORS_
#define TN_ENUMS_COLORS_

#include <TAttMarker.h>
#include <TColor.h>

#include <cstdint>
#include <vector>

namespace TNAnalysis
{

namespace BaseColor
{
enum Type : int16_t {
    White = 0,
    Black = 1,
    Gray = 921,
    Blue = 597,
    Red = 629,
    Green = 418,
    Magenta = 613,
    Cyan = 433,
    Yellow = 397,
    Orange = 797
};
} // namespace BaseColor

namespace Color
{
constexpr int16_t OFFSET_DARKER = 100;

enum Type : int16_t {
    Green = 2001,
    Yellow = 2002,
    Purple = 2003,
    Red = 2004,
    Blue = 2005,
    Orange = 2006,
    Pink = 2007,
    Cyan = 2008,
    Gray = 2009,
    AltDeepRed = 3001,
    AltRed = 3002,
    AltPaleRed = 3003,
    AltPaleYellow = 3004,
    AltDeepBlue = 3005,
    AltBlue = 3006,
    AltPaleBlue = 3007,
    AltDeepPurple = 3008,
    AltPurple = 3009,
    AltPalePurple = 3010,
    AltDeepGreen = 3011,
    AltGreen = 3012,
    AltPaleGreen = 3013,
    AtlasBlue = 4001,
    AtlasYellow = 4002,
    AtlasRed = 4003,
    AtlasGray = 4004,
    AtlasPurple = 4005,
    AtlasBrown = 4006,
    AtlasOrange = 4007,
    AtlasGreen = 4008,
    AtlasCyan = 4009,
    GreenDarker = Green + OFFSET_DARKER,
    YellowDarker = Yellow + OFFSET_DARKER,
    PurpleDarker = Purple + OFFSET_DARKER,
    RedDarker = Red + OFFSET_DARKER,
    BlueDarker = Blue + OFFSET_DARKER,
    OrangeDarker = Orange + OFFSET_DARKER,
    PinkDarker = Pink + OFFSET_DARKER,
    CyanDarker = Cyan + OFFSET_DARKER,
    GrayDarker = Gray + OFFSET_DARKER,
    AtlasBlueDarker = AtlasBlue + OFFSET_DARKER,
    AtlasYellowDarker = AtlasYellow + OFFSET_DARKER,
    AtlasRedDarker = AtlasRed + OFFSET_DARKER,
    AtlasGrayDarker = AtlasGray + OFFSET_DARKER,
    AtlasPurpleDarker = AtlasPurple + OFFSET_DARKER,
    AtlasBrownDarker = AtlasBrown + OFFSET_DARKER,
    AtlasOrangeDarker = AtlasOrange + OFFSET_DARKER,
    AtlasGreenDarker = AtlasGreen + OFFSET_DARKER,
    AtlasCyanDarker = AtlasCyan + OFFSET_DARKER,
    AltDeepRedDarker = AltDeepRed + OFFSET_DARKER,
    AltRedDarker = AltRed + OFFSET_DARKER,
    AltPaleYellowDarker = AltPaleYellow + OFFSET_DARKER,
    AltDeepBlueDarker = AltDeepBlue + OFFSET_DARKER,
    AltBlueDarker = AltBlue + OFFSET_DARKER,
    AltPaleBlueDarker = AltPaleBlue + OFFSET_DARKER,
    AltDeepGreenDarker = AltDeepGreen + OFFSET_DARKER,
    AltGreenDarker = AltGreen + OFFSET_DARKER,
    AltPaleGreenDarker = AltPaleGreen + OFFSET_DARKER,
    MicroCvdPurple1 = 5000,
    MicroCvdPurple2 = 5001,
    MicroCvdPurple3 = 5002,
    MicroCvdPurple4 = 5003,
    MicroCvdPurple5 = 5004,
    MicroCvdTurquoise1 = 5005,
    MicroCvdTurquoise2 = 5006,
    MicroCvdTurquoise3 = 5007,
    MicroCvdTurquoise4 = 5008,
    MicroCvdTurquoise5 = 5009,
    MicroCvdBlue1 = 5010,
    MicroCvdBlue2 = 5011,
    MicroCvdBlue3 = 5012,
    MicroCvdBlue4 = 5013,
    MicroCvdBlue5 = 5014,
    MicroCvdOrange1 = 5015,
    MicroCvdOrange2 = 5016,
    MicroCvdOrange3 = 5017,
    MicroCvdOrange4 = 5018,
    MicroCvdOrange5 = 5019,
    MicroCvdGreen1 = 5020,
    MicroCvdGreen2 = 5021,
    MicroCvdGreen3 = 5022,
    MicroCvdGreen4 = 5023,
    MicroCvdGreen5 = 5024,
    MicroCvdGray1 = 5025,
    MicroCvdGray2 = 5026,
    MicroCvdGray3 = 5027,
    MicroCvdGray4 = 5028,
    MicroCvdGray5 = 5029,
    MicroPurple1 = 5030,
    MicroPurple2 = 5031,
    MicroPurple3 = 5032,
    MicroPurple4 = 5033,
    MicroPurple5 = 5034,
    MicroBlue1 = 5035,
    MicroBlue2 = 5036,
    MicroBlue3 = 5037,
    MicroBlue4 = 5038,
    MicroBlue5 = 5039,
    MicroOrange1 = 5040,
    MicroOrange2 = 5041,
    MicroOrange3 = 5042,
    MicroOrange4 = 5043,
    MicroOrange5 = 5044,
    MicroGreen1 = 5045,
    MicroGreen2 = 5046,
    MicroGreen3 = 5047,
    MicroGreen4 = 5048,
    MicroGreen5 = 5049,
    MicroBrown1 = 5050,
    MicroBrown2 = 5051,
    MicroBrown3 = 5052,
    MicroBrown4 = 5053,
    MicroBrown5 = 5054,
    MicroGray1 = 5055,
    MicroGray2 = 5056,
    MicroGray3 = 5057,
    MicroGray4 = 5058,
    MicroGray5 = 5059,
    MicroCvdGreenExtra1 = 5060,
};

void setup();
} // namespace Color

namespace FillColor
{
enum Type : int16_t {
    UncertaintyBand = 922,
    UncertaintyBandFull = 400,
    UncertaintyBandUnfoldingGrayLevel1 = 19,
    UncertaintyBandUnfoldingGrayLevel2 = 17,
    UncertaintyBandUnfoldingGrayLevel3 = 15,
    UncertaintyBandUnfoldingGrayLevel4 = 13,
    UncertaintyPaleRed = 622,
    UncertaintyPaleBlue = 590,
};
} // namespace FillColor

namespace FillLineColor
{
enum Type : int16_t {
    UncertaintyBand = 604,
    UncertaintyBandFull = 400
};
} // namespace FillLineColor

namespace FillStyle
{
enum Type : int16_t {
    Empty = 4000,
    UncertaintyBand = 3356,
    UncertaintyBandMirrored = 3365,
    UncertaintyBandFull = 1001,
};
} // namespace FillStyle

namespace Palette
{
enum Type : uint8_t {
    Gray = 1,
    Blue,
    Green,
    GreenPurple,
    Purple,
};
std::vector<int> generateAndSet(Type type,
                                uint16_t contours = 99); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
} // namespace Palette

const std::vector<int16_t> LINE_COLORS = {BaseColor::Blue, BaseColor::Red, BaseColor::Green, BaseColor::Magenta, BaseColor::Cyan, BaseColor::Yellow, BaseColor::Orange};
const std::vector<int16_t> LINE_MARKERS = {kFullCircle, kFullSquare, kFullDiamond, kFullCross};

} // namespace TNAnalysis

#endif // TN_ENUMS_COLORS_
