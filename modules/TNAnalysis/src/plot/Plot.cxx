#include "plot/Plot.h"

#include "common/Quantity.h"
#include "common/enums/Colors.h"
#include "common/enums/Plotting.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "plot/PlotConstants.h"

#include <TAxis.h>
#include <TCanvas.h>
#include <TH1.h>
#include <TPad.h>

#include <gsl/pointers>

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

namespace
{
constexpr float CENTI = 0.01;
constexpr float DECI = 0.1;
constexpr float DECA = 10;
constexpr float HECTO = 100;
constexpr float KILO = 1000;
} // namespace

namespace TNAnalysis
{

bool axisInsideTreshold(double maxValue,
                        TAxis *axis)
{
    if (axis != nullptr && axis->TestBit(disableMaxThresholdBit)) {
        return false;
    }

    if (axis != nullptr && axis->TestBit(higherMaxThresholdBit)) {
        if (maxValue > TITLE_OFFSET_THRESHOLD_HIGH) {
            return true;
        }
    }

    return maxValue > TITLE_OFFSET_THRESHOLD_HIGH;
}

double getPlotLinearMin(double min,
                        float factor)
{
    if (min < DECI) {
        return std::floor(min / CENTI * factor) * CENTI;
    }
    if (min < 1) {
        return std::floor(min / DECI * factor) * DECI;
    }
    if (min / DECA < 1) {
        return std::floor(min * factor);
    }
    if (min / HECTO < 1) {
        return std::floor(min / DECA * factor) * DECA;
    }
    if (min / KILO < 1) {
        return std::floor(min / HECTO * factor) * HECTO;
    }

    return std::floor(min / KILO * factor) * KILO;
}

double getPlotLinearMax(double max,
                        float factor)
{
    if (max < DECI) {
        return std::ceil(max / CENTI * factor) * CENTI;
    }
    if (max < 1) {
        return std::ceil(max / DECI * factor) * DECI;
    }
    if (max / DECA < 1) {
        return std::ceil(max * factor);
    }
    if (max / HECTO < 1) {
        return std::ceil(max / DECA * factor) * DECA;
    }
    if (max / KILO < 1) {
        return std::ceil(max / HECTO * factor) * HECTO;
    }

    return std::ceil(max / KILO * factor) * KILO;
}

double getPlotLogMin(double min,
                     float offset)
{
    const float exponent = std::floor(std::log10(min));
    if (exponent < -1) {
        return std::pow(DECA, exponent + std::max(0., offset - 1.));
    }
    return std::pow(DECA, exponent + offset);
}

double getPlotLogMax(double max,
                     float offset)
{
    const float exponent = std::ceil(std::log10(max));
    if (exponent < 4) {
        return std::pow(DECA, exponent + std::max(0., offset - 1.));
    }

    return std::pow(DECA, exponent + offset);
}

double getMinValue(const std::vector<TH1 *> &histList)
{
    double minValue{DBL_MAX};
    for (TH1 *h : histList) {
        for (int i = 1; i <= h->GetNbinsX(); i++) {
            minValue = std::min(std::abs(h->GetBinContent(i)), minValue);
        }
    }
    return minValue;
}

double getMaxValue(const std::vector<TH1 *> &histList)
{
    double maxValue{};
    for (TH1 *h : histList) {
        for (int i = 1; i <= h->GetNbinsX(); i++) {
            maxValue = std::max(std::abs(h->GetBinContent(i)), maxValue);
        }
    }
    return maxValue;
}

double getMaxRatio(const std::vector<TH1 *> &histList)
{
    double maxRatio{};
    for (TH1 *h : histList) {
        if (h == histList.front()) {
            continue;
        }

        for (int i = 1; i <= h->GetNbinsX(); i++) {
            maxRatio = std::max((std::abs(histList.front()->GetBinContent(i) - h->GetBinContent(i)) / histList.front()->GetBinContent(i)) + 1, maxRatio);
        }
    }
    return maxRatio;
}

gsl::owner<TPad *> createMainPad(PlotSize::Type size,
                                 Ratio::Type ratio,
                                 bool logX,
                                 bool logY,
                                 Quantity::Type quantity,
                                 bool hasLabels)
{
    gsl::owner<TPad *> padMain{};
    const float sizeC = getPlotSizeCoefficient(size);
    const float sizeT = getPlotTextCoefficient(size);
    if (ratio != Ratio::Disabled) {
        const float sizeR = getRatioSize(ratio, Ratio::MainPad);
        const float buffer = getRatioBufferSize(ratio);

        padMain = new TPad("padMain", "up", 0., sizeR - buffer, 1., 1.);
        if (ratio == Ratio::NormalRectangle) {
            padMain->SetTopMargin(PAD_MARGIN_TOP_RECTANGLE);
        } else if (ratio == Ratio::Double) {
            padMain->SetTopMargin(PAD_MARGIN_TOP_RATIO_DOUBLE / sizeT);
        } else {
            padMain->SetTopMargin(PAD_MARGIN_TOP_RATIO / sizeT);
        }
        padMain->SetBottomMargin(PAD_MARGIN_BOTTOM_RATIO + (buffer / (1.F - sizeR + buffer)));
    } else {
        float marginScale = hasLabels ? MARGIN_VERTICAL_SCALE : 1.F;
        marginScale *= sizeT;
        padMain = new TPad("padMain", "up", 0, 0, 1, 1);
        padMain->SetTopMargin(PAD_MARGIN_TOP / sizeT);
        padMain->SetBottomMargin(PAD_MARGIN_BOTTOM * marginScale);

        if (Quantity::isLabelled(quantity)) {
            padMain->SetBottomMargin(PAD_MARGIN_SPECIAL);
            padMain->SetRightMargin(PAD_MARGIN_SPECIAL * sizeC);
        }
    }

    padMain->SetLeftMargin(PAD_MARGIN_LEFT * sizeC);
    padMain->SetRightMargin(PAD_MARGIN_RIGHT * sizeC);

    if (logX) {
        padMain->SetLogx();
    }
    if (logY) {
        padMain->SetLogy();
    }
    padMain->SetFillStyle(FillStyle::Empty);
    padMain->Draw();

    return padMain;
}

gsl::owner<TPad *> createRatioPadMiddle(PlotSize::Type size,
                                        Ratio::Type ratio,
                                        bool logX,
                                        bool /* logY */,
                                        Quantity::Type /* quantity */,
                                        bool /* hasLabels */)
{
    gsl::owner<TPad *> padRatio{};
    if (ratio == Ratio::Double) {
        const float sizeC = getPlotSizeCoefficient(size);
        const float sizeR = getRatioSize(ratio, Ratio::MiddlePad);
        const float sizeRB = getRatioSize(ratio, Ratio::BottomPad);
        const float buffer = getRatioBufferSize(ratio);

        padRatio = new TPad("padRatioMiddle", "middle", 0.0, sizeRB - buffer, 1.0, sizeRB + sizeR + buffer);
        padRatio->SetTopMargin(RATIO_MARGIN_TOP_DOUBLE + (buffer / (sizeR + buffer)));
        padRatio->SetBottomMargin(RATIO_MARGIN_BOTTOM_DOUBLE_MIDDLE + (buffer / (sizeR + buffer)));
        padRatio->SetLeftMargin(PAD_MARGIN_LEFT * sizeC);
        padRatio->SetRightMargin(PAD_MARGIN_RIGHT * sizeC);
        padRatio->SetGridy();
        padRatio->SetFillStyle(FillStyle::Empty);
        if (logX) {
            padRatio->SetLogx();
        }
        padRatio->Draw();
    }

    return padRatio;
}

gsl::owner<TPad *> createRatioPadBottom(PlotSize::Type size,
                                        Ratio::Type ratio,
                                        bool logX,
                                        bool /* logY */,
                                        Quantity::Type /* quantity */,
                                        bool hasLabels)
{
    gsl::owner<TPad *> padRatio{};
    if (ratio != Ratio::Disabled) {
        const float sizeC = getPlotSizeCoefficient(size);
        const float sizeT = getPlotTextCoefficient(size);
        const float sizeR = getRatioSize(ratio, Ratio::BottomPad);
        const float buffer = getRatioBufferSize(ratio);
        float marginScale = hasLabels ? MARGIN_VERTICAL_SCALE : 1.;
        marginScale *= sizeT;

        padRatio = new TPad("padRatio", "down", 0.0, 0.0, 1.0, sizeR + buffer);
        padRatio->SetTopMargin((ratio == Ratio::Double ? RATIO_MARGIN_TOP_DOUBLE : RATIO_MARGIN_TOP) + (buffer / (sizeR + buffer)));
        if (ratio == Ratio::Double) {
            padRatio->SetBottomMargin(RATIO_MARGIN_BOTTOM_DOUBLE_BOTTOM * marginScale);
        } else if (ratio == Ratio::Large) {
            padRatio->SetBottomMargin(RATIO_MARGIN_BOTTOM_LARGE * marginScale);
        } else if (ratio == Ratio::NormalRectangle) {
            padRatio->SetBottomMargin(RATIO_MARGIN_BOTTOM_RECTANGLE * marginScale);
        } else {
            padRatio->SetBottomMargin(RATIO_MARGIN_BOTTOM * marginScale);
        }
        padRatio->SetLeftMargin(PAD_MARGIN_LEFT * sizeC);
        padRatio->SetRightMargin(PAD_MARGIN_RIGHT * sizeC);
        padRatio->SetGridy();
        padRatio->SetFillStyle(FillStyle::Empty);
        if (logX) {
            padRatio->SetLogx();
        }
        padRatio->Draw();
    }

    return padRatio;
}

std::unique_ptr<TCanvas> createCanvas(PlotSize::Type size)
{
    switch (size) {
    case PlotSize::Square:
        return std::make_unique<TCanvas>("canvas", "", CANVAS_WIDTH_SQUARE, CANVAS_HEIGHT_SQUARE);
    case PlotSize::Rectangle:
        return std::make_unique<TCanvas>("canvas", "", CANVAS_WIDTH_RECTANGLE, CANVAS_HEIGHT_RECTANGLE);
    case PlotSize::Wide:
        return std::make_unique<TCanvas>("canvas", "", CANVAS_WIDTH_WIDE, CANVAS_HEIGHT_WIDE);
    }

    return {};
}

PlotSize::Type getCanvasSize(const TCanvas &canvas)
{
    if (canvas.GetWindowWidth() == CANVAS_WIDTH_SQUARE && canvas.GetWindowHeight() == CANVAS_HEIGHT_SQUARE) {
        return PlotSize::Square;
    }
    if (canvas.GetWindowWidth() == CANVAS_WIDTH_RECTANGLE && canvas.GetWindowHeight() == CANVAS_HEIGHT_RECTANGLE) {
        return PlotSize::Rectangle;
    }
    if (canvas.GetWindowWidth() == CANVAS_WIDTH_WIDE && canvas.GetWindowHeight() == CANVAS_HEIGHT_WIDE) {
        return PlotSize::Wide;
    }

    throw RuntimeError("unsupported canvas size " + std::to_string(canvas.GetWindowWidth()) + " " + std::to_string(canvas.GetWindowHeight()), InternalError::NotSupported);
}

float getPlotSizeCoefficient(PlotSize::Type size)
{
    switch (size) {
    case PlotSize::Square:
        return 1;
    case PlotSize::Rectangle:
        return static_cast<float>(CANVAS_HEIGHT_SQUARE) / CANVAS_WIDTH_RECTANGLE;
    case PlotSize::Wide:
        return static_cast<float>(CANVAS_HEIGHT_SQUARE) / CANVAS_WIDTH_WIDE;
    }

    return 1;
}

float getPlotTextCoefficient(PlotSize::Type size)
{
    switch (size) {
    case PlotSize::Square:
        return 1;
    case PlotSize::Rectangle:
        return static_cast<float>(CANVAS_WIDTH_RECTANGLE) / CANVAS_HEIGHT_RECTANGLE;
    case PlotSize::Wide:
        return 1;
    }

    return 1;
}

float getRatioSize(Ratio::Type ratio,
                   Ratio::PadType padType)
{
    switch (ratio) {
    case Ratio::Large:
        return RATIO_SIZE_LARGE;
    case Ratio::NormalRectangle:
        return RATIO_SIZE_RECTANGLE;
    case Ratio::Normal:
        return RATIO_SIZE;
    case Ratio::Double:
        if (padType == Ratio::MainPad) {
            return RATIO_SIZE_DOUBLE_MIDDLE + RATIO_SIZE_DOUBLE_BOTTOM;
        } else if (padType == Ratio::MiddlePad) {
            return RATIO_SIZE_DOUBLE_MIDDLE;
        } else {
            return RATIO_SIZE_DOUBLE_BOTTOM;
        }
    case Ratio::Disabled:
        return 1;
    }

    return 1;
}

float getRatioBufferSize(Ratio::Type ratio)
{
    switch (ratio) {
    case Ratio::NormalRectangle:
        return RATIO_BUFFER_RECTANGLE;
    case Ratio::Normal:
    case Ratio::Large:
        return RATIO_BUFFER;
    case Ratio::Double:
        return RATIO_BUFFER_DOUBLE;
    case Ratio::Disabled:
        return 0.F;
    }

    return 0.F;
}

float getRatioCoefficient(Ratio::Type ratio,
                          Ratio::PadType padType)
{
    if (padType != Ratio::MainPad) {
        switch (ratio) {
        case Ratio::Large:
        case Ratio::Normal:
        case Ratio::NormalRectangle:
        case Ratio::Double:
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return getRatioSize(ratio, padType) + ((padType == Ratio::MiddlePad ? 2.F : 1.F) * getRatioBufferSize(ratio));
        case Ratio::Disabled:
            return 1;
        }
    } else {
        switch (ratio) {
        case Ratio::Large:
        case Ratio::Normal:
        case Ratio::NormalRectangle:
        case Ratio::Double:
            return (1 - getRatioSize(ratio, padType)) + getRatioBufferSize(ratio);
        case Ratio::Disabled:
            return 1;
        }
    }

    return 1;
}

void setupMainAxis(TAxis *x,
                   TAxis *y,
                   const std::string &Xtitle,
                   const std::string &Ytitle,
                   PlotSize::Type size,
                   Ratio::Type ratio,
                   bool logX,
                   bool logY,
                   double maxValue,
                   bool smallRange)
{
    const float sizeC = getPlotSizeCoefficient(size);
    float sizeR = getRatioCoefficient(ratio, Ratio::MainPad);
    sizeR /= getPlotTextCoefficient(size);

    y->SetTitle(Ytitle.c_str());
    if (ratio != Ratio::Disabled) {
        x->SetLabelSize(0);
    } else {
        x->SetLabelSize(TEXT_SIZE / sizeR);
        x->SetLabelOffset(0.003); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        x->SetTitle(Xtitle.c_str());
        x->SetTitleSize(TEXT_SIZE_LARGER / sizeR);
        x->SetTitleOffset(1.05); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    y->SetLabelSize(TEXT_SIZE / sizeR);
    y->SetLabelOffset(LABEL_OFFSET * sizeC * sizeR);
    y->SetTitleSize(TEXT_SIZE_LARGER / sizeR);
    if (!logY && axisInsideTreshold(maxValue, y)) {
        y->SetTitleOffset(TITLE_OFFSET * sizeC * sizeR * TITLE_OFFSET_SCALE);
    } else {
        y->SetTitleOffset(TITLE_OFFSET * sizeC * sizeR);
    }

    if (x->IsAlphanumeric()) {
        x->SetNoExponent(false);
        x->SetMoreLogLabels(false);
        x->SetNdivisions();
        x->SetLabelSize(TEXT_SIZE / sizeR * TEXT_SIZE_VERTICAL_SCALE);
        x->SetLabelOffset(LABEL_OFFSET_VERTICAL / sizeR);
    } else if (logX) {
        x->SetNoExponent(true);
        x->SetMoreLogLabels(true);
        x->SetNdivisions(MORE_DIVISIONS);
    } else {
        x->SetNoExponent(false);
        x->SetMoreLogLabels(false);
        if (smallRange) {
            x->SetNdivisions(5, 10, 0); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        } else {
            x->SetNdivisions();
        }
    }
}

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
                        double maxValue,
                        bool smallRange)
{
    const float sizeC = getPlotSizeCoefficient(size);
    float sizeR = getRatioCoefficient(ratio, padType);
    sizeR /= getPlotTextCoefficient(size);

    if (ratio == Ratio::Double && padType == Ratio::MiddlePad) {
        frame->GetXaxis()->SetLabelSize(0);
    } else {
        frame->GetXaxis()->SetLabelSize(TEXT_SIZE / sizeR);
        frame->GetXaxis()->SetTitleSize(TEXT_SIZE_LARGER / sizeR);
        frame->GetXaxis()->SetTitleOffset(1.0);
        frame->GetXaxis()->SetTitle(Xtitle.c_str());
    }

    frame->GetYaxis()->SetLabelSize(TEXT_SIZE / sizeR);
    if (padType == Ratio::MiddlePad) {
        frame->GetYaxis()->SetTitleSize(TEXT_SIZE / sizeR);
    } else {
        frame->GetYaxis()->SetTitleSize(TEXT_SIZE_LARGER / sizeR);
    }
    if (ymax != -1 && ymax - ymin < RATIO_SMALL_DIFFERENCE) {
        maxValue = DBL_MAX;
    }
    if (!logY && axisInsideTreshold(maxValue, frame->GetYaxis()) && padType != Ratio::MiddlePad) {
        frame->GetYaxis()->SetTitleOffset(TITLE_OFFSET * sizeC * sizeR * TITLE_OFFSET_SCALE);
    } else {
        frame->GetYaxis()->SetTitleOffset(TITLE_OFFSET * sizeC * sizeR);
    }

    frame->GetYaxis()->SetDecimals();
    frame->GetYaxis()->SetTitle(Ytitle.c_str());
    frame->GetYaxis()->CenterTitle();
    if (divisions > 0) {
        frame->GetYaxis()->SetNdivisions(divisions);
    } else {
        frame->GetYaxis()->SetNdivisions(padType == Ratio::MiddlePad ? RATIO_DIVISIONS_MIDDLE : RATIO_DIVISIONS);
    }
    if (ymax != -1) {
        frame->GetYaxis()->SetRangeUser(ymin, ymax);
    }

    if (frame->GetXaxis()->IsAlphanumeric()) {
        frame->GetXaxis()->SetNoExponent(false);
        frame->GetXaxis()->SetMoreLogLabels(false);
        frame->GetXaxis()->SetNdivisions();
        frame->GetXaxis()->SetLabelSize(TEXT_SIZE / sizeR * TEXT_SIZE_VERTICAL_SCALE);
        frame->GetXaxis()->SetLabelOffset(LABEL_OFFSET_VERTICAL / sizeR);
    } else if (logX) {
        frame->GetXaxis()->SetNoExponent(true);
        frame->GetXaxis()->SetMoreLogLabels(true);
        frame->GetXaxis()->SetNdivisions(MORE_DIVISIONS);
    } else {
        frame->GetXaxis()->SetNoExponent(false);
        frame->GetXaxis()->SetMoreLogLabels(false);
        if (smallRange) {
            frame->GetXaxis()->SetNdivisions(5, 10, 0); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        } else {
            frame->GetXaxis()->SetNdivisions();
        }
    }
}

void redrawBorder(TPad *pad)
{
    pad->cd();
    pad->Update();
    pad->RedrawAxis();
}

} // namespace TNAnalysis
