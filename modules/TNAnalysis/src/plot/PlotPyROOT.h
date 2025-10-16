#ifndef TN_PLOTPYROOT_
#define TN_PLOTPYROOT_

#include "common/Quantity.h"
#include "common/enums/Plotting.h"
#include "plot/PlotConstants.h"

#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <THStack.h>
#include <TMultiGraph.h>
#include <TPad.h>

#include <cstdint>
#include <string>
#include <vector>

namespace TNAnalysis
{

TCanvas *createCanvasHelper(PlotSize::Type size);

void disableMaxThresholdCheck(TAxis *axis);
void higherMaxThresholdCheck(TAxis *axis);

void drawLabelHelper(PlotSize::Type plotSize,
                     Ratio::Type ratio,
                     const std::string &text,
                     float x,
                     float y,
                     float size = -1,
                     int16_t color = 1);

void drawLabelsHelper(Ratio::Type ratio,
                      TCanvas *canvas,
                      Publication::Type publication,
                      const std::string &extra = "",
                      const std::string &extra2 = "",
                      const std::string &extra3 = "",
                      float sqrtS = 0,
                      int16_t color = 1,
                      float x = -1,
                      float y = -1);

void drawLegendHelper(Quantity::Type quantity,
                      TCanvas *canvas,
                      Publication::Type publication,
                      THStack *prediction,
                      TH1D *data,
                      float x = -1,
                      float y = -1,
                      TGraphAsymmErrors *uncertaintyBand = nullptr,
                      TGraphAsymmErrors *expectedBand = nullptr);

void drawLegendHelper(TCanvas *canvas,
                      const std::vector<TH1F> &histList,
                      Legend::Type type,
                      float x = -1,
                      float y = -1,
                      Ratio::Type ratio = Ratio::Disabled,
                      TGraphAsymmErrors *uncertaintyBand = nullptr,
                      float size = -1);

void drawLegendHelper(TCanvas *canvas,
                      const std::vector<TH1D> &histList,
                      Legend::Type type,
                      float x = -1,
                      float y = -1,
                      Ratio::Type ratio = Ratio::Disabled,
                      TGraphAsymmErrors *uncertaintyBand = nullptr,
                      float size = -1);

void drawLegendHelper(TCanvas *canvas,
                      TMultiGraph *graph,
                      const std::vector<TGraphAsymmErrors> &graphs = {},
                      const std::vector<std::string> &options = {},
                      float x = -1,
                      float y = -1,
                      int columns = 1);

void draw1DHelper(TCanvas *canvas,
                  const std::vector<TH1F> &histList,
                  const std::string &plotMode,
                  Ratio::Type ratio,
                  const std::string &Xtitle = "",
                  const std::string &Ytitle = "Events",
                  const std::string &Rtitle = "Ratio",
                  float ratioMin = RATIO_DEFAULT_RANGE_MIN_LARGE,
                  float ratioMax = RATIO_DEFAULT_RANGE_MAX_LARGE,
                  bool logX = false,
                  bool logY = false,
                  bool autoAxis = true,
                  bool autoAxisMin = false);

void draw1DHelper(TCanvas *canvas,
                  const std::vector<TH1D> &histList,
                  const std::string &plotMode,
                  Ratio::Type ratio,
                  const std::string &Xtitle = "",
                  const std::string &Ytitle = "Events",
                  const std::string &Rtitle = "Ratio",
                  float ratioMin = RATIO_DEFAULT_RANGE_MIN_LARGE,
                  float ratioMax = RATIO_DEFAULT_RANGE_MAX_LARGE,
                  bool logX = false,
                  bool logY = false,
                  bool autoAxis = true,
                  bool autoAxisMin = false);

void draw1DHelper(TCanvas *canvas,
                  const std::vector<TH1D> &histList,
                  const std::vector<TH1D> &ratioList,
                  const std::string &plotMode,
                  Ratio::Type ratio,
                  const std::string &Xtitle = "",
                  const std::string &Ytitle = "Events",
                  const std::string &Rtitle = "Ratio",
                  float ratioMin = RATIO_DEFAULT_RANGE_MIN_LARGE,
                  float ratioMax = RATIO_DEFAULT_RANGE_MAX_LARGE,
                  bool logX = false,
                  bool logY = false,
                  bool autoAxis = true,
                  bool autoAxisMin = false);

void draw1DMultiGraphHelper(TCanvas *canvas,
                            TMultiGraph *graph,
                            const std::string &Xtitle = "",
                            const std::string &Ytitle = "Events",
                            bool logX = false,
                            bool logY = false,
                            bool autoAxis = true,
                            bool autoAxisMin = false);

void draw1DPullHelper(TCanvas *canvas,
                      const std::vector<TH1F> &histList,
                      const std::string &plotMode,
                      Ratio::Type ratio,
                      const std::string &Xtitle = "",
                      const std::string &Ytitle = "Events",
                      float ratioMin = -4,
                      float ratioMax = 4,
                      bool logX = false,
                      bool logY = false,
                      bool autoAxis = true,
                      bool autoAxisMin = false);

void draw1DPullHelper(TCanvas *canvas,
                      const std::vector<TH1D> &histList,
                      const std::string &plotMode,
                      Ratio::Type ratio,
                      const std::string &Xtitle = "",
                      const std::string &Ytitle = "Events",
                      float ratioMin = -4,
                      float ratioMax = 4,
                      bool logX = false,
                      bool logY = false,
                      bool autoAxis = true,
                      bool autoAxisMin = false);

void drawComparisonHelper(Quantity::Type quantity,
                          TCanvas *canvas,
                          THStack *prediction,
                          TH1D *data,
                          TGraphAsymmErrors *uncertaintyBand = nullptr,
                          TGraphAsymmErrors *expectedBand = nullptr,
                          bool logy = false,
                          const std::string &Xtitle = "",
                          const std::string &Ytitle = "Events",
                          float ratioMin = RATIO_DEFAULT_RANGE_MIN,
                          float ratioMax = RATIO_DEFAULT_RANGE_MAX,
                          int ratioDivisions = 0,
                          const std::string &ratioLabel = "",
                          bool ratioData = false,
                          const std::vector<std::string> &labels = {});

void drawExtraGraphRatioHelper(TH1 *data,
                               THStack *prediction);

void redrawBorderHelper(TPad *pad);

}; // namespace TNAnalysis

#endif // TN_PLOTPYROOT_
