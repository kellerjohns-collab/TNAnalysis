#include "plot/Plot1D.h"

#include "common/Quantity.h"
#include "common/enums/Colors.h"
#include "common/enums/Plotting.h"
#include "plot/Errors.h"
#include "plot/Plot.h"
#include "plot/PlotConstants.h"

#include <TAttMarker.h>
#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <TLine.h>
#include <TMultiGraph.h>
#include <TObject.h>
#include <TPad.h>
#include <TVirtualPad.h>

#include <gsl/pointers>
#include <gsl/span>

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <string>
#include <vector>

namespace TNAnalysis
{

void draw1D(TCanvas *canvas,
            TH1 *hist,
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
    const std::vector<TH1 *> histList = {hist};
    draw1D(canvas, histList, {}, {}, plotMode, ratio, Xtitle, Ytitle, Rtitle, ratioMin, ratioMax, logX, logY, autoAxis, autoAxisMin);
}

void draw1D(TCanvas *canvas,
            const std::vector<TH1 *> &histList,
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
    draw1D(canvas, histList, {}, {}, plotMode, ratio, Xtitle, Ytitle, Rtitle, ratioMin, ratioMax, logX, logY, autoAxis, autoAxisMin);
}

void draw1D(TCanvas *canvas,
            const std::vector<TH1 *> &histList,
            const std::vector<TH1 *> &ratioList,
            const std::vector<TGraphAsymmErrors *> &uncertaintyBandList,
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
    if (histList.empty()) {
        return;
    }

    canvas->cd();
    const PlotSize::Type size = getCanvasSize(*canvas);

    TH1 *first = histList.front();

    gsl::owner<TPad *> padMain = createMainPad(size, ratio, logX, logY, Quantity::Run, first->GetXaxis()->IsAlphanumeric());
    gsl::owner<TPad *> padRatio = createRatioPadBottom(size, ratio, logX, logY, Quantity::Run, first->GetXaxis()->IsAlphanumeric());

    padMain->cd();

    double maxValue{DBL_MIN};
    double minValue{DBL_MAX};
    for (TH1 *h : histList) {
        h->SetMarkerSize(MARKER_SIZE);

        for (int i = 1; i <= h->GetNbinsX(); i++) {
            if (h->GetBinContent(i) == 0) {
                continue;
            }

            maxValue = std::max(h->GetBinContent(i) + h->GetBinError(i), maxValue);
            minValue = std::min(h->GetBinContent(i) - h->GetBinError(i), minValue);
        }
    }

    if (autoAxis) {
        if (logY) {
            if (autoAxisMin) {
                minValue = getPlotLogMin(minValue);
            } else {
                minValue = PLOT_DEFAULT_RANGE_LOG_MIN;
            }
            maxValue = getPlotLogMax(maxValue);
        } else {
            if (autoAxisMin) {
                minValue = getPlotLinearMin(minValue);
            } else {
                minValue = 0;
            }
            maxValue = getPlotLinearMax(maxValue);
        }

        first->SetMinimum(minValue);
        first->SetMaximum(maxValue);
    }

    if (ratio != Ratio::Disabled && ratioMax - ratioMin < RATIO_SMALL_DIFFERENCE) {
        maxValue = DBL_MAX;
    }

    setupMainAxis(first->GetXaxis(), first->GetYaxis(), Xtitle, Ytitle, size, ratio, logX, logY, maxValue);

    if (!uncertaintyBandList.empty()) {
        if (!plotMode.empty()) {
            first->Draw((plotMode + " same").c_str());
        } else {
            first->Draw("same");
        }
    }

    for (size_t i{}; i < histList.size(); i++) {
        if (i < uncertaintyBandList.size()) {
            if (i == 0) {
                uncertaintyBandList[i]->Draw("sameE2");
            } else {
                uncertaintyBandList[i]->Draw("same P0");
            }
        }

        if (!plotMode.empty()) {
            histList[i]->Draw((plotMode + " same").c_str());
        } else {
            histList[i]->Draw("same");
        }
    }

    redrawBorder(padMain);

    if (ratio == Ratio::Disabled) {
        return;
    }

    const double xmin = first->GetBinLowEdge(first->GetXaxis()->GetFirst());
    const double xmax = first->GetBinLowEdge(first->GetXaxis()->GetLast() + 1);

    padRatio->cd();

    TH1 *frameRatio = padRatio->DrawFrame(xmin, ratioMin, xmax, ratioMax, Rtitle.c_str());
    if (first->GetYaxis()->TestBit(disableMaxThresholdBit)) {
        frameRatio->GetYaxis()->SetBit(disableMaxThresholdBit);
    }
    setupFrameForRatio(frameRatio, Xtitle, Rtitle, size, ratio, Ratio::BottomPad, ratioMin, ratioMax, -1, logX, logY, maxValue);

    if (!ratioList.empty()) {
        for (TH1 *r : ratioList) {
            if (histList.size() <= 2) {
                r->SetMarkerColor(BaseColor::Black);
                r->SetLineColor(BaseColor::Black);
            }

            if (!plotMode.empty()) {
                r->Draw((plotMode + " same").c_str());
            } else {
                r->Draw("same");
            }
        }
    } else if (plotMode.empty() || plotMode.find("hist") != std::string::npos || plotMode.find("efficiency") != std::string::npos) {
        gsl::owner<TLine *> line{};
        line = new TLine(xmin, 1, xmax, 1);
        line->SetLineColor(first->GetLineColor());
        line->SetLineWidth(first->GetLineWidth());
        gPad->RedrawAxis("g");

        for (size_t i{}; i < histList.size(); i++) {
            if (i < uncertaintyBandList.size()) {
                TGraphAsymmErrors *relativeExpectedBand = divideTGraphErrorsWithTH1(uncertaintyBandList[i], first).release();
                if (i == 0) {
                    relativeExpectedBand->Draw("sameE2");
                } else {
                    relativeExpectedBand->Draw("same P0");
                }
            }

            if (i == 0) {
                line->Draw();
                continue;
            }

            auto *hr = dynamic_cast<TH1D *>(histList[i]->Clone());
            hr->SetMarkerSize(MARKER_SIZE);
            if (plotMode.find("efficiency") != std::string::npos) {
                hr->Divide(hr, first, 1, 1, "B");
            } else {
                hr->Divide(first);
            }

            if (!plotMode.empty()) {
                hr->Draw((plotMode + " same").c_str());
            } else {
                hr->Draw("same");
            }
        }
    } else {
        for (TH1 *h : histList) {
            if (h == first) {
                continue;
            }

            gsl::owner<TGraphAsymmErrors *> g{};
            g = new TGraphAsymmErrors();
            g->SetMarkerSize(MARKER_SIZE);
            if (histList.size() <= 2) {
                g->SetMarkerColor(BaseColor::Black);
                g->SetLineColor(BaseColor::Black);
            } else {
                g->SetMarkerColor(h->GetMarkerColor());
                g->SetLineColor(h->GetLineColor());
            }

            for (int i = 0; i < h->GetNbinsX() + 1; i++) {
                const double y1 = h->GetBinContent(i);
                const double e1up = h->GetBinErrorUp(i);
                const double e1low = h->GetBinErrorLow(i);
                const double y2 = first->GetBinContent(i);
                const double e2up = first->GetBinErrorUp(i);
                const double e2low = first->GetBinErrorLow(i);

                if (i == first->GetNbinsX() + 1 || y1 == 0 || y2 == 0) {
                    g->SetPoint(g->GetN(), h->GetBinCenter(i), y1);
                    g->SetPointError(g->GetN() - 1, 0, 0, 0, 0);
                } else {
                    const double c = y1 / y2;
                    g->SetPoint(g->GetN(), h->GetBinCenter(i), c);
                    if (plotMode.find("independent") != std::string::npos) {
                        g->SetPointError(g->GetN() - 1, 0, 0, c * std::sqrt((e1low * e1low / y1 / y1) + (e2low * e2low / y2 / y2)), c * std::sqrt((e1up * e1up / y1 / y1) + (e2up * e2up / y2 / y2)));
                    } else {
                        g->SetPointError(g->GetN() - 1, 0, 0, e1low / y2, e1up / y2);
                    }
                }
            }

            if (!plotMode.empty()) {
                g->Draw((plotMode + "0 same").c_str());
            } else {
                g->Draw("0 same");
            }
        }
    }

    redrawBorder(padRatio);

    padMain->cd();
}

void draw1D(TCanvas *canvas,
            TH1 *hist,
            const std::vector<TGraphAsymmErrors *> &graphList,
            const std::vector<TH1 *> &histList,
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
    if (graphList.empty()) {
        return;
    }

    canvas->cd();
    const PlotSize::Type size = getCanvasSize(*canvas);

    TGraphAsymmErrors *first = graphList.front();

    gsl::owner<TPad *> padMain = createMainPad(size, ratio, logX, logY, Quantity::Run, false);
    gsl::owner<TPad *> padRatio = createRatioPadBottom(size, ratio, logX, logY, Quantity::Run, false);

    padMain->cd();

    double maxValue{DBL_MIN};
    double minValue{DBL_MAX};
    for (TGraphAsymmErrors *g : graphList) {
        if (!histList.empty()) {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
            g->SetMarkerSize(0.2F + (g->GetMarkerStyle() != kFullCircle ? MARKER_SIZE_LARGE : MARKER_SIZE));
        } else {
            g->SetMarkerSize(g->GetMarkerStyle() != kFullCircle ? MARKER_SIZE_LARGE : MARKER_SIZE);
        }

        const auto Y = gsl::span<double>(g->GetY(), g->GetN());
        const auto EYhigh = gsl::span<double>(g->GetEYhigh(), g->GetN());
        const auto EYlow = gsl::span<double>(g->GetEYlow(), g->GetN());
        for (int i = 0; i < g->GetN(); i++) {
            if (Y[i] == 0) {
                continue;
            }

            maxValue = std::max(Y[i] + EYhigh[i], maxValue);
            minValue = std::min(Y[i] - EYlow[i], minValue);
        }
    }

    if (autoAxis) {
        if (logY) {
            if (autoAxisMin) {
                minValue = getPlotLogMin(minValue);
            } else {
                minValue = PLOT_DEFAULT_RANGE_LOG_MIN;
            }
            maxValue = getPlotLogMax(maxValue);
        } else {
            if (autoAxisMin) {
                minValue = getPlotLinearMin(minValue);
            } else {
                minValue = 0;
            }
            maxValue = getPlotLinearMax(maxValue);
        }

        hist->SetMinimum(minValue);
        hist->SetMaximum(maxValue);
    } else {
        maxValue = std::max(hist->GetMaximum(), maxValue);
    }

    if (ratio != Ratio::Disabled && ratioMax - ratioMin < RATIO_SMALL_DIFFERENCE) {
        maxValue = DBL_MAX;
    }

    setupMainAxis(hist->GetXaxis(), hist->GetYaxis(), Xtitle, Ytitle, size, ratio, logX, logY, maxValue);

    hist->Draw("axis");

    for (TGraphAsymmErrors *g : graphList) {
        if (g->GetMarkerStyle() == kDot && g->GetLineWidth() == 0) {
            g->Draw("P2 same");
        }
    }

    for (TH1 *h : histList) {
        if (h == hist) {
            continue;
        }

        h->Draw("same hist");
    }

    for (TGraphAsymmErrors *g : graphList) {
        if (g->GetMarkerStyle() == kDot) {
            continue;
        }

        if (g == graphList.back()) {
            g->Draw("P same");
        } else {
            g->Draw("P2 same");
        }
    }

    redrawBorder(padMain);

    if (ratio == Ratio::Disabled) {
        return;
    }

    const auto firstX = gsl::span<double>(first->GetX(), first->GetN());
    const auto firstY = gsl::span<double>(first->GetY(), first->GetN());
    const auto firstEXhigh = gsl::span<double>(first->GetEXhigh(), first->GetN());
    const auto firstEXlow = gsl::span<double>(first->GetEXlow(), first->GetN());
    const double xmin = firstX[0] - firstEXlow[0];
    const double xmax = firstX[first->GetN() - 1] + firstEXhigh[first->GetN() - 1];

    padRatio->cd();

    TH1 *frameRatio = padRatio->DrawFrame(xmin, ratioMin, xmax, ratioMax, Rtitle.c_str());
    if (hist->GetYaxis()->TestBit(disableMaxThresholdBit)) {
        frameRatio->GetYaxis()->SetBit(disableMaxThresholdBit);
    }
    setupFrameForRatio(frameRatio, Xtitle, Rtitle, size, ratio, Ratio::BottomPad, ratioMin, ratioMax, -1, logX, logY, maxValue);

    std::vector<TGraphAsymmErrors *> graphListRatio;
    graphListRatio.reserve(graphList.size());
    for (TGraphAsymmErrors *h : graphList) {
        gsl::owner<TGraphAsymmErrors *> g{};
        g = new TGraphAsymmErrors();
        g->SetMarkerStyle(h->GetMarkerStyle());
        g->SetMarkerSize(h->GetMarkerSize());
        g->SetMarkerColor(h->GetMarkerColor());
        g->SetLineColor(h->GetLineColor());
        g->SetLineWidth(h->GetLineWidth());
        g->SetFillColor(h->GetFillColor());

        const auto X = gsl::span<double>(h->GetX(), h->GetN());
        const auto Y = gsl::span<double>(h->GetY(), h->GetN());
        const auto EXhigh = gsl::span<double>(h->GetEXhigh(), h->GetN());
        const auto EXlow = gsl::span<double>(h->GetEXlow(), h->GetN());
        const auto EYhigh = gsl::span<double>(h->GetEYhigh(), h->GetN());
        const auto EYlow = gsl::span<double>(h->GetEYlow(), h->GetN());

        for (int i{}; i < first->GetN(); i++) {
            const double y1 = Y[i];
            const double x1up = EXhigh[i];
            const double x1low = EXlow[i];
            const double e1up = EYhigh[i];
            const double e1low = EYlow[i];
            const double y2 = firstY[i];

            if (y1 == 0 || y2 == 0) {
                g->SetPoint(g->GetN(), X[i], y1);
                g->SetPointError(g->GetN() - 1, 0, 0, 0, 0);
            } else {
                const double c = y1 / y2;
                g->SetPoint(g->GetN(), X[i], c);
                g->SetPointError(g->GetN() - 1, x1low, x1up, e1low / y2, e1up / y2);
            }
        }

        graphListRatio.push_back(g);

        if (g->GetMarkerStyle() == kDot) {
            g->Draw("P2 same");
            padRatio->RedrawAxis("G");
        }
    }

    for (TH1 *h : histList) {
        if (h == hist) {
            continue;
        }

        auto *hr = dynamic_cast<TH1 *>(h->Clone());
        hr->SetMarkerSize(MARKER_SIZE);
        hr->Divide(hist);
        hr->Draw("same hist");
    }

    for (TGraphAsymmErrors *g : graphListRatio) {
        if (g->GetMarkerStyle() == kDot) {
            continue;
        }

        if (g == graphListRatio.back()) {
            g->Draw("P same");
        } else {
            g->Draw("P2 same");
        }
    }

    redrawBorder(padRatio);

    padMain->cd();
}

void draw1DMultiGraph(TCanvas *canvas,
                      TMultiGraph *graph,
                      const std::string &Xtitle,
                      const std::string &Ytitle,
                      bool logX,
                      bool logY,
                      bool autoAxis,
                      bool autoAxisMin)
{
    canvas->cd();
    const PlotSize::Type size = getCanvasSize(*canvas);

    gsl::owner<TPad *> padMain = createMainPad(size, Ratio::Disabled, logX, logY, Quantity::Run);
    padMain->cd();

    setupMainAxis(graph->GetXaxis(), graph->GetYaxis(), Xtitle, Ytitle, size, Ratio::Disabled, logX, logY);

    graph->Draw("a");

    double maxValue{DBL_MIN};
    double minValue{DBL_MAX};
    for (TObject *o : *graph->GetListOfGraphs()) {
        auto *g = dynamic_cast<TGraphAsymmErrors *>(o);
        const auto y = gsl::span<double>(g->GetY(), g->GetN());
        const auto EYhigh = gsl::span<double>(g->GetEYhigh(), g->GetN());
        const auto EYlow = gsl::span<double>(g->GetEYlow(), g->GetN());
        for (int i = 0; i < g->GetN(); i++) {
            maxValue = std::max(y[i] + EYhigh[i], maxValue);
            minValue = std::min(y[i] - EYlow[i], minValue);
        }
        for (int i = 0; i < g->GetN() / 3; i++) {
            if (logY) {
                maxValue = std::max((y[i] + EYhigh[i]) * 10, maxValue); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            } else {
                maxValue = std::max((y[i] + EYhigh[i]) * PLOT_DEFAULT_RANGE_SCALE_MAX, maxValue);
            }
        }
    }

    if (autoAxis) {
        if (logY) {
            if (autoAxisMin) {
                graph->SetMinimum(getPlotLogMin(minValue));
            } else {
                graph->SetMinimum(PLOT_DEFAULT_RANGE_LOG_MIN);
            }
            graph->SetMaximum(getPlotLogMax(maxValue, 1));
        } else {
            if (autoAxisMin) {
                graph->SetMinimum(getPlotLinearMin(minValue));
            } else {
                graph->SetMinimum(0);
            }
            graph->SetMaximum(getPlotLinearMax(maxValue));
        }
    }

    redrawBorder(padMain);
}

void draw1DPull(TCanvas *canvas,
                const std::vector<TH1 *> &histList,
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
    if (histList.empty()) {
        return;
    }

    canvas->cd();
    const PlotSize::Type size = getCanvasSize(*canvas);

    TH1 *first = histList.front();

    gsl::owner<TPad *> padMain = createMainPad(size, ratio, logX, logY, Quantity::Run);
    gsl::owner<TPad *> padRatio = createRatioPadBottom(size, ratio, logX, logY, Quantity::Run);

    padMain->cd();

    double maxValue{DBL_MIN};
    double minValue{DBL_MAX};
    for (TH1 *h : histList) {
        h->SetMarkerSize(MARKER_SIZE);

        for (int i = 1; i <= h->GetNbinsX(); i++) {
            if (h->GetBinContent(i) == 0) {
                continue;
            }

            maxValue = std::max(h->GetBinContent(i) + h->GetBinError(i), maxValue);
            minValue = std::min(h->GetBinContent(i) - h->GetBinError(i), minValue);
        }
    }

    if (autoAxis) {
        if (logY) {
            if (autoAxisMin) {
                minValue = getPlotLogMin(minValue);
            } else {
                minValue = PLOT_DEFAULT_RANGE_LOG_MIN;
            }
            maxValue = getPlotLogMax(maxValue);
        } else {
            if (autoAxisMin) {
                minValue = getPlotLinearMin(minValue);
            } else {
                minValue = 0;
            }
            maxValue = getPlotLinearMax(maxValue);
        }

        first->SetMinimum(minValue);
        first->SetMaximum(maxValue);
    }

    setupMainAxis(first->GetXaxis(), first->GetYaxis(), Xtitle, Ytitle, size, ratio, logX, logY, maxValue);

    for (TH1 *h : histList) {
        if (!plotMode.empty()) {
            h->Draw((plotMode + " same").c_str());
        } else {
            h->Draw("same");
        }
    }

    redrawBorder(padMain);

    if (ratio == Ratio::Disabled) {
        return;
    }

    const double xmin = first->GetBinLowEdge(first->GetXaxis()->GetFirst());
    const double xmax = first->GetBinLowEdge(first->GetXaxis()->GetLast() + 1);

    padRatio->cd();

    TH1 *frameRatio = padRatio->DrawFrame(xmin, ratioMin, xmax, ratioMax, "Pull");
    if (first->GetYaxis()->TestBit(disableMaxThresholdBit)) {
        frameRatio->GetYaxis()->SetBit(disableMaxThresholdBit);
    }
    setupFrameForRatio(frameRatio, Xtitle, "Pull", size, ratio, Ratio::BottomPad, ratioMin, ratioMax, -1, logX, logY, maxValue);

    if (plotMode.empty() || plotMode.find("hist") != std::string::npos) {
        gsl::owner<TLine *> line{};
        line = new TLine(xmin, 1, xmax, 1);
        line->SetLineColor(first->GetLineColor());
        line->SetLineWidth(first->GetLineWidth());
        gPad->RedrawAxis("g");
        line->Draw();
    }

    for (TH1 *h : histList) {
        if (h == first) {
            continue;
        }

        auto *hr = dynamic_cast<TH1 *>(h->Clone());
        hr->SetMarkerSize(MARKER_SIZE);
        hr->SetMarkerColor(BaseColor::Black);
        hr->SetLineColor(BaseColor::Black);
        hr->Add(first, -1);

        for (int i = 1; i <= hr->GetNbinsX(); i++) {
            const double value = hr->GetBinContent(i);
            const double err = hr->GetBinError(i);

            if (first->GetBinContent(i) == 0 || h->GetBinContent(i) == 0 || err == 0) {
                hr->SetBinContent(i, 0);
                hr->SetBinError(i, 0);
            } else {
                hr->SetBinContent(i, value / err);
                hr->SetBinError(i, 1.0);
            }
        }

        if (!plotMode.empty()) {
            hr->Draw((plotMode + " same").c_str());
        } else {
            hr->Draw("same");
        }
    }

    redrawBorder(padRatio);

    padMain->cd();
}

void draw1DRatio(TCanvas *canvas,
                 const std::vector<TH1 *> &histList,
                 TGraphAsymmErrors *uncertaintyBand,
                 const std::string &Xtitle,
                 const std::string &Ytitle,
                 const std::string &Rtitle,
                 float ratioMin,
                 float ratioMax,
                 bool logX,
                 bool logY)
{
    canvas->cd();
    const PlotSize::Type size = getCanvasSize(*canvas);

    TH1 *first = histList.front();

    gsl::owner<TPad *> padMain = createMainPad(size, Ratio::Normal, logX, logY, Quantity::Run);
    gsl::owner<TPad *> padRatio = createRatioPadBottom(size, Ratio::Normal, logX, logY, Quantity::Run);

    padMain->cd();

    setupMainAxis(first->GetXaxis(), first->GetYaxis(), Xtitle, Ytitle, size, Ratio::Normal, logX, logY);

    first->Draw("P0EX0");
    if (uncertaintyBand != nullptr) {
        uncertaintyBand->Draw("E3");
    }
    for (TH1 *h : histList) {
        h->SetMarkerSize(MARKER_SIZE);
        if (h == first) {
            continue;
        }

        if (uncertaintyBand != nullptr) {
            h->Draw("same hist P0");
        } else {
            h->Draw("same hist P0EX0");
        }
    }
    first->Draw("same P0EX0");

    const double xmin = histList.front()->GetBinLowEdge(histList.front()->GetXaxis()->GetFirst());
    const double xmax = histList.front()->GetBinLowEdge(histList.front()->GetXaxis()->GetLast() + 1);

    redrawBorder(padMain);

    padRatio->cd();

    TH1 *frameRatio = padRatio->DrawFrame(xmin, ratioMin, xmax, ratioMax, Rtitle.c_str());
    if (first->GetYaxis()->TestBit(disableMaxThresholdBit)) {
        frameRatio->GetYaxis()->SetBit(disableMaxThresholdBit);
    }
    setupFrameForRatio(frameRatio, Xtitle, Rtitle, size, Ratio::Normal, Ratio::BottomPad, ratioMin, ratioMax, -1, logX, logY);

    if (uncertaintyBand != nullptr) {
        TGraphAsymmErrors *relativeUncertaintyBand = divideTGraphErrorsWithTH1(uncertaintyBand, histList.front()).release();
        relativeUncertaintyBand->Draw("sameE3");
        relativeUncertaintyBand->SetFillStyle(uncertaintyBand->GetFillStyle());
        relativeUncertaintyBand->SetFillColor(uncertaintyBand->GetFillColor());
    }

    for (TH1 *h : histList) {
        if (h == first) {
            continue;
        }

        auto *hr = dynamic_cast<TH1 *>(h->Clone());
        hr->SetMarkerSize(MARKER_SIZE);
        hr->Divide(histList.front());
        hr->SetMaximum(ratioMax);
        if (uncertaintyBand != nullptr) {
            hr->Draw("same hist P0");
        } else {
            for (int i = 1; i <= hr->GetNbinsX(); i++) {
                hr->SetBinError(i, std::sqrt((h->GetBinError(i) * h->GetBinError(i)) + (histList.front()->GetBinError(i) * histList.front()->GetBinError(i))) / histList.front()->GetBinContent(i));
            }
            hr->Draw("same hist P0EX0");
        }
    }

    redrawBorder(padRatio);

    padMain->cd();
}

} // namespace TNAnalysis
