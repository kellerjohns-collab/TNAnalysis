#include "plot/Elements.h"

#include "common/Constants.h"
#include "common/Quantity.h"
#include "common/QuantityRange.h"
#include "common/enums/Colors.h"
#include "common/enums/Plotting.h"
#include "common/histograms/H1D.h"
#include "common/histograms/Helpers.h"
#include "plot/Plot.h"
#include "plot/PlotConstants.h"

#include <TArrow.h>
#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <THStack.h>
#include <TLatex.h>
#include <TLegend.h>
#include <TLine.h>
#include <TMultiGraph.h>
#include <TPad.h>

#include <gsl/pointers>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace TNAnalysis
{

Coordinates drawLegend(TCanvas *canvas,
                       const std::vector<TH1 *> &histList,
                       float x,
                       float y,
                       int columns,
                       bool wide)
{
    return drawLegend(canvas, histList, Legend::Points, x, y, columns, Ratio::Disabled, wide);
}

Coordinates drawLegend(TCanvas *canvas,
                       const std::vector<TH1 *> &histList,
                       Legend::Type type,
                       float x,
                       float y,
                       int columns,
                       Ratio::Type ratio,
                       bool wide,
                       TGraphAsymmErrors *uncertaintyBand,
                       float size)
{
    canvas->cd(1);

    const float sizeR = getRatioCoefficient(ratio, Ratio::MainPad) * getPlotTextCoefficient(getCanvasSize(*canvas));
    const float sizeT = getRatioCoefficient(ratio, Ratio::MainPad) / getPlotTextCoefficient(getCanvasSize(*canvas));

    std::string plotStyle;
    switch (type) {
    case Legend::Points:
        if (uncertaintyBand != nullptr) {
            plotStyle = "p";
        } else {
            plotStyle = "ep";
        }
        break;
    case Legend::Line:
        plotStyle = "L";
        break;
    case Legend::Fill:
        plotStyle = "F";
        break;
    case Legend::Systematics:
        plotStyle = "lE";
        break;
    }

    if (x == -1) {
        x = DEFAULT_LEGEND_X;
    }
    if (y == -1) {
        y = (DEFAULT_LEGEND_Y - (1.F - sizeR)) / sizeR;
    }

    const float lineSize = LEGEND_LINE_SIZE / sizeT;
    if (size == -1) {
        size = TEXT_SIZE_SMALLER / sizeT;
    }

    float height = lineSize * static_cast<float>(histList.size() + (columns == 2 ? histList.size() % 2 : 0) + (uncertaintyBand != nullptr ? 1 : 0));
    float xmax = x + (wide ? DEFAULT_LEGEND_WIDTH_WIDE : DEFAULT_LEGEND_WIDTH);
    if (columns == 2) {
        height /= 2;
        x -= 0.135;    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        xmax += 0.035; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    gsl::owner<TLegend *> legend{};
    legend = new TLegend(x, y - height, xmax, y);
    if (columns != 0) {
        legend->SetNColumns(columns);
        if (wide) {
            legend->SetColumnSeparation(DEFAULT_LEGEND_SEPARATION_WIDE);
        }
    }
    legend->SetBorderSize(0);
    legend->SetFillColor(0);
    legend->SetFillStyle(0);
    legend->SetTextSize(size);
    legend->SetTextFont(DEFAULT_FONT);

    if (type == Legend::Systematics && uncertaintyBand != nullptr) {
        legend->AddEntry(uncertaintyBand, uncertaintyBand->GetTitle(), "lF");
    }

    for (TH1 *hist : histList) {
        if (type == Legend::Systematics && hist == histList.front()) {
            continue;
        }
        legend->AddEntry(hist, hist->GetTitle(), plotStyle.c_str());
    }

    if (type != Legend::Systematics && uncertaintyBand != nullptr) {
        legend->AddEntry(uncertaintyBand, uncertaintyBand->GetTitle(), "lF");
    }

    legend->Draw();

    return {x, y - height, xmax, y};
}

Coordinates drawLegend(TCanvas *canvas,
                       const std::vector<TGraphAsymmErrors *> &graphList,
                       const std::vector<TH1 *> &histList,
                       const std::vector<std::string> &options,
                       float x,
                       float y,
                       int columns,
                       Ratio::Type ratio,
                       bool wide,
                       float size)
{
    canvas->cd(1);

    const float sizeR = getRatioCoefficient(ratio, Ratio::MainPad) * getPlotTextCoefficient(getCanvasSize(*canvas));
    const float sizeT = getRatioCoefficient(ratio, Ratio::MainPad) / getPlotTextCoefficient(getCanvasSize(*canvas));

    if (x == -1) {
        x = DEFAULT_LEGEND_X;
    }
    if (y == -1) {
        y = (DEFAULT_LEGEND_Y - (1.F - sizeR)) / sizeR;
    }

    const float lineSize = LEGEND_LINE_SIZE / sizeT;
    if (size == -1) {
        size = TEXT_SIZE_SMALLER / sizeT;
    }

    const size_t count = graphList.size() + histList.size();
    float height = lineSize * static_cast<float>(count);
    float xmax = x + (wide ? DEFAULT_LEGEND_WIDTH_WIDE : DEFAULT_LEGEND_WIDTH);
    if (columns == 2) {
        height /= 2;
        x -= 0.135;    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        xmax += 0.035; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    gsl::owner<TLegend *> legend{};
    legend = new TLegend(x, y - height, xmax, y);
    if (columns != 0) {
        legend->SetNColumns(columns);
        if (wide) {
            legend->SetColumnSeparation(DEFAULT_LEGEND_SEPARATION_WIDE);
        }
    }
    legend->SetBorderSize(0);
    legend->SetFillColor(0);
    legend->SetFillStyle(0);
    legend->SetTextSize(size);
    legend->SetTextFont(DEFAULT_FONT);

    for (size_t i{}; i < graphList.size(); i++) {
        if (options[i] == "hist") {
            for (TH1 *hist : histList) {
                legend->AddEntry(hist, hist->GetTitle(), "l");
            }
            continue;
        }
        legend->AddEntry(graphList[i], graphList[i]->GetTitle(), options[i].c_str());
    }

    legend->Draw();

    return {x, y - height, xmax, y};
}

Coordinates drawLegend(TCanvas *canvas,
                       TMultiGraph *graph,
                       const std::vector<TGraphAsymmErrors *> &graphs,
                       const std::vector<std::string> &options,
                       float x,
                       float y,
                       int columns)
{
    const float sizeT = 1.F / getPlotTextCoefficient(getCanvasSize(*canvas));

    auto *pad = dynamic_cast<TPad *>(canvas->cd(1));

    if (x == -1) {
        x = DEFAULT_LEGEND_X;
    }
    if (y == -1) {
        y = DEFAULT_LEGEND_Y;
    }

    const float lineSize = LEGEND_LINE_SIZE / sizeT;
    const float size = TEXT_SIZE_SMALLER / sizeT;
    const float count = !graphs.empty() ? static_cast<float>(graphs.size()) : static_cast<float>(graph->GetListOfGraphs()->GetSize());

    float height = lineSize * count;
    float xmax = x + DEFAULT_LEGEND_WIDTH;
    if (columns == 2) {
        height /= 2;
        x -= 0.135;    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        xmax += 0.035; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    gsl::owner<TLegend *> legend{};
    if (!graphs.empty()) {
        legend = new TLegend(x, y - height, xmax, y);
        for (size_t i = 0; i < graphs.size(); i++) {
            legend->AddEntry(graphs[i], graphs[i]->GetTitle(), options[i].c_str());
        }
    } else {
        legend = static_cast<gsl::owner<TLegend *>>(pad->BuildLegend(x, y - height, xmax, y)); // NOLINT(readability-redundant-casting)
    }
    if (columns != 0) {
        legend->SetNColumns(columns);
    }
    legend->SetBorderSize(0);
    legend->SetFillColor(0);
    legend->SetFillStyle(0);
    legend->SetTextSize(size);
    legend->SetTextFont(DEFAULT_FONT);
    legend->Draw();

    return {x, y - height, xmax, y};
}

Coordinates drawLegend(const Histograms::H1D &hist,
                       const std::unique_ptr<TCanvas> &canvas,
                       Publication::Type publication,
                       const std::unordered_map<std::string, std::unique_ptr<THStack>> &predictions,
                       const std::unique_ptr<TH1> &data,
                       const std::vector<std::unique_ptr<TH1>> &signalHists,
                       const std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> &uncertaintyBands,
                       const std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> &expectedBands,
                       const std::vector<std::string> &alternatives,
                       const std::unordered_map<std::string, std::string> &alternativesSuffixes,
                       float x,
                       float y)
{
    canvas->cd(1);

    const std::string &firstAlternative = alternatives.front();
    const int predictionsCount = predictions.at(firstAlternative) != nullptr ? predictions.at(firstAlternative)->GetStack()->GetEntries() : 0;

    Ratio::Type ratio = hist.ratio;
    if (hist.quantity == Quantity::YieldSpecial) {
        ratio = Ratio::Large;
    }
    const float sizeR = getRatioCoefficient(ratio, Ratio::MainPad) * getPlotTextCoefficient(getCanvasSize(*canvas));
    const float sizeT = getRatioCoefficient(ratio, Ratio::MainPad) / getPlotTextCoefficient(getCanvasSize(*canvas));
    const float lineSize = LEGEND_LINE_SIZE / sizeT;

    if (x == -1) {
        x = DEFAULT_LEGEND_X;
    }
    if (y == -1) {
        y = (DEFAULT_LEGEND_Y - (1.F - sizeR)) / sizeR;
        if (Publication::isLongLabel(publication)) {
            y -= lineSize * 1.25F; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        }
    }

    float xmax = x + DEFAULT_LEGEND_WIDTH;
    float xmax_s = xmax;

    const size_t items = (predictions.at(firstAlternative) != nullptr ? predictions.at(firstAlternative)->GetStack()->GetEntries() : 0)
                         + (predictions.size() > 1 ? predictions.size() - 1 : 0)
                         + (data != nullptr ? 1 : 0)
                         + (expectedBands.at(firstAlternative) != nullptr ? alternatives.size() : 0)
                         + (uncertaintyBands.at(firstAlternative) != nullptr ? alternatives.size() : 0);
    float height = lineSize * static_cast<float>(items);
    if (hist.legendColumns == 2) {
        height = lineSize * std::ceil(static_cast<float>(items) / 2);
        x -= 0.15;    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        xmax += 0.02; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        xmax_s = x + DEFAULT_LEGEND_WIDTH;
    }

    gsl::owner<TLegend *> legend{};
    legend = new TLegend(x, y - height, xmax, y);
    if (hist.legendColumns != 0) {
        legend->SetNColumns(hist.legendColumns);
    }
    legend->SetBorderSize(0);
    legend->SetFillColor(0);
    legend->SetFillStyle(0);
    legend->SetTextSize(TEXT_SIZE_SMALLER / sizeT);
    legend->SetTextFont(DEFAULT_FONT);

    if (data != nullptr) {
        legend->AddEntry(data.get(), data->GetTitle(), "EP");
    }

    if (predictionsCount > 1) {
        for (size_t j = 1; j < alternatives.size(); j++) {
            if (predictions.at(alternatives[j]) != nullptr) {
                for (int i = predictions.at(alternatives[j])->GetStack()->GetEntries() - 1; i >= 0; i--) {
                    auto *hist = dynamic_cast<TH1 *>(predictions.at(alternatives[j])->GetStack()->At(i));
                    const std::string name = hist->GetName();
                    if (name.find(alternatives[j]) != std::string::npos) {
                        legend->AddEntry(hist, hist->GetTitle(), "F");
                    }
                }
            }
        }

        if (predictions.at(firstAlternative) != nullptr) {
            for (int i = predictions.at(firstAlternative)->GetStack()->GetEntries() - 1; i >= 0; i--) {
                auto *hist = dynamic_cast<TH1 *>(predictions.at(firstAlternative)->GetStack()->At(i));
                legend->AddEntry(hist, hist->GetTitle(), "F");
            }
        }
    }

    for (const std::string &alternative : alternatives) {
        const std::unique_ptr<TGraphAsymmErrors> &band = expectedBands.at(alternative);
        if (band != nullptr) {
            std::string label = band->GetTitle();
            if (alternatives.size() > 1) {
                if (predictionsCount == 1) {
                    auto *hist = dynamic_cast<TH1 *>(predictions.at(alternative)->GetStack()->Last());
                    label = hist->GetTitle();
                } else {
                    label = "Exp. " + alternativesSuffixes.at(alternative);
                }
            }
            legend->AddEntry(band.get(), label.c_str(), "lE");
        }
    }

    for (const std::string &alternative : alternatives) {
        const std::unique_ptr<TGraphAsymmErrors> &band = uncertaintyBands.at(alternative);
        if (band != nullptr) {
            std::string label = band->GetTitle();
            if (alternatives.size() > 1) {
                if (predictionsCount == 1) {
                    auto *hist = dynamic_cast<TH1 *>(predictions.at(alternative)->GetStack()->Last());
                    label = hist->GetTitle();
                } else {
                    label = "Unc. " + alternativesSuffixes.at(alternative);
                }
            }
            legend->AddEntry(band.get(), label.c_str(), "lF");
        }
    }

    if (!signalHists.empty() && !hist.legendSignalLeft) {
        drawLegendSignal(hist, canvas, signalHists, x, xmax_s, y - height);
    }

    legend->Draw();

    return {x, y - height, xmax, y};
}

Coordinates drawLegendSignal(const Histograms::H1D &hist,
                             const std::unique_ptr<TCanvas> &canvas,
                             const std::vector<std::unique_ptr<TH1>> &signalHists,
                             float xmin,
                             float xmax,
                             float y)
{
    canvas->cd(1);

    const Ratio::Type ratio = hist.ratio;
    const float sizeR = getRatioCoefficient(ratio, Ratio::MainPad) * getPlotTextCoefficient(getCanvasSize(*canvas));
    const float sizeT = getRatioCoefficient(ratio, Ratio::MainPad) / getPlotTextCoefficient(getCanvasSize(*canvas));

    if (xmin == -1) {
        xmin = DEFAULT_LEGEND_X;
    }
    if (xmax == -1) {
        xmax = xmin + DEFAULT_LEGEND_WIDTH;
    }
    if (y == -1) {
        y = (DEFAULT_LEGEND_Y - (1.F - sizeR)) / sizeR;
    }

    const float lineSize = LEGEND_LINE_SIZE / sizeT;
    const float height = static_cast<float>(signalHists.size()) * lineSize;

    gsl::owner<TLegend *> legend{};
    legend = new TLegend(xmin, y - height, xmax, y);
    legend->SetBorderSize(0);
    legend->SetFillColor(0);
    legend->SetFillStyle(0);
    legend->SetTextSize(TEXT_SIZE_SMALLER / sizeT);
    legend->SetTextFont(DEFAULT_FONT);

    for (const std::unique_ptr<TH1> &s : signalHists) {
        legend->AddEntry(s.get(), s->GetTitle(), "l");
    }

    legend->Draw();

    return {xmin, y - height, xmax, y};
}

void drawLabel(const std::string &text,
               float x,
               float y,
               float size,
               int16_t color)
{
    TLatex l;
    l.SetNDC();
    l.SetTextFont(DEFAULT_FONT);
    l.SetTextColor(color);
    l.SetTextSize(size);
    l.DrawLatex(x, y, text.c_str());
}

Coordinates drawLabels(Ratio::Type ratio,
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
    canvas->cd(1);
    const PlotSize::Type size = getCanvasSize(*canvas);
    float sizeC = getPlotSizeCoefficient(size);
    if (sizeC != 1) {
        sizeC *= 1.1; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }
    const float sizeR = getRatioCoefficient(ratio, Ratio::MainPad) * getPlotTextCoefficient(getCanvasSize(*canvas));
    const float sizeT = getRatioCoefficient(ratio, Ratio::MainPad) / getPlotTextCoefficient(getCanvasSize(*canvas));

    if (x == -1) {
        x = DEFAULT_LABEL_X * sizeC;
    }

    if (y == -1) {
        y = (DEFAULT_LABEL_Y - (1.F - sizeR)) / sizeR;
    } else if (y < -1) { // default lower case
        y = (DEFAULT_LABEL_Y_BOTTOM - (1.F - sizeR)) / sizeR;
    }

    const float spacing = LABEL_LINE_SIZE / sizeT;

    std::stringstream label;
    if (sqrtS != 0) {
        label << "#sqrt{s} = " << sqrtS << " TeV";

        if (LuminosityFull > 0) {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            const double l = std::round(LuminosityFull / 1000);
            label << ", " << l << " fb^{-1}";
        }
    }

    TLatex A;
    A.SetNDC();
    A.SetTextFont(ATLAS_FONT);
    A.SetTextSize(TEXT_SIZE_TITLE / sizeT);
    A.SetTextColor(color);

    int k{};
    if (publication != Publication::NoLabel) {
        k++;
        A.DrawLatex(x, y, "ATLAS");
        // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
        const float sizeL = (ratio == Ratio::Large ? TEXT_ATLAS_LARGER : ratio == Ratio::Disabled ? TEXT_ATLAS
                                                                                                  : TEXT_ATLAS_FOR_RATIO);
        drawLabel(Publication::label(publication), x + (sizeL * sizeC), y, A.GetTextSize(), color);
    }

    if (!label.str().empty()) {
        drawLabel(label.str(), x, y - (spacing * static_cast<float>(k)), A.GetTextSize(), color);
        k++;
    }

    if (!extra.empty()) {
        drawLabel(extra, x, y - (spacing * static_cast<float>(k)), A.GetTextSize(), color);
        k++;
    }

    if (!extra2.empty()) {
        drawLabel(extra2, x, y - (spacing * static_cast<float>(k)), A.GetTextSize(), color);
        k++;
    }

    if (!extra3.empty()) {
        drawLabel(extra3, x, y - (spacing * static_cast<float>(k)), A.GetTextSize(), color);
        k++;
    }

    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    return {x, y - (spacing * static_cast<float>(k)) + (0.75 * spacing), x, y - (static_cast<float>(k - 1) * spacing)};
}

Coordinates drawLabels2D(TCanvas *canvas,
                         Publication::Type publication,
                         const std::string &extra,
                         const std::string &extra2,
                         float sqrtS,
                         int16_t color,
                         float x,
                         float y)
{
    canvas->cd(1);
    const PlotSize::Type size = getCanvasSize(*canvas);
    float sizeC = getPlotSizeCoefficient(size);
    if (sizeC != 1) {
        sizeC *= 1.1; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    if (x == -1) {
        x = DEFAULT_LABEL_X_2D * sizeC;
    }
    if (y == -1) {
        y = DEFAULT_LABEL_Y_2D * sizeC;
    }

    const float spacing = LABEL_LINE_SIZE;

    std::stringstream label;
    if (sqrtS != 0) {
        label << "#sqrt{s} = " << sqrtS << " TeV";

        if (LuminosityFull > 0) {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            const double l = std::round(LuminosityFull / 1000);
            label << ", " << l << " fb^{-1}";
        }
    }

    TLatex A;
    A.SetNDC();
    A.SetTextFont(ATLAS_FONT);
    A.SetTextSize(TEXT_SIZE_TITLE);
    A.SetTextColor(color);

    int k{};
    if (publication != Publication::NoLabel) {
        k++;
        A.DrawLatex(x, y, "ATLAS");
        const float sizeL = TEXT_ATLAS;
        drawLabel(Publication::label(publication), x + (sizeL * sizeC), y, A.GetTextSize(), color);
    }

    if (!label.str().empty()) {
        drawLabel(label.str(), x, y - (spacing * static_cast<float>(k)), A.GetTextSize(), color);
    }

    const float sizeL = TEXT_OFFSET_2D;
    if (!extra.empty()) {
        drawLabel(extra, x + (sizeL * sizeC), y - (spacing * static_cast<float>(k)), A.GetTextSize(), color);
    }
    if (!extra2.empty()) {
        drawLabel(extra2, x + (sizeL * sizeC), y - (spacing * static_cast<float>(k - 1)), A.GetTextSize(), color);
    }

    if (!label.str().empty() || !extra.empty()) {
        k++;
    }

    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    return {x, y - (spacing * static_cast<float>(k)) + (0.75 * spacing), x, y - (static_cast<float>(k - 1) * spacing)};
}

void drawLabelsRatio(TCanvas *canvas,
                     const std::string &label,
                     int16_t color,
                     float x,
                     float y)
{
    canvas->cd(0);

    if (x == -1) {
        x = DEFAULT_LABEL_X;
    }
    if (y == -1) {
        y = DEFAULT_LABEL_Y_FOR_RATIO;
    }

    drawLabel(label, x, y, TEXT_SIZE_FOR_RATIO, color);
}

void plotN1Threshold(const Histograms::H1D &hist,
                     const Histograms::Options &options,
                     const std::unique_ptr<TCanvas> &canvas,
                     const std::vector<Quantity::Range> &nominalRanges)
{
    auto *padRatioBottom = dynamic_cast<TPad *>(canvas->GetPrimitive("padRatio"));
    auto *padRatioMiddle = dynamic_cast<TPad *>(canvas->GetPrimitive("padRatioMiddle"));
    auto *padMain = dynamic_cast<TPad *>(canvas->GetPrimitive("padMain"));

    for (TPad *pad : {padRatioBottom, padRatioMiddle, padMain}) {
        if (pad == nullptr) {
            continue;
        }

        const bool isRatio = pad != padMain;
        pad->cd();
        for (const Quantity::Range &range : nominalRanges) {
            const std::string variable = Quantity::name(range.quantity);
            std::string query = "_minus_";
            query.append(variable).append("_").append(variable);
            if (hist.name.find(query) != std::string::npos) {
                for (double cutValue : {range.lower, range.upper}) {
                    if ((cutValue != 0 || Quantity::isInteger(hist.quantity)) && std::isfinite(cutValue)) {
                        const bool upper = cutValue == range.upper;
                        if (Quantity::isInteger(hist.quantity)) {
                            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                            cutValue += upper ? 0.5 : -0.5;
                        }

                        double ymin = pad->GetUymin();
                        double ymax = pad->GetUymax();
                        if (pad->GetLogy() != 0) {
                            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                            ymin = std::pow(10, ymin);
                            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                            ymax = std::pow(10, ymax);
                        }

                        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        const double arrowYFraction = isRatio ? 0.8 : 0.7;
                        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        const double arrowY = (hist.logy && !isRatio) ? std::pow(10, std::log10(ymin) + ((std::log10(ymax) - std::log10(ymin)) * arrowYFraction)) : ymin + ((ymax - ymin) * arrowYFraction);

                        gsl::owner<TLine *> cutLine{};
                        cutLine = new TLine(cutValue, ymin, cutValue, arrowY);
                        cutLine->SetLineColor(BaseColor::Red);
                        cutLine->SetLineWidth(3);
                        cutLine->Draw();

                        gsl::owner<TArrow *> arrow{};
                        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        const double arrowSize = hist.logx ? std::pow(hist.binEdges(options).back() / hist.binEdges(options).front(), 0.05) : (hist.binEdges(options).back() - hist.binEdges(options).front()) * 0.05;
                        if (upper) {
                            arrow = new TArrow(cutValue, arrowY, hist.logx ? cutValue / arrowSize : cutValue - arrowSize, arrowY, ARROW_SIZE, "=>");
                        } else {
                            arrow = new TArrow(cutValue, arrowY, hist.logx ? cutValue * arrowSize : cutValue + arrowSize, arrowY, ARROW_SIZE, "=>");
                        }

                        if (arrow != nullptr) {
                            arrow->SetFillColor(BaseColor::Red);
                            arrow->SetLineColor(BaseColor::Red);
                            arrow->SetLineWidth(3);
                            arrow->Draw();
                        }
                    }
                }
            }
        }
    }
}

} // namespace TNAnalysis
