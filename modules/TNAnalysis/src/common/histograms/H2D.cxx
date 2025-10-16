#include "common/histograms/H2D.h"

#include "common/Constants.h"
#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/errors/Exceptions.h"
#include "common/errors/IOError.h"
#include "common/histograms/Helpers.h"
#include "common/histograms/Source.h"

#include <TFile.h>
#include <TH2.h>

#include <cmath>
#include <iostream>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace TNAnalysis::Histograms
{

const std::vector<double> &H2D::binEdgesX(const Options &options) const
{
    if (Quantity::isInteger(quantityX)) {
        return _binEdgesX;
    }
    return options.removeLastBin && !keepOverflowBin ? _binEdgesXNoLast : _binEdgesX;
}

const std::vector<double> &H2D::binEdgesY(const Options &options) const
{
    if (Quantity::isInteger(quantityY)) {
        return _binEdgesY;
    }
    return options.removeLastBin && !keepOverflowBin ? _binEdgesYNoLast : _binEdgesY;
}

std::unique_ptr<TH2> H2D::create(bool final,
                                 bool transposed) const
{
    std::vector<double> edgesX;
    if (final || !expanded || Quantity::isFloat(quantityX) || Quantity::isInteger(quantityX)) {
        edgesX = _binEdgesX;
    } else {
        edgesX = linearScale(std::ceil(_binEdgesX[_binEdgesX.size() - 1]), 0., std::ceil(_binEdgesX[_binEdgesX.size() - 1]));
    }

    std::vector<double> edgesY;
    if (final || !expanded || Quantity::isFloat(quantityY) || Quantity::isInteger(quantityY)) {
        edgesY = _binEdgesY;
    } else {
        edgesY = linearScale(std::ceil(_binEdgesY[_binEdgesY.size() - 1]), 0., std::ceil(_binEdgesY[_binEdgesY.size() - 1]));
    }

    std::unique_ptr<TH2> h;
    if (transposed) {
        h = std::make_unique<TH2D>(name.c_str(), name.c_str(), edgesY.size() - 1, edgesY.data(), edgesX.size() - 1, edgesX.data());
    } else {
        h = std::make_unique<TH2D>(name.c_str(), name.c_str(), edgesX.size() - 1, edgesX.data(), edgesY.size() - 1, edgesY.data());
    }
    h->Sumw2(true);
    return h;
}

std::unique_ptr<TH2> H2D::retrieve(const Source &source,
                                   const std::string &tree,
                                   const std::string &suffixOverride,
                                   bool optional) const
{
    std::string histName = std::string(tree).append("/hist/").append(nameWithoutSuffix);
    if (!suffixOverride.empty()) {
        histName.append("_").append(suffixOverride);
    }
    TH2 *h{};
    for (const std::unique_ptr<TFile> &file : source.files) {
        h = file->Get<TH2>(histName.c_str());
        if (h != nullptr) {
            break;
        }
    }

    if (h != nullptr) {
        return std::unique_ptr<TH2>(h);
    }

    if (optional) {
        return nullptr;
    }

    std::cerr << "Error: Histogram '" << histName << "' does not exist for source '" << source.sample->id << "'!\n";
    throw RuntimeError(histName + "+" + source.sample->id, IOError::InputHistogramMissing);
}

std::unique_ptr<TH2> H2D::retrieve(const std::unique_ptr<TFile> &file,
                                   const std::string &tree,
                                   const std::string &suffixOverride,
                                   bool optional) const
{
    std::string histName = std::string(tree).append("/hist/").append(nameWithoutSuffix);
    if (!suffixOverride.empty()) {
        histName.append("_").append(suffixOverride);
    }
    auto *h = file->Get<TH2>(histName.c_str());
    if (h != nullptr) {
        return std::unique_ptr<TH2>(h);
    }

    if (optional) {
        return nullptr;
    }

    std::cerr << "Error: Histogram '" << histName << "' does not exist!\n";
    throw RuntimeError(histName, IOError::InputHistogramMissing);
}

std::unique_ptr<TH2> H2D::retrieveAndProcess(const Source &source,
                                             const Options &options,
                                             const std::string &tree,
                                             const std::string &suffixOverride,
                                             bool optional) const
{
    const std::unique_ptr<TH2> hOrig = retrieve(source, tree, suffixOverride, optional);
    if (hOrig == nullptr) {
        return nullptr;
    }

    std::unique_ptr<TH2> h = rebin(hOrig.get(), _binEdgesX, _binEdgesY);
    processUnderflow(h.get());
    processOverflow(h.get());
    // disabled for now as it's breaking equality of projections
    // processNegativeBins(h.get());

    if (options.removeLastBin) {
        h = removeLastBin(h.get(), binEdgesX(options), binEdgesY(options));
    }

    if (source.sample->id == "data") {
        h->SetTitle("Data");
    } else {
        h->SetTitle(source.sample->label.c_str());
        if (source.sample->scale != 1.0) {
            h->Scale(source.sample->scale);
        }
    }

    return h;
}

std::unique_ptr<TH2> H2D::retrieveAndProcess(const std::unique_ptr<TFile> &file,
                                             const Options &options,
                                             const std::string &tree,
                                             const std::string &suffixOverride,
                                             bool optional) const
{
    const std::unique_ptr<TH2> hOrig = retrieve(file, tree, suffixOverride, optional);
    if (hOrig == nullptr) {
        return nullptr;
    }

    std::unique_ptr<TH2> h = rebin(hOrig.get(), _binEdgesX, _binEdgesY);
    processUnderflow(h.get());
    processOverflow(h.get());
    // disabled for now as it's breaking equality of projections
    // processNegativeBins(h.get());

    if (options.removeLastBin) {
        h = removeLastBin(h.get(), binEdgesX(options), binEdgesY(options));
    }

    return h;
}

std::unique_ptr<TH2> H2D::removeLastBin(TH2 *hist,
                                        const std::vector<double> &binEdgesXNoLast,
                                        const std::vector<double> &binEdgesYNoLast)
{
    if (hist->GetNbinsX() != static_cast<int>(binEdgesXNoLast.size() - 1)) {
        for (int i = 1; i <= hist->GetNbinsX(); i++) {
            hist->SetBinContent(i, hist->GetNbinsY(), 0);
            hist->SetBinError(i, hist->GetNbinsY(), 0);
        }
    }

    if (hist->GetNbinsY() != static_cast<int>(binEdgesYNoLast.size() - 1)) {
        for (int j = 1; j <= hist->GetNbinsY(); j++) {
            hist->SetBinContent(hist->GetNbinsX(), j, 0);
            hist->SetBinError(hist->GetNbinsX(), j, 0);
        }
    }

    return rebin(hist, binEdgesXNoLast, binEdgesYNoLast);
}

void H2D::processNegativeBins(TH2 *hist)
{
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        for (int j = 1; j <= hist->GetNbinsY(); j++) {
            if (hist->GetBinContent(i, j) < 0.) {
                hist->SetBinContent(i, j, EpsilonValue);
            }
        }
    }
}

void H2D::processOverflow(TH2 *hist,
                          bool disableOverflow)
{
    if (!disableOverflow) {
        hist->SetBinContent(hist->GetNbinsX(),
                            hist->GetNbinsY(),
                            hist->GetBinContent(hist->GetNbinsX() + 1, hist->GetNbinsY() + 1) + hist->GetBinContent(hist->GetNbinsX(), hist->GetNbinsY()));
        hist->SetBinError(hist->GetNbinsX(),
                          hist->GetNbinsY(),
                          std::sqrt(
                              (hist->GetBinError(hist->GetNbinsX() + 1, hist->GetNbinsY() + 1) * hist->GetBinError(hist->GetNbinsX() + 1, hist->GetNbinsY() + 1))
                              + (hist->GetBinError(hist->GetNbinsX(), hist->GetNbinsY()) * hist->GetBinError(hist->GetNbinsX(), hist->GetNbinsY()))));
        for (int i = 1; i <= hist->GetNbinsX(); i++) {
            hist->SetBinContent(i,
                                hist->GetNbinsY(),
                                hist->GetBinContent(i, hist->GetNbinsY() + 1) + hist->GetBinContent(i, hist->GetNbinsY()));
            hist->SetBinError(i,
                              hist->GetNbinsY(),
                              std::sqrt(
                                  (hist->GetBinError(i, hist->GetNbinsY() + 1) * hist->GetBinError(i, hist->GetNbinsY() + 1))
                                  + (hist->GetBinError(i, hist->GetNbinsY()) * hist->GetBinError(i, hist->GetNbinsY()))));
        }
        for (int j = 1; j <= hist->GetNbinsY(); j++) {
            hist->SetBinContent(hist->GetNbinsX(),
                                j,
                                hist->GetBinContent(hist->GetNbinsX() + 1, j) + hist->GetBinContent(hist->GetNbinsX(), j));
            hist->SetBinError(hist->GetNbinsX(),
                              j,
                              std::sqrt(
                                  (hist->GetBinError(hist->GetNbinsX() + 1, j) * hist->GetBinError(hist->GetNbinsX() + 1, j))
                                  + (hist->GetBinError(hist->GetNbinsX(), j) * hist->GetBinError(hist->GetNbinsX(), j))));
        }
    }
    // clear the overflow
    hist->SetBinContent(hist->GetNbinsX() + 1, hist->GetNbinsY() + 1, 0.);
    hist->SetBinError(hist->GetNbinsX() + 1, hist->GetNbinsY() + 1, 0.);
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        hist->SetBinContent(i, hist->GetNbinsY() + 1, 0.);
        hist->SetBinError(i, hist->GetNbinsY() + 1, 0.);
    }
    for (int j = 1; j <= hist->GetNbinsY(); j++) {
        hist->SetBinContent(hist->GetNbinsX() + 1, j, 0.);
        hist->SetBinError(hist->GetNbinsX() + 1, j, 0.);
    }
}

void H2D::processUnderflow(TH2 *hist,
                           bool disableOverflow)
{
    if (!disableOverflow) {
        hist->SetBinContent(1, 1, hist->GetBinContent(0, 0) + hist->GetBinContent(1, 1));
        hist->SetBinError(1, 1, std::sqrt((hist->GetBinError(0, 0) * hist->GetBinError(0, 0)) + (hist->GetBinError(1, 1) * hist->GetBinError(1, 1))));
        for (int i = 1; i <= hist->GetNbinsX(); i++) {
            hist->SetBinContent(i, 1, hist->GetBinContent(i, 0) + hist->GetBinContent(i, 1));
            hist->SetBinError(i, 1, std::sqrt((hist->GetBinError(i, 0) * hist->GetBinError(i, 0)) + (hist->GetBinError(i, 1) * hist->GetBinError(i, 1))));
        }
        for (int j = 1; j <= hist->GetNbinsY(); j++) {
            hist->SetBinContent(1, j, hist->GetBinContent(0, j) + hist->GetBinContent(1, j));
            hist->SetBinError(1, j, std::sqrt((hist->GetBinError(0, j) * hist->GetBinError(0, j)) + (hist->GetBinError(1, j) * hist->GetBinError(1, j))));
        }
    }
    // clear the underflow
    hist->SetBinContent(0, 0, 0.);
    hist->SetBinError(0, 0, 0.);
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        hist->SetBinContent(i, 0, 0.);
        hist->SetBinError(i, 0, 0.);
    }
    for (int j = 1; j <= hist->GetNbinsY(); j++) {
        hist->SetBinContent(0, j, 0.);
        hist->SetBinError(0, j, 0.);
    }
}

void H2D::clearUnderOverflow(TH2 *hist)
{
    hist->SetBinContent(0, 0, 0.);
    hist->SetBinError(0, 0, 0.);
    for (int i = 1; i <= hist->GetNbinsX(); ++i) {
        hist->SetBinContent(i, 0, 0.);
        hist->SetBinContent(i, hist->GetNbinsY() + 1, 0.);
    }
    for (int j = 1; j <= hist->GetNbinsY(); ++j) {
        hist->SetBinContent(0, j, 0.);
        hist->SetBinContent(hist->GetNbinsX() + 1, j, 0.);
    }
    hist->SetBinContent(hist->GetNbinsX() + 1, hist->GetNbinsY() + 1, 0.);
    hist->SetBinError(hist->GetNbinsX() + 1, hist->GetNbinsY() + 1, 0.);
}

std::unique_ptr<TH2> H2D::rebin(const TH2 *histOrig,
                                const std::vector<double> &binEdgesX,
                                const std::vector<double> &binEdgesY,
                                const std::string &name)
{
    auto hist = std::make_unique<TH2D>(!name.empty() ? name.c_str() : histOrig->GetName(),
                                       histOrig->GetTitle(),
                                       binEdgesX.size() - 1,
                                       binEdgesX.data(),
                                       binEdgesY.size() - 1,
                                       binEdgesY.data());

    const int NbinsXOrig = histOrig->GetNbinsX();
    const int NbinsYOrig = histOrig->GetNbinsY();
    const int NbinsX = hist->GetNbinsX();
    const int NbinsY = hist->GetNbinsY();

    // rebin in X
    std::vector<std::vector<int>> binsX;
    {
        std::vector<int> &underflow = binsX.emplace_back();
        underflow.push_back(0);
        int i = 1;
        while (histOrig->GetXaxis()->GetBinCenter(i) < hist->GetXaxis()->GetBinLowEdge(1)) {
            underflow.push_back(i);
            i++;
        }
        for (int x = 1; x <= NbinsX; x++) {
            std::vector<int> &list = binsX.emplace_back();
            while ((i <= NbinsXOrig && histOrig->GetXaxis()->GetBinCenter(i) < hist->GetXaxis()->GetBinUpEdge(x))) {
                list.push_back(i);
                i++;
            }
        }
        std::vector<int> &overflow = binsX.emplace_back();
        while (i <= NbinsXOrig + 1) {
            overflow.push_back(i);
            i++;
        }
    }

    // rebin in Y
    std::vector<std::vector<int>> binsY;
    {
        std::vector<int> &underflow = binsY.emplace_back();
        underflow.push_back(0);
        int j = 1;
        while (histOrig->GetYaxis()->GetBinCenter(j) < hist->GetYaxis()->GetBinLowEdge(1)) {
            underflow.push_back(j);
            j++;
        }
        for (int y = 1; y <= NbinsY; y++) {
            std::vector<int> &list = binsY.emplace_back();
            while ((j <= NbinsYOrig && histOrig->GetYaxis()->GetBinCenter(j) < hist->GetYaxis()->GetBinUpEdge(y))) {
                list.push_back(j);
                j++;
            }
        }
        std::vector<int> &overflow = binsY.emplace_back();
        while (j <= NbinsYOrig + 1) {
            overflow.push_back(j);
            j++;
        }
    }

    // validate bins
    std::set<int> binsXSet;
    std::set<int> binsYSet;
    for (int x = 0; x <= NbinsX + 1; x++) {
        for (const int i : binsX[x]) {
            if (binsXSet.contains(i)) {
                std::cerr << "Error: duplicated X bin " << i << '\n';
            }
            binsXSet.insert(i);
        }
    }
    for (int i = 0; i <= NbinsXOrig + 1; i++) {
        if (!binsXSet.contains(i)) {
            std::cerr << "Error: missing X bin " << i << '\n';
        }
    }

    for (int y = 0; y <= NbinsY + 1; y++) {
        for (const int j : binsY[y]) {
            if (binsYSet.contains(j)) {
                std::cerr << "Error: duplicated Y bin " << j << '\n';
            }
            binsYSet.insert(j);
        }
    }
    for (int j = 0; j <= NbinsYOrig + 1; j++) {
        if (!binsYSet.contains(j)) {
            std::cerr << "Error: missing Y bin " << j << '\n';
        }
    }

    // rebin
    for (int x = 0; x <= NbinsX + 1; x++) {
        for (int y = 0; y <= NbinsY + 1; y++) {
            double c{};
            double esq{};
            for (const int i : binsX[x]) {
                for (const int j : binsY[y]) {
                    c += histOrig->GetBinContent(i, j);
                    esq += histOrig->GetBinError(i, j) * histOrig->GetBinError(i, j);
                }
            }
            hist->SetBinContent(x, y, c);
            hist->SetBinError(x, y, std::sqrt(esq));
        }
    }

    return hist;
}

} // namespace TNAnalysis::Histograms
