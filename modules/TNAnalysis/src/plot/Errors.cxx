#include "plot/Errors.h"

#include "common/Constants.h"
#include "common/enums/Colors.h"
#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"

#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <TH2.h>
#include <THStack.h>

#include <gsl/span>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis
{

std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(THStack *stack,
                                                         const std::string &title,
                                                         bool addStatError)
{
    const std::vector<THStack *> listNew;
    return createUncertaintyBand(stack, title, listNew, addStatError);
}

std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(THStack *stack,
                                                         const std::string &title,
                                                         const std::vector<std::unique_ptr<THStack>> &list,
                                                         bool addStatError)
{
    std::vector<THStack *> listNew;
    listNew.reserve(list.size());
    for (const std::unique_ptr<THStack> &s : list) {
        listNew.push_back(s.get());
    }
    return createUncertaintyBand(stack, title, listNew, addStatError);
}

std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(THStack *stack,
                                                         const std::string &title,
                                                         const std::vector<THStack *> &list,
                                                         bool addStatError)
{
    if (stack->GetNhists() == 0) {
        return makeBand(nullptr, false);
    }

    auto *hist = dynamic_cast<TH1 *>(stack->GetStack()->Last());

    std::unique_ptr<TGraphAsymmErrors> uncertaintyBand = makeBand(hist, addStatError);
    uncertaintyBand->SetTitle(title.c_str());
    uncertaintyBand->SetMarkerStyle();
    uncertaintyBand->SetMarkerSize(0);
    if (list.empty()) {
        uncertaintyBand->SetFillStyle(FillStyle::UncertaintyBand);
        uncertaintyBand->SetFillColor(FillColor::UncertaintyBand);
        uncertaintyBand->SetLineColor(FillLineColor::UncertaintyBand);
        uncertaintyBand->SetLineWidth(2);
    } else {
        for (THStack *s : list) {
            auto *h = dynamic_cast<TH1 *>(s->GetStack()->Last());
            addToBand(uncertaintyBand.get(), h);
        }

        uncertaintyBand->SetFillStyle(FillStyle::UncertaintyBand);
        uncertaintyBand->SetFillColor(FillColor::UncertaintyBand);
        uncertaintyBand->SetLineColor(FillLineColor::UncertaintyBand);
        uncertaintyBand->SetLineWidth(2);
    }

    return uncertaintyBand;
}

std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(const TH1 *hist,
                                                         const std::string &title,
                                                         const std::vector<std::unique_ptr<TH1>> &list,
                                                         bool addStatError)
{
    std::vector<TH1 *> listPtr;
    listPtr.reserve(list.size());
    for (const std::unique_ptr<TH1> &h : list) {
        listPtr.push_back(h.get());
    }
    return createUncertaintyBand(hist, title, listPtr, addStatError);
}

std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(const TH1 *hist,
                                                         const std::string &title,
                                                         const std::vector<TH1 *> &list,
                                                         bool addStatError)
{
    std::unique_ptr<TGraphAsymmErrors> uncertaintyBand = makeBand(hist, addStatError);
    uncertaintyBand->SetTitle(title.c_str());
    uncertaintyBand->SetMarkerStyle();
    uncertaintyBand->SetMarkerSize(0);
    if (list.empty()) {
        uncertaintyBand->SetFillStyle(FillStyle::UncertaintyBand);
        uncertaintyBand->SetFillColor(FillColor::UncertaintyBand);
        uncertaintyBand->SetLineColor(FillLineColor::UncertaintyBand);
        uncertaintyBand->SetLineWidth(2);
    } else {
        for (TH1 *h : list) {
            addToBand(uncertaintyBand.get(), h);
        }

        uncertaintyBand->SetFillStyle(FillStyle::UncertaintyBand);
        uncertaintyBand->SetFillColor(FillColor::UncertaintyBand);
        uncertaintyBand->SetLineColor(FillLineColor::UncertaintyBand);
        uncertaintyBand->SetLineWidth(2);
    }

    return uncertaintyBand;
}

std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(const std::vector<TH1 *> &list,
                                                         const std::string &title,
                                                         bool addStatError)
{
    TH1 *nominal = list.front();

    std::unique_ptr<TGraphAsymmErrors> uncertaintyBand = makeBand(nominal, addStatError);
    uncertaintyBand->SetTitle(title.c_str());

    for (TH1 *h : list) {
        if (h == nominal) {
            continue;
        }

        addToBand(uncertaintyBand.get(), h);
    }

    uncertaintyBand->SetMarkerStyle();
    uncertaintyBand->SetMarkerSize(0);
    uncertaintyBand->SetFillStyle(FillStyle::UncertaintyBand);
    uncertaintyBand->SetFillColor(FillColor::UncertaintyBand);
    uncertaintyBand->SetLineColor(FillLineColor::UncertaintyBand);
    uncertaintyBand->SetLineWidth(2);

    return uncertaintyBand;
}

std::unique_ptr<TGraphAsymmErrors> createEnvelopeBand(const std::vector<TH1 *> &list)
{
    auto band = std::make_unique<TGraphAsymmErrors>();
    TH1 *nominal = list.front();

    double x{};
    double y{};
    double exl{};
    double exh{};
    double eyl{};
    double eyh{};
    for (int i = 1; i <= nominal->GetNbinsX(); i++) {
        y = nominal->GetBinContent(i);
        x = nominal->GetBinCenter(i);
        exh = nominal->GetBinWidth(i) / 2;
        exl = nominal->GetBinWidth(i) / 2;
        eyh = nominal->GetBinContent(i);
        eyl = nominal->GetBinContent(i);

        band->SetPoint(i - 1, x, y);

        for (TH1 *h : list) {
            if (h == nominal) {
                continue;
            }

            eyh = std::max(eyh, h->GetBinContent(i));
            eyl = std::min(eyl, h->GetBinContent(i));
        }

        band->SetPointError(i - 1, exl, exh, std::abs(y - eyl), std::abs(y - eyh));
    }

    band->SetMarkerStyle();
    band->SetMarkerSize(0);
    band->SetFillStyle(FillStyle::UncertaintyBand);
    band->SetFillColor(FillColor::UncertaintyBand);
    band->SetLineColor(FillLineColor::UncertaintyBand);

    return band;
}

std::pair<std::unique_ptr<TH2>, std::unique_ptr<TH2>> createEnvelopeBand(const std::vector<TH2 *> &list)
{
    TH2 *nominal = list.front();
    std::unique_ptr<TH2> hup(dynamic_cast<TH2 *>(nominal->Clone("hist1up")));
    std::unique_ptr<TH2> hdown(dynamic_cast<TH2 *>(nominal->Clone("hist1down")));

    for (int i = 1; i <= nominal->GetNbinsX(); i++) {
        for (int j = 1; j <= nominal->GetNbinsX(); j++) {
            double eyh = nominal->GetBinContent(i, j);
            double eyl = nominal->GetBinContent(i, j);

            for (TH1 *h : list) {
                if (h == nominal) {
                    continue;
                }

                eyh = std::max(eyh, h->GetBinContent(i, j));
                eyl = std::min(eyh, h->GetBinContent(i, j));
            }

            hup->SetBinContent(i, j, eyh);
            hdown->SetBinContent(i, j, eyl);
        }
    }

    return std::make_pair(std::move(hdown), std::move(hup));
}

std::unique_ptr<TGraphAsymmErrors> makeBand(const TH1 *hist,
                                            bool addStatError)
{
    auto band = std::make_unique<TGraphAsymmErrors>();
    if (hist == nullptr) {
        return band;
    }

    double x{};
    double y{};
    double exl{};
    double exh{};
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        y = hist->GetBinContent(i);
        x = hist->GetBinCenter(i);
        exh = hist->GetBinWidth(i) / 2;
        exl = hist->GetBinWidth(i) / 2;

        band->SetPoint(i - 1, x, y);
        if (addStatError) {
            band->SetPointError(i - 1, exl, exh, hist->GetBinErrorLow(i), hist->GetBinErrorUp(i));
        } else {
            band->SetPointError(i - 1, exl, exh, 0., 0.);
        }
    }

    return band;
}

void addToBand(TGraphAsymmErrors *band,
               const TH1 *hist)
{
    if (band->GetN() != hist->GetNbinsX()) {
        throw LogicError("addToBand", ConfigError::HistogramBinningMismatch);
    }

    const auto EYhigh = gsl::span<double>(band->GetEYhigh(), band->GetN());
    const auto EYlow = gsl::span<double>(band->GetEYlow(), band->GetN());

    double x{};
    double yb{};
    double yh{};
    double y{};
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        band->GetPoint(i - 1, x, yb);
        yh = hist->GetBinContent(i);

        double eyh{};
        double eyl{};
        y = yh - yb;
        if (y != 0) {
            if (y > 0) {
                eyh = EYhigh[i - 1];
                eyh = std::sqrt((eyh * eyh) + (y * y));
                band->SetPointEYhigh(i - 1, eyh);
            } else {
                eyl = EYlow[i - 1];
                eyl = std::sqrt((eyl * eyl) + (y * y));
                if (yb > EpsilonComparison && eyl > yb - EpsilonComparison) {
                    band->SetPointEYlow(i - 1, yb - EpsilonComparison);
                } else {
                    band->SetPointEYlow(i - 1, eyl);
                }
            }
        }
    }
}

void addToBand(TGraphAsymmErrors *band,
               const TGraphAsymmErrors *graph)
{
    if (band->GetN() != graph->GetN()) {
        throw LogicError("addToBand", ConfigError::HistogramBinningMismatch);
    }

    const auto EYhigh = gsl::span<double>(band->GetEYhigh(), band->GetN());
    const auto EYlow = gsl::span<double>(band->GetEYlow(), band->GetN());

    const auto EYhighG = gsl::span<double>(graph->GetEYhigh(), graph->GetN());
    const auto EYlowG = gsl::span<double>(graph->GetEYlow(), graph->GetN());

    for (int i = 0; i < band->GetN(); i++) {
        double eyh = EYhigh[i];
        const double eyhG = EYhighG[i];
        eyh = std::sqrt((eyh * eyh) + (eyhG * eyhG));
        band->SetPointEYhigh(i, eyh);

        double eyl = EYlow[i];
        const double eylG = EYlowG[i];
        eyl = std::sqrt((eyl * eyl) + (eylG * eylG));
        band->SetPointEYlow(i, eyl);
    }
}

std::unique_ptr<TGraphAsymmErrors> divideTGraphErrorsWithTH1(TGraphAsymmErrors *g,
                                                             const TH1 *hist)
{
    auto errors = std::make_unique<TGraphAsymmErrors>();
    errors->SetMarkerColor(g->GetMarkerColor());
    errors->SetMarkerStyle(g->GetMarkerStyle());
    errors->SetFillStyle(g->GetFillStyle());
    errors->SetFillColor(g->GetFillColor());
    errors->SetLineColor(g->GetLineColor());
    errors->SetLineWidth(g->GetLineWidth());

    if (g->GetN() != hist->GetNbinsX()) {
        throw LogicError("divideTGraphErrorsWithTH1", ConfigError::HistogramBinningMismatch);
    }

    double x1{};
    double y1{};
    double y2{};
    double dx1h{};
    double dx1l{};
    double dy1h{};
    double dy1l{};

    const auto EYhigh = gsl::span<double>(g->GetEYhigh(), g->GetN());
    const auto EYlow = gsl::span<double>(g->GetEYlow(), g->GetN());

    for (int i = 0; i < g->GetN(); i++) {
        g->GetPoint(i, x1, y1);
        y2 = hist->GetBinContent(i + 1);

        dx1h = hist->GetBinWidth(i + 1) / 2;
        dx1l = hist->GetBinWidth(i + 1) / 2;
        if (y1 != 0) {
            dy1h = EYhigh[i] / y1;
        } else {
            dy1h = 0;
        }
        if (y1 != 0) {
            dy1l = EYlow[i] / y1;
        } else {
            dy1l = 0;
        }

        if (y2 != 0) {
            errors->SetPoint(i, x1, y1 / y2);
        } else {
            errors->SetPoint(i, x1, y2);
        }

        double el{};
        double eh{};
        if (y1 != 0 && y2 != 0) {
            el = dy1l * (y1 / y2);
            eh = dy1h * (y1 / y2);
        }

        errors->SetPointError(i, dx1h, dx1l, el, eh);
    }

    return errors;
}

} // namespace TNAnalysis
