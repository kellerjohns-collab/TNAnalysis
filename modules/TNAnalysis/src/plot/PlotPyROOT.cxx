#include "plot/PlotPyROOT.h"

#include "common/Quantity.h"
#include "common/enums/Plotting.h"
#include "common/histograms/H1D.h"
#include "common/histograms/Helpers.h"
#include "plot/Comparison.h"
#include "plot/Elements.h"
#include "plot/Plot.h"
#include "plot/Plot1D.h"
#include "plot/PlotConstants.h"

#include <TAxis.h>
#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <THStack.h>
#include <TMultiGraph.h>
#include <TPad.h>

#include <gsl/pointers>

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace TNAnalysis
{

TCanvas *createCanvasHelper(PlotSize::Type size)
{
    return createCanvas(size).release();
}

void disableMaxThresholdCheck(TAxis *axis)
{
    axis->SetBit(disableMaxThresholdBit);
}

void higherMaxThresholdCheck(TAxis *axis)
{
    axis->SetBit(higherMaxThresholdBit);
}

void drawLabelHelper(PlotSize::Type plotSize,
                     Ratio::Type ratio,
                     const std::string &text,
                     float x,
                     float y,
                     float size,
                     int16_t color)
{
    float sizeR = getRatioCoefficient(ratio, Ratio::MainPad);
    sizeR /= getPlotTextCoefficient(plotSize);
    if (size == -1) {
        size = TEXT_SIZE_TITLE / sizeR;
    }
    drawLabel(text, x, y, size, color);
}

void drawLabelsHelper(Ratio::Type ratio,
                      TCanvas *canvas,
                      Publication::Type publication,
                      const std::string &extra,
                      const std::string &extra2,
                      const std::string &extra3,
                      float sqrtS,
                      int16_t color,
                      float x,
                      float y)
{
    drawLabels(ratio, canvas, publication, extra, extra2, extra3, sqrtS, color, x, y);
}

void drawLegendHelper(Quantity::Type quantity,
                      TCanvas *canvas,
                      Publication::Type publication,
                      THStack *prediction,
                      TH1D *data,
                      float x,
                      float y,
                      TGraphAsymmErrors *uncertaintyBand,
                      TGraphAsymmErrors *expectedBand)
{
    Histograms::H1D h{quantity, {}};
    h.legendColumns = 1;
    auto canvasPtr = std::unique_ptr<TCanvas>(canvas);
    std::unordered_map<std::string, std::unique_ptr<THStack>> predictions;
    predictions.emplace("", std::unique_ptr<THStack>(prediction));
    auto dataPtr = std::unique_ptr<TH1>(data);
    std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> uncertaintyBands;
    uncertaintyBands.emplace("", std::unique_ptr<TGraphAsymmErrors>(uncertaintyBand));
    std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> expectedBands;
    expectedBands.emplace("", std::unique_ptr<TGraphAsymmErrors>(expectedBand));

    drawLegend(h,
               canvasPtr,
               publication,
               predictions,
               dataPtr,
               {},
               uncertaintyBands,
               expectedBands,
               {""},
               {},
               x,
               y);

    canvasPtr.release();            // NOLINT(bugprone-unused-return-value)
    predictions[""].release();      // NOLINT(bugprone-unused-return-value)
    dataPtr.release();              // NOLINT(bugprone-unused-return-value)
    uncertaintyBands[""].release(); // NOLINT(bugprone-unused-return-value)
    expectedBands[""].release();    // NOLINT(bugprone-unused-return-value)
}

void drawLegendHelper(TCanvas *canvas,
                      const std::vector<TH1F> &histList,
                      Legend::Type type,
                      float x,
                      float y,
                      Ratio::Type ratio,
                      TGraphAsymmErrors *uncertaintyBand,
                      float size)
{
    std::vector<TH1 *> histListNew;
    histListNew.reserve(histList.size());
    for (const TH1F &hist : histList) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
        histListNew.push_back(const_cast<TH1 *>(dynamic_cast<const TH1 *>(&hist)));
    }

    drawLegend(canvas, histListNew, type, x, y, 1, ratio, false, uncertaintyBand, size);
}

void drawLegendHelper(TCanvas *canvas,
                      const std::vector<TH1D> &histList,
                      Legend::Type type,
                      float x,
                      float y,
                      Ratio::Type ratio,
                      TGraphAsymmErrors *uncertaintyBand,
                      float size)
{
    std::vector<TH1 *> histListNew;
    histListNew.reserve(histList.size());
    for (const TH1D &hist : histList) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
        histListNew.push_back(const_cast<TH1 *>(dynamic_cast<const TH1 *>(&hist)));
    }

    drawLegend(canvas, histListNew, type, x, y, 1, ratio, false, uncertaintyBand, size);
}

void drawLegendHelper(TCanvas *canvas,
                      TMultiGraph *graph,
                      const std::vector<TGraphAsymmErrors> &graphs,
                      const std::vector<std::string> &options,
                      float x,
                      float y,
                      int columns)
{
    std::vector<TGraphAsymmErrors *> graphsNew;
    graphsNew.reserve(graphs.size());
    for (const TGraphAsymmErrors &g : graphs) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
        graphsNew.push_back(const_cast<TGraphAsymmErrors *>(&g));
    }

    drawLegend(canvas, graph, graphsNew, options, x, y, columns);
}

void draw1DHelper(TCanvas *canvas,
                  const std::vector<TH1F> &histList,
                  const std::string &plotMode,
                  Ratio::Type ratio,
                  const std::string &Xtitle,
                  const std::string &Ytitle,
                  const std::string &Rtitle,
                  float ratioMin,
                  float ratioMax,
                  bool logX,
                  bool logY,
                  bool autoAxis,
                  bool autoAxisMin)
{
    std::vector<TH1 *> histListNew;
    histListNew.reserve(histList.size());
    for (const TH1F &hist : histList) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
        histListNew.push_back(const_cast<TH1 *>(dynamic_cast<const TH1 *>(&hist)));
    }

    draw1D(canvas, histListNew, plotMode, ratio, Xtitle, Ytitle, Rtitle, ratioMin, ratioMax, logX, logY, autoAxis, autoAxisMin);
}

void draw1DHelper(TCanvas *canvas,
                  const std::vector<TH1D> &histList,
                  const std::string &plotMode,
                  Ratio::Type ratio,
                  const std::string &Xtitle,
                  const std::string &Ytitle,
                  const std::string &Rtitle,
                  float ratioMin,
                  float ratioMax,
                  bool logX,
                  bool logY,
                  bool autoAxis,
                  bool autoAxisMin)
{
    std::vector<TH1 *> histListNew;
    histListNew.reserve(histList.size());
    for (const TH1D &hist : histList) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
        histListNew.push_back(const_cast<TH1 *>(dynamic_cast<const TH1 *>(&hist)));
    }

    draw1D(canvas, histListNew, plotMode, ratio, Xtitle, Ytitle, Rtitle, ratioMin, ratioMax, logX, logY, autoAxis, autoAxisMin);
}

void draw1DHelper(TCanvas *canvas,
                  const std::vector<TH1D> &histList,
                  const std::vector<TH1D> &ratioList,
                  const std::string &plotMode,
                  Ratio::Type ratio,
                  const std::string &Xtitle,
                  const std::string &Ytitle,
                  const std::string &Rtitle,
                  float ratioMin,
                  float ratioMax,
                  bool logX,
                  bool logY,
                  bool autoAxis,
                  bool autoAxisMin)
{
    std::vector<TH1 *> histListNew;
    histListNew.reserve(histList.size());
    for (const TH1D &hist : histList) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
        histListNew.push_back(const_cast<TH1 *>(dynamic_cast<const TH1 *>(&hist)));
    }

    std::vector<TH1 *> ratioListNew;
    ratioListNew.reserve(ratioList.size());
    for (const TH1D &hist : ratioList) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
        ratioListNew.push_back(const_cast<TH1 *>(dynamic_cast<const TH1 *>(&hist)));
    }

    draw1D(canvas, histListNew, ratioListNew, {}, plotMode, ratio, Xtitle, Ytitle, Rtitle, ratioMin, ratioMax, logX, logY, autoAxis, autoAxisMin);
}

void draw1DMultiGraphHelper(TCanvas *canvas,
                            TMultiGraph *graph,
                            const std::string &Xtitle,
                            const std::string &Ytitle,
                            bool logX,
                            bool logY,
                            bool autoAxis,
                            bool autoAxisMin)
{
    draw1DMultiGraph(canvas, graph, Xtitle, Ytitle, logX, logY, autoAxis, autoAxisMin);
}

void draw1DPullHelper(TCanvas *canvas,
                      const std::vector<TH1F> &histList,
                      const std::string &plotMode,
                      Ratio::Type ratio,
                      const std::string &Xtitle,
                      const std::string &Ytitle,
                      float ratioMin,
                      float ratioMax,
                      bool logX,
                      bool logY,
                      bool autoAxis,
                      bool autoAxisMin)
{
    std::vector<TH1 *> histListNew;
    histListNew.reserve(histList.size());
    for (const TH1F &hist : histList) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
        histListNew.push_back(const_cast<TH1 *>(dynamic_cast<const TH1 *>(&hist)));
    }

    draw1DPull(canvas, histListNew, plotMode, ratio, Xtitle, Ytitle, ratioMin, ratioMax, logX, logY, autoAxis, autoAxisMin);
}

void draw1DPullHelper(TCanvas *canvas,
                      const std::vector<TH1D> &histList,
                      const std::string &plotMode,
                      Ratio::Type ratio,
                      const std::string &Xtitle,
                      const std::string &Ytitle,
                      float ratioMin,
                      float ratioMax,
                      bool logX,
                      bool logY,
                      bool autoAxis,
                      bool autoAxisMin)
{
    std::vector<TH1 *> histListNew;
    histListNew.reserve(histList.size());
    for (const TH1D &hist : histList) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
        histListNew.push_back(const_cast<TH1 *>(dynamic_cast<const TH1 *>(&hist)));
    }

    draw1DPull(canvas, histListNew, plotMode, ratio, Xtitle, Ytitle, ratioMin, ratioMax, logX, logY, autoAxis, autoAxisMin);
}

void drawComparisonHelper(Quantity::Type quantity,
                          TCanvas *canvas,
                          THStack *prediction,
                          TH1D *data,
                          TGraphAsymmErrors *uncertaintyBand,
                          TGraphAsymmErrors *expectedBand,
                          bool logy,
                          const std::string &Xtitle,
                          const std::string &Ytitle,
                          float ratioMin,
                          float ratioMax,
                          int ratioDivisions,
                          const std::string &ratioLabel,
                          bool ratioData,
                          const std::vector<std::string> &labels)
{
    const Histograms::Options options;
    Histograms::H1D h{quantity, {}};
    h.logy = logy;

    auto canvasPtr = std::unique_ptr<TCanvas>(canvas);
    std::unordered_map<std::string, std::unique_ptr<THStack>> predictions;
    predictions.emplace("", std::unique_ptr<THStack>(prediction));
    auto dataPtr = std::unique_ptr<TH1>(data);
    std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> uncertaintyBands;
    uncertaintyBands.emplace("", std::unique_ptr<TGraphAsymmErrors>(uncertaintyBand));
    std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> expectedBands;
    expectedBands.emplace("", std::unique_ptr<TGraphAsymmErrors>(expectedBand));

    drawComparison(h,
                   options,
                   canvasPtr,
                   predictions,
                   dataPtr,
                   {},
                   uncertaintyBands,
                   expectedBands,
                   {""},
                   {},
                   SignificancePlot::Disabled,
                   Xtitle,
                   Ytitle,
                   ratioMin,
                   ratioMax,
                   ratioDivisions,
                   ratioLabel,
                   ratioData,
                   labels);

    canvasPtr.release();            // NOLINT(bugprone-unused-return-value)
    predictions[""].release();      // NOLINT(bugprone-unused-return-value)
    dataPtr.release();              // NOLINT(bugprone-unused-return-value)
    uncertaintyBands[""].release(); // NOLINT(bugprone-unused-return-value)
    expectedBands[""].release();    // NOLINT(bugprone-unused-return-value)
}

void drawExtraGraphRatioHelper(TH1 *data,
                               THStack *prediction)
{
    auto *ratioHist = dynamic_cast<TH1 *>(data->Clone("ratio"));
    auto *totalMC = dynamic_cast<TH1 *>(prediction->GetStack()->Last()->Clone("total_MC"));

    gsl::owner<TGraphAsymmErrors *> ratioGraph{};
    ratioGraph = new TGraphAsymmErrors();
    ratioGraph->SetLineWidth(3);
    ratioGraph->SetMarkerStyle(ratioHist->GetMarkerStyle());
    ratioGraph->SetMarkerColor(ratioHist->GetMarkerColor());
    ratioGraph->SetLineColor(ratioHist->GetLineColor());

    for (int i = 0; i < ratioHist->GetNbinsX() + 1; i++) {
        const double y1 = ratioHist->GetBinContent(i);
        const double y2 = totalMC->GetBinContent(i);

        if (i == totalMC->GetNbinsX() + 1 || y1 == 0 || y2 == 0) {
            ratioHist->SetBinContent(i, HIDDEN_BIN_VALUE);
            ratioHist->SetBinError(i, 0);
            ratioGraph->SetPoint(ratioGraph->GetN(), ratioHist->GetBinCenter(i), ratioHist->GetBinContent(i));
            ratioGraph->SetPointError(ratioGraph->GetN() - 1, 0, 0, 0, 0);
        } else {
            ratioHist->SetBinContent(i, (y1 / y2) == 0 ? -1 : y1 / y2);
            ratioHist->SetBinError(i, ratioHist->GetBinError(i) / y2);
            ratioGraph->SetPoint(ratioGraph->GetN(), ratioHist->GetBinCenter(i), ratioHist->GetBinContent(i));
            ratioGraph->SetPointError(ratioGraph->GetN() - 1, 0, 0, data->GetBinErrorLow(i) / y2, data->GetBinErrorUp(i) / y2);
        }
    }

    ratioGraph->Draw("PE0");
    ratioGraph->SetMarkerSize(MARKER_SIZE);
}

void redrawBorderHelper(TPad *pad)
{
    redrawBorder(pad);
}

} // namespace TNAnalysis
