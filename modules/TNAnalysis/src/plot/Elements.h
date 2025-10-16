#ifndef TN_ELEMENTS_
#define TN_ELEMENTS_

#include "common/QuantityRange.h"
#include "common/enums/Plotting.h"
#include "common/histograms/H1D.h"
#include "common/histograms/Helpers.h"
#include "plot/Plot.h"

#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <THStack.h>
#include <TMultiGraph.h>

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace TNAnalysis
{

class ConfigManager;

Coordinates drawLegend(TCanvas *canvas,
                       const std::vector<TH1 *> &histList,
                       float x = -1,
                       float y = -1,
                       int columns = 1,
                       bool wide = false);

Coordinates drawLegend(TCanvas *canvas,
                       const std::vector<TH1 *> &histList,
                       Legend::Type type,
                       float x = -1,
                       float y = -1,
                       int columns = 1,
                       Ratio::Type ratio = Ratio::Disabled,
                       bool wide = false,
                       TGraphAsymmErrors *uncertaintyBand = nullptr,
                       float size = -1);

Coordinates drawLegend(TCanvas *canvas,
                       const std::vector<TGraphAsymmErrors *> &graphList,
                       const std::vector<TH1 *> &histList,
                       const std::vector<std::string> &options = {},
                       float x = -1,
                       float y = -1,
                       int columns = 1,
                       Ratio::Type ratio = Ratio::Disabled,
                       bool wide = false,
                       float size = -1);

Coordinates drawLegend(TCanvas *canvas,
                       TMultiGraph *graph,
                       const std::vector<TGraphAsymmErrors *> &graphs = {},
                       const std::vector<std::string> &options = {},
                       float x = -1,
                       float y = -1,
                       int columns = 1);

Coordinates drawLegend(const Histograms::H1D &hist,
                       const std::unique_ptr<TCanvas> &canvas,
                       Publication::Type publication,
                       const std::unordered_map<std::string, std::unique_ptr<THStack>> &predictions,
                       const std::unique_ptr<TH1> &data,
                       const std::vector<std::unique_ptr<TH1>> &signalHists,
                       const std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> &uncertaintyBands,
                       const std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> &expectedBands,
                       const std::vector<std::string> &alternatives,
                       const std::unordered_map<std::string, std::string> &alternativesSuffixes = {},
                       float x = -1,
                       float y = -1);

Coordinates drawLegendSignal(const Histograms::H1D &hist,
                             const std::unique_ptr<TCanvas> &canvas,
                             const std::vector<std::unique_ptr<TH1>> &signalHists,
                             float xmin = -1,
                             float xmax = -1,
                             float y = -1);

void drawLabel(const std::string &text,
               float x,
               float y,
               float size,
               int16_t color = 1);

Coordinates drawLabels(Ratio::Type ratio,
                       TCanvas *canvas,
                       Publication::Type publication,
                       const std::string &extra = "",
                       const std::string &extra2 = "",
                       const std::string &extra3 = "",
                       float sqrtS = 0,
                       int16_t color = 1,
                       float x = -1,
                       float y = -1);

Coordinates drawLabels2D(TCanvas *canvas,
                         Publication::Type publication,
                         const std::string &extra = "",
                         const std::string &extra2 = "",
                         float sqrtS = 0,
                         int16_t color = 1,
                         float x = -1,
                         float y = -1);

void drawLabelsRatio(TCanvas *canvas,
                     const std::string &label,
                     int16_t color = 1,
                     float x = -1,
                     float y = -1);

void plotN1Threshold(const Histograms::H1D &hist,
                     const Histograms::Options &options,
                     const std::unique_ptr<TCanvas> &canvas,
                     const std::vector<Quantity::Range> &nominalRanges);

}; // namespace TNAnalysis

#endif // TN_ELEMENTS_
