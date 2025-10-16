#include "plot/Setup.h"

#include "common/enums/Colors.h"
#include "plot/PlotConstants.h"

#include <TError.h>
#include <TStyle.h>

#include <atlasrootstyle/AtlasStyle.h>

namespace TNAnalysis
{

void setupPlotting()
{
    gErrorIgnoreLevel = kWarning;
    SetAtlasStyle();
    gStyle->SetHatchesSpacing(HATCHES_SPACING_SYS);
    Color::setup();
}

} // namespace TNAnalysis
