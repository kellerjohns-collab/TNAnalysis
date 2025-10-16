#ifndef TN_ENUMS_PLOTTING_
#define TN_ENUMS_PLOTTING_

#include <cstdint>
#include <string>

namespace TNAnalysis
{

namespace Publication
{
enum Type : uint8_t {
    Internal,
    WorkInProgress,
    Preliminary,
    Public,
    SimulationInternal,
    SimulationWorkInProgress,
    SimulationPreliminary,
    SimulationPublic,
    NoLabel
};

std::string label(Type type);
bool isLongLabel(Type type);
} // namespace Publication

namespace PlotSize
{
enum Type : uint8_t {
    Square,
    Rectangle,
    Wide
};
}

namespace Ratio
{
enum Type : uint8_t {
    Disabled,
    Normal,
    NormalRectangle,
    Large,
    Double,
};

enum PadType : uint8_t {
    MainPad,
    MiddlePad,
    BottomPad,
};
} // namespace Ratio

namespace Legend
{
enum Type : uint8_t {
    Fill,
    Points,
    Line,
    Systematics,
};
}

namespace Significance
{
enum Type : uint8_t {
    SsqrtB,
    SsqrtSB,
    Log
};
}

namespace SignificancePlot
{
enum Type : uint8_t {
    Disabled,
    Significance,
    IntegratedSignificance,
};
}

} // namespace TNAnalysis

#endif // TN_ENUMS_PLOTTING_
