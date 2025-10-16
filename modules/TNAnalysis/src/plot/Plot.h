#ifndef TN_PLOT_
#define TN_PLOT_

#include "common/Quantity.h"
#include "common/enums/Plotting.h"
#include "plot/PlotConstants.h"

#include <Rtypes.h>
#include <TAxis.h>
#include <TCanvas.h>
#include <TColor.h>
#include <TH1.h>
#include <TPad.h>

#include <gsl/pointers>

#include <cfloat>
#include <cstdint>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

namespace TNAnalysis
{

constexpr uint32_t disableMaxThresholdBit = BIT(16);
constexpr uint32_t higherMaxThresholdBit = BIT(8);

bool axisInsideTreshold(double maxValue,
                        TAxis *axis = nullptr);

using Coordinates = std::tuple<float, float, float, float>;

double getPlotLinearMin(double min,
                        float factor = PLOT_DEFAULT_RANGE_SCALE_MIN);
double getPlotLinearMax(double max,
                        float factor = PLOT_DEFAULT_RANGE_SCALE_MAX);
double getPlotLogMin(double min,
                     float offset = PLOT_DEFAULT_RANGE_LOG_SCALE_OFFSET_MIN);
double getPlotLogMax(double max,
                     float offset = PLOT_DEFAULT_RANGE_LOG_SCALE_OFFSET_MAX);

double getMinValue(const std::vector<TH1 *> &histList);
double getMaxValue(const std::vector<TH1 *> &histList);
double getMaxRatio(const std::vector<TH1 *> &histList);

gsl::owner<TPad *> createMainPad(PlotSize::Type size,
                                 Ratio::Type ratio,
                                 bool logX,
                                 bool logY,
                                 Quantity::Type quantity = Quantity::Run,
                                 bool hasLabels = false);
gsl::owner<TPad *> createRatioPadMiddle(PlotSize::Type size,
                                        Ratio::Type ratio,
                                        bool logX,
                                        bool logY,
                                        Quantity::Type quantity = Quantity::Run,
                                        bool hasLabels = false);
gsl::owner<TPad *> createRatioPadBottom(PlotSize::Type size,
                                        Ratio::Type ratio,
                                        bool logX,
                                        bool logY,
                                        Quantity::Type quantity = Quantity::Run,
                                        bool hasLabels = false);

std::unique_ptr<TCanvas> createCanvas(PlotSize::Type size);
PlotSize::Type getCanvasSize(const TCanvas &canvas);
float getPlotSizeCoefficient(PlotSize::Type size);
float getPlotTextCoefficient(PlotSize::Type size);
float getRatioSize(Ratio::Type ratio,
                   Ratio::PadType padType);
float getRatioBufferSize(Ratio::Type ratio);
float getRatioCoefficient(Ratio::Type ratio,
                          Ratio::PadType padType);

void setupMainAxis(TAxis *x,
                   TAxis *y,
                   const std::string &Xtitle,
                   const std::string &Ytitle,
                   PlotSize::Type size,
                   Ratio::Type ratio,
                   bool logX,
                   bool logY,
                   double maxValue = DBL_MAX,
                   bool smallRange = false);

void setupFrameForRatio(TH1 *frame,
                        const std::string &Xtitle,
                        const std::string &Ytitle,
                        PlotSize::Type size,
                        Ratio::Type ratio,
                        Ratio::PadType padType,
                        float ymin,
                        float ymax,
                        int divisions,
                        bool logX,
                        bool logY,
                        double maxValue = DBL_MAX,
                        bool smallRange = false);

void redrawBorder(TPad *pad);

}; // namespace TNAnalysis

#endif // TN_PLOT_
