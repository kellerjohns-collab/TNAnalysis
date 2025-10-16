#include "plot/Comparison.h"

#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/enums/Colors.h"
#include "common/enums/Plotting.h"
#include "common/histograms/H1D.h"
#include "common/histograms/Helpers.h"
#include "plot/Errors.h"
#include "plot/Plot.h"
#include "plot/PlotConstants.h"
#include "plot/PlotSpecial.h"
#include "plot/Significance.h"

#include <TArrow.h>
#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <THStack.h>
#include <TLine.h>
#include <TList.h>
#include <TPad.h>
#include <TVirtualPad.h>

#include <gsl/pointers>

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdlib>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace TNAnalysis
{

void drawComparison(const Histograms::H1D &hist,
                    const Histograms::Options &options,
                    const std::unique_ptr<TCanvas> &canvas,
                    const std::unordered_map<std::string, std::unique_ptr<THStack>> &predictions,
                    const std::unique_ptr<TH1> &data,
                    const std::vector<std::unique_ptr<TH1>> &signalHists,
                    const std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> &uncertaintyBands,
                    const std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> &expectedBands,
                    const std::vector<std::string> &alternatives,
                    const std::unordered_map<std::string, std::string> &alternativesSuffixes,
                    SignificancePlot::Type signalSignificance,
                    const std::string &Xtitle,
                    const std::string &Ytitle,
                    float ratioMin,
                    float ratioMax,
                    int ratioDivisions,
                    const std::string &ratioLabel,
                    bool ratioData,
                    const std::vector<std::string> &labels)
{
    canvas->cd();

    const PlotSize::Type size = getCanvasSize(*canvas);
    Ratio::Type ratio = hist.ratio;
    if (hist.quantity == Quantity::YieldSpecial) {
        ratio = Ratio::Large;
    }

    if (hist.ratioMin != hist.ratioMax) {
        ratioMin = hist.ratioMin;
        ratioMax = hist.ratioMax;
    }

    if (data != nullptr && data->GetSumOfWeights() == data->GetEntries()) {
        data->Sumw2(false);
        data->SetBinErrorOption(TH1::kPoisson);
    }

    gsl::owner<TPad *> padMain = createMainPad(size, ratio, hist.logx, hist.logy, Quantity::Run);
    gsl::owner<TPad *> padRatioMiddle = createRatioPadMiddle(size, ratio, hist.logx, hist.logy, Quantity::Run);
    gsl::owner<TPad *> padRatioBottom = createRatioPadBottom(size, ratio, hist.logx, hist.logy, Quantity::Run, !labels.empty());

    padMain->cd();

    const std::string &firstAlternative = alternatives.front();
    predictions.at(firstAlternative)->Draw("histoH");
    if (!labels.empty()) {
        for (int i = 1; i <= data->GetNbinsX(); i++) {
            predictions.at(firstAlternative)->GetXaxis()->SetBinLabel(i, labels.at(i - 1).c_str());
        }
        predictions.at(firstAlternative)->GetXaxis()->LabelsOption("v");
    }

    double minValue{DBL_MAX};
    double maxValue{DBL_MIN};
    std::unordered_map<std::string, TH1 *> totalMC;
    for (const std::string &alternative : alternatives) {
        const std::unique_ptr<THStack> &prediction = predictions.at(alternative);
        if (uncertaintyBands.at(alternative) != nullptr) {
            uncertaintyBands.at(alternative)->Draw("sameE2");
        }
        if (!Quantity::isLabelled(hist.quantity)) {
            if (expectedBands.at(alternative) != nullptr) {
                expectedBands.at(alternative)->Draw("same P0");
            }
        }

        auto *hist = dynamic_cast<TH1 *>(prediction->GetStack()->Last()->Clone("total_MC"));
        hist->SetFillStyle(0);
        if (alternatives.size() == 1) {
            hist->SetLineColor(FillLineColor::UncertaintyBand);
        }
        if (hist->GetLineWidth() == 0) {
            hist->SetLineWidth(1);
        }
        hist->Draw("same hist");

        totalMC.emplace(alternative, hist);

        minValue = std::min(minValue, hist->GetMinimum() + hist->GetBinErrorLow(hist->GetMinimumBin()));
        maxValue = std::max(maxValue, hist->GetMaximum() + hist->GetBinErrorUp(hist->GetMaximumBin()));
    }
    minValue = std::min(minValue, data != nullptr ? data->GetMinimum() : DBL_MAX);
    maxValue = std::max(maxValue, data != nullptr ? data->GetMaximum() : DBL_MIN);

    const double minHistOnly = minValue;
    const double maxHistOnly = maxValue;
    for (const auto &[alternative, band] : uncertaintyBands) {
        if (band != nullptr) {
            minValue = std::min(minValue, minHistOnly + band->GetErrorYlow(totalMC[alternative]->GetMinimumBin() - 1));
            maxValue = std::max(maxValue, maxHistOnly + band->GetErrorYhigh(totalMC[alternative]->GetMaximumBin() - 1));
        }
    }
    for (const auto &[alternative, band] : expectedBands) {
        if (band != nullptr) {
            minValue = std::min(minValue, minHistOnly + band->GetErrorYlow(totalMC[alternative]->GetMinimumBin() - 1));
            maxValue = std::max(maxValue, maxHistOnly + band->GetErrorYhigh(totalMC[alternative]->GetMaximumBin() - 1));
        }
    }

    for (const std::unique_ptr<TH1> &s : signalHists) {
        s->Draw("same histoH");
        minValue = std::min(minValue, s->GetMaximum());
        maxValue = std::max(maxValue, s->GetMaximum());
    }

    if ((hist.ymin != 0 || hist.ymax != 0) && hist.ymax > hist.ymin) {
        minValue = hist.ymin;
        maxValue = hist.ymax;
    } else {
        if (hist.logy) {
            if (Quantity::isLabelled(hist.quantity)) {
                minValue = PLOT_DEFAULT_RANGE_MIN;
                maxValue = getPlotLogMax(maxValue, 4);
            } else {
                minValue = minValue > 0 ? getPlotLogMin(minValue) : PLOT_DEFAULT_RANGE_LOG_MIN;
                maxValue = getPlotLogMax(maxValue);
            }
        } else {
            minValue = PLOT_DEFAULT_RANGE_MIN;
            if (Quantity::isFloat(hist.quantity) || totalMC[firstAlternative]->GetNbinsX() == 1) {
                maxValue = getPlotLinearMax(maxValue, PLOT_EXTENDED_RANGE_SCALE_MAX);
            } else if (Quantity::isLabelled(hist.quantity)) {
                // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                maxValue = 1.2;
            } else {
                maxValue = getPlotLinearMax(maxValue);
            }
        }
        if (hist.ymin != 0 && hist.ymin < maxValue) {
            minValue = hist.ymin;
        }
    }

    if (hist.quantity == Quantity::YieldSpecial) {
        predictions.at(firstAlternative)->SetMinimum(1);
    } else {
        predictions.at(firstAlternative)->SetMinimum(minValue);
        predictions.at(firstAlternative)->SetMaximum(maxValue);
    }

    const double xmin = totalMC[firstAlternative]->GetBinLowEdge(totalMC[firstAlternative]->GetXaxis()->GetFirst());
    const double xmax = totalMC[firstAlternative]->GetBinLowEdge(totalMC[firstAlternative]->GetXaxis()->GetLast() + 1);

    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    const bool smallRange = std::abs(xmax - xmin) < 0.3;

    setupMainAxis(predictions.at(firstAlternative)->GetXaxis(), predictions.at(firstAlternative)->GetYaxis(), Xtitle, Ytitle, size, ratio, hist.logx, hist.logy, maxValue, smallRange);

    if (data != nullptr) {
        data->Draw("PEX0same");
        data->SetMarkerSize(MARKER_SIZE);
        data->SetLineWidth(1);
        if (!labels.empty()) {
            for (int i = 1; i <= data->GetNbinsX(); i++) {
                data->GetXaxis()->SetBinLabel(i, labels.at(i - 1).c_str());
            }
            data->GetXaxis()->LabelsOption("v");
        }
    }

    redrawBorder(padMain);

    if (WWClassificationPlot(hist.quantity, predictions.at(firstAlternative).get())) {
        return;
    }

    if (leptonClassificationPlot(hist.quantity, predictions.at(firstAlternative).get())) {
        return;
    }

    if (jetTruthClassificationPlot(hist.quantity, predictions.at(firstAlternative).get())) {
        return;
    }

    if (jetFlavourClassificationPlot(hist.quantity, predictions.at(firstAlternative).get())) {
        return;
    }

    if (ratio == Ratio::Disabled) {
        return;
    }

    TPad *padRatioSignificance = padRatioBottom;
    if (ratio == Ratio::Double) {
        padRatioSignificance = padRatioMiddle;
    }

    padRatioSignificance->cd();

    if (ratio == Ratio::Double || signalSignificance != SignificancePlot::Disabled) {
        const Ratio::PadType padType = ratio == Ratio::Double ? Ratio::MiddlePad : Ratio::BottomPad;
        if (signalHists.empty()) {
            // Rather compare first two backgrounds
            auto *histBkgRatio1 = dynamic_cast<TH1 *>(predictions.at(firstAlternative)->GetHists()->At(predictions.at(firstAlternative)->GetHists()->GetEntries() - 1));
            auto *histBkgRatio2 = dynamic_cast<TH1 *>(predictions.at(firstAlternative)->GetHists()->At(predictions.at(firstAlternative)->GetHists()->GetEntries() - 2));
            std::string alternativeLabel = std::string(histBkgRatio1->GetTitle());
            alternativeLabel = replaceAll(alternativeLabel, alternativesSuffixes.at(firstAlternative), "");
            const std::string sigLabel = "#splitline{" + alternativeLabel + "/}{" + alternativeLabel + "+ " + histBkgRatio2->GetTitle() + "}";
            TH1 *frameRatio = padRatioSignificance->DrawFrame(xmin, 0, xmax, 1, sigLabel.c_str());
            setupFrameForRatio(frameRatio, Xtitle, sigLabel, size, ratio, padType, -1, -1, -1, hist.logx, hist.logy, maxValue, smallRange);

            double maxValueSignificance{};
            for (const std::string &alternative : alternatives) {
                const std::unique_ptr<THStack> &prediction = predictions.at(alternative);
                TList *hists = prediction->GetHists();
                auto *hist = dynamic_cast<TH1 *>(hists->At(hists->GetEntries() - 1)->Clone((alternative + "_sig").c_str()));
                auto *histSum = dynamic_cast<TH1 *>(hists->At(hists->GetEntries() - 1)->Clone((alternative + "_sigSum").c_str()));
                histSum->Add(dynamic_cast<TH1 *>(hists->At(hists->GetEntries() - 2)));
                hist->Divide(histSum);
                hist->SetFillStyle(0);
                hist->Draw("same hist");

                for (int i = 1; i < hist->GetNbinsX(); i++) {
                    maxValueSignificance = std::max(maxValueSignificance, hist->GetBinContent(i));
                }
            }

            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            frameRatio->GetYaxis()->SetRangeUser(0, maxValueSignificance * 1.1);
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            if (maxValueSignificance * 1.1 < 0.125) {
                const float sizeC = getPlotSizeCoefficient(size);
                float sizeR = getRatioCoefficient(ratio, padType);
                sizeR /= getPlotTextCoefficient(size);
                frameRatio->GetYaxis()->SetTitleOffset(TITLE_OFFSET * sizeC * sizeR * TITLE_OFFSET_SCALE);
            }
            redrawBorder(padRatioSignificance);
            padMain->cd();
        } else {
            const std::string sigLabel = signalSignificance == SignificancePlot::IntegratedSignificance ? "#splitline{Integrated}{Significance}" : "Significance";
            TH1 *frameRatio = padRatioSignificance->DrawFrame(xmin, 0, xmax, 1, sigLabel.c_str());
            setupFrameForRatio(frameRatio, Xtitle, sigLabel, size, ratio, padType, -1, -1, -1, hist.logx, hist.logy, maxValue, smallRange);

            double maxSignificance{};
            for (const std::unique_ptr<TH1> &h : signalHists) {
                TH1 *hs = Significance::computeAndPlot(Significance::Log, hist, h.get(), totalMC[firstAlternative], &maxSignificance).release();
                hs->Draw("same hist");
            }

            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            frameRatio->GetYaxis()->SetRangeUser(0, std::ceil(maxSignificance * 11) / 10);
            redrawBorder(padRatioSignificance);
            padMain->cd();
        }

        if (ratio != Ratio::Double) {
            return;
        }
    }

    std::string ratioTitle = "Data / Pred.";
    if (!ratioLabel.empty()) {
        ratioTitle = ratioLabel;
    } else if (ratioData || alternatives.size() > 1) {
        if (hist.ratio == Ratio::Double) {
            ratioTitle = "MC / D.";
        } else {
            ratioTitle = "Pred. / Data";
        }
    } else if (hist.ratio == Ratio::Double) {
        ratioTitle = "D. / MC";
    }
    padRatioBottom->cd();
    TH1 *frameRatio = padRatioBottom->DrawFrame(xmin, ratioMin, xmax, ratioMax, ratioTitle.c_str());
    if (data != nullptr) {
        data->GetXaxis()->Copy(*frameRatio->GetXaxis());
    } else {
        predictions.at(firstAlternative)->GetXaxis()->Copy(*frameRatio->GetXaxis());
    }
    setupFrameForRatio(frameRatio, Xtitle, ratioTitle, size, ratio, Ratio::BottomPad, ratioMin, ratioMax, ratioDivisions, hist.logx, hist.logy, maxValue, smallRange);

    if (ratioData || alternatives.size() > 1) {
        TH1 *primary = data != nullptr ? data.get() : totalMC.at(firstAlternative);
        if (data != nullptr) {
            gsl::owner<TLine *> line{};
            line = new TLine(xmin, 1, xmax, 1);
            line->SetLineColor(BaseColor::Black);
            gPad->RedrawAxis("g");
            line->Draw();

            gsl::owner<TGraphAsymmErrors *> ratioData{};
            ratioData = new TGraphAsymmErrors();
            ratioData->SetLineWidth(1);
            for (int i = 0; i < data->GetNbinsX() + 1; i++) {
                if (data->GetBinContent(i) == 0) {
                    ratioData->SetPoint(ratioData->GetN(), data->GetBinCenter(i), HIDDEN_BIN_VALUE);
                    ratioData->SetPointError(ratioData->GetN() - 1, 0, 0, 0, 0);
                } else {
                    ratioData->SetPoint(ratioData->GetN(), data->GetBinCenter(i), 1);
                    ratioData->SetPointError(ratioData->GetN() - 1, 0, 0, data->GetBinErrorLow(i) / data->GetBinContent(i), data->GetBinErrorUp(i) / data->GetBinContent(i));
                }
            }
            ratioData->Draw("PE0");
            ratioData->SetMarkerSize(MARKER_SIZE);
        }

        const auto nBins = static_cast<int>(hist.binEdges(options).size() - 1);
        for (const std::string &alternative : alternatives) {
            const std::unique_ptr<TGraphAsymmErrors> &uncertaintyBand = uncertaintyBands.at(alternative);
            if (uncertaintyBand != nullptr) {
                TGraphAsymmErrors *relativeUncertaintyBand = divideTGraphErrorsWithTH1(uncertaintyBand.get(), primary).release();

                gsl::owner<TH1 *> h{};
                h = new TH1D(("ratiohist" + alternative).c_str(), "", nBins, hist.binEdges(options).data());
                h->SetLineColor(relativeUncertaintyBand->GetLineColor());
                double x{};
                double y{};
                for (int i = 1; i <= h->GetNbinsX(); i++) {
                    relativeUncertaintyBand->GetPoint(i - 1, x, y);
                    h->SetBinContent(i, y);
                }

                h->Draw("same hist");
                relativeUncertaintyBand->Draw("sameE2");
            }

            const std::unique_ptr<TGraphAsymmErrors> &expectedBand = expectedBands.at(alternative);
            if (expectedBand != nullptr) {
                TGraphAsymmErrors *relativeExpectedBand = divideTGraphErrorsWithTH1(expectedBand.get(), primary).release();

                gsl::owner<TH1 *> h{};
                h = new TH1D(("ratiohist" + alternative).c_str(), "", nBins, hist.binEdges(options).data());
                h->SetLineColor(relativeExpectedBand->GetLineColor());
                double x{};
                double y{};
                for (int i = 1; i <= h->GetNbinsX(); i++) {
                    relativeExpectedBand->GetPoint(i - 1, x, y);
                    h->SetBinContent(i, y);
                }

                relativeExpectedBand->Draw("same P0");
            }
        }
    } else {
        for (const std::string &alternative : alternatives) {
            const std::unique_ptr<TGraphAsymmErrors> &uncertaintyBand = uncertaintyBands.at(alternative);
            if (uncertaintyBand != nullptr) {
                TGraphAsymmErrors *relativeUncertaintyBand = divideTGraphErrorsWithTH1(uncertaintyBand.get(), totalMC[alternative]).release();
                relativeUncertaintyBand->Draw("sameE2");
            }

            const std::unique_ptr<TGraphAsymmErrors> &expectedBand = expectedBands.at(alternative);
            if (expectedBand != nullptr) {
                TGraphAsymmErrors *relativeExpectedBand = divideTGraphErrorsWithTH1(expectedBand.get(), totalMC[alternative]).release();
                relativeExpectedBand->Draw("same P0");
            }
        }

        gsl::owner<TLine *> line{};
        line = new TLine(xmin, 1, xmax, 1);
        line->SetLineColor(BaseColor::Black);
        gPad->RedrawAxis("g");
        line->Draw();

        if (data != nullptr) {
            auto *ratioHist = dynamic_cast<TH1 *>(data->Clone("ratio"));

            gsl::owner<TGraphAsymmErrors *> ratioGraph{};
            ratioGraph = new TGraphAsymmErrors();
            ratioGraph->SetLineWidth(1);

            for (int i = 0; i < totalMC[firstAlternative]->GetNbinsX() + 1; i++) {
                const double y1 = ratioHist->GetBinContent(i);
                const double y2 = totalMC[firstAlternative]->GetBinContent(i);

                if (i == totalMC[firstAlternative]->GetNbinsX() + 1 || y1 == 0 || y2 == 0) {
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

            for (int i = 1; i <= ratioHist->GetNbinsX(); i++) {
                if (data->GetBinContent(i) == 0) {
                    continue;
                }

                const double y2 = totalMC[firstAlternative]->GetBinContent(i);
                gsl::owner<TArrow *> arrow{};
                if (ratioHist->GetBinContent(i) <= 0 || ratioHist->GetBinContent(i) - data->GetBinErrorLow(i) / y2 > ratioMax) {
                    const double arrowX = ratioHist->GetBinCenter(i);
                    arrow = new TArrow(arrowX, ratioMax - (ARROW_OFFSET_1 * (ratioMax - ratioMin)), arrowX, ratioMax - (ARROW_OFFSET_2 * (ratioMax - ratioMin)), ARROW_SIZE, "=>");
                } else if (ratioHist->GetBinContent(i) + data->GetBinErrorUp(i) / y2 < ratioMin) {
                    const double arrowX = ratioHist->GetBinCenter(i);
                    arrow = new TArrow(arrowX, ratioMin + (ARROW_OFFSET_2 * (ratioMax - ratioMin)), arrowX, ratioMin + (ARROW_OFFSET_1 * (ratioMax - ratioMin)), ARROW_SIZE, "<=");
                }

                if (arrow != nullptr) {
                    arrow->SetLineWidth(2);
                    arrow->SetLineColor(BaseColor::Red);
                    arrow->SetFillColor(BaseColor::Red);
                    arrow->Draw();
                }
            }
        }
    }

    redrawBorder(padRatioBottom);

    padMain->cd();
}

} // namespace TNAnalysis
