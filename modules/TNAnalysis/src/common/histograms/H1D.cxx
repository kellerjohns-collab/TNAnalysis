#include "common/histograms/H1D.h"

#include "common/Constants.h"
#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"
#include "common/errors/IOError.h"
#include "common/histograms/Helpers.h"
#include "common/histograms/Source.h"

#include <TFile.h>
#include <TH1.h>

#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace TNAnalysis::Histograms
{

const std::vector<double> &H1D::binEdges(const Options &options) const
{
    if (Quantity::isInteger(quantity)) {
        return _binEdges;
    }
    return options.removeLastBin && !keepOverflowBin ? _binEdgesNoLast : _binEdges;
}

std::unique_ptr<TH1> H1D::create(bool final) const
{
    std::vector<double> edges;
    if (final || Quantity::isFloat(quantity) || Quantity::isInteger(quantity)) {
        edges = _binEdges;
    } else {
        edges = linearScale(std::ceil(_binEdges[_binEdges.size() - 1]), 0., std::ceil(_binEdges[_binEdges.size() - 1]));
    }

    auto h = std::make_unique<TH1D>(name.c_str(), Quantity::title(quantity).c_str(), edges.size() - 1, edges.data());
    h->Sumw2(true);
    return h;
}

std::unique_ptr<TH1> H1D::retrieve(const Source &source,
                                   const std::string &tree,
                                   const std::string &suffixOverride,
                                   bool optional) const
{
    std::string histName = std::string(tree).append("/hist/").append(nameWithoutSuffix);
    if (!suffixOverride.empty()) {
        histName.append("_").append(suffixOverride);
    }
    TH1 *h{};
    for (const std::unique_ptr<TFile> &file : source.files) {
        h = file->Get<TH1>(histName.c_str());
        if (h != nullptr) {
            break;
        }
    }

    if (h != nullptr) {
        return std::unique_ptr<TH1>(h);
    }

    if (optional) {
        return nullptr;
    }

    std::cerr << "Error: Histogram '" << histName << "' does not exist for source '" << source.sample->id << "'!\n";
    throw RuntimeError(histName + "+" + source.sample->id, IOError::InputHistogramMissing);
}

std::unique_ptr<TH1> H1D::retrieve(const std::unique_ptr<TFile> &file,
                                   const std::string &tree,
                                   const std::string &suffixOverride,
                                   bool optional) const
{
    std::string histName = std::string(tree).append("/hist/").append(nameWithoutSuffix);
    if (!suffixOverride.empty()) {
        histName.append("_").append(suffixOverride);
    }
    auto *h = file->Get<TH1>(histName.c_str());
    if (h != nullptr) {
        return std::unique_ptr<TH1>(h);
    }

    if (optional) {
        return nullptr;
    }

    std::cerr << "Error: Histogram '" << histName << "' does not exist!\n";
    throw RuntimeError(histName, IOError::InputHistogramMissing);
}

std::unique_ptr<TH1> H1D::retrieveAndProcess(const Source &source,
                                             const Options &options,
                                             const std::string &tree,
                                             const std::string &suffixOverride,
                                             bool optional) const
{
    const std::unique_ptr<TH1> hOrig = retrieve(source, tree, suffixOverride, optional);
    if (hOrig == nullptr) {
        return nullptr;
    }

    std::unique_ptr<TH1> h = rebin(hOrig.get(), _binEdges, name + "_" + source.sample->id);

    processUnderflow(h.get(), options.disableOverflow);
    processOverflow(h.get(), options.disableOverflow);
    processNegativeBins(h.get());

    if (options.removeLastBin) {
        h = removeLastBin(h.get(), binEdges(options));
    }

    if (source.sample->id == "data") {
        h->SetTitle("Data");
    } else {
        h->SetTitle(source.sample->label.c_str());
        h->SetLineColor(source.sample->colorLine);
        if (!options.lineOnly && source.sample->colorFill != 0) {
            h->SetFillColor(source.sample->colorFill);
        }
        if (source.sample->scale != 1.0) {
            h->Scale(source.sample->scale);
        }
        h->SetLineWidth(source.sample->lineWidth);
    }

    if (options.divideByBinWidth) {
        H1D::divideByBinWidth(h.get());
    }

    return h;
}

std::unique_ptr<TH1> H1D::retrieveAndProcess(const std::unique_ptr<TFile> &file,
                                             const Options &options,
                                             const std::string &tree,
                                             const std::string &suffixOverride,
                                             bool optional) const
{
    const std::unique_ptr<TH1> hOrig = retrieve(file, tree, suffixOverride, optional);
    if (hOrig == nullptr) {
        return nullptr;
    }

    std::unique_ptr<TH1> h = rebin(hOrig.get(), _binEdges, !suffixOverride.empty() ? (name + "_" + suffixOverride).c_str() : name.c_str());

    processUnderflow(h.get(), options.disableOverflow);
    processOverflow(h.get(), options.disableOverflow);
    processNegativeBins(h.get());

    if (options.removeLastBin) {
        h = removeLastBin(h.get(), binEdges(options));
    }

    return h;
}

std::unique_ptr<TH1> H1D::retrieveAndProcess(const json &data,
                                             const Source &source,
                                             const Options &options,
                                             const std::string &type) const
{
    std::unique_ptr<TH1> h = create(true);
    if (source.sample->id == "data") {
        const json &bins = data[source.sample->id];
        if (!bins.is_array()) {
            throw RuntimeError("bins+" + source.sample->id, ConfigError::ConfigurationLoadError);
        }

        for (int i = 1; i <= h->GetNbinsX(); i++) {
            h->SetBinContent(i, bins[i].get<double>());
            h->SetBinError(i, std::sqrt(bins[i].get<double>()));
        }
    } else {
        const json &sample = data[source.sample->id];
        if (!sample.is_object()) {
            throw RuntimeError("sample+" + source.sample->id, ConfigError::ConfigurationLoadError);
        }
        const json &bins = sample[type];
        if (!bins.is_array()) {
            throw RuntimeError("bins+" + source.sample->id, ConfigError::ConfigurationLoadError);
        }

        for (int i = 1; i <= h->GetNbinsX(); i++) {
            const json &bin = bins[i];
            if (!bin.is_array()) {
                throw RuntimeError("bins+value+" + source.sample->id, ConfigError::ConfigurationLoadError);
            }
            h->SetBinContent(i, bin[0].get<double>());
        }
    }

    if (source.sample->id == "data") {
        h->SetTitle("Data");
    } else {
        h->SetLineColor(source.sample->colorLine);
        if (!options.lineOnly && source.sample->colorFill != 0) {
            h->SetFillColor(source.sample->colorFill);
        }
        if (source.sample->scale != 1.0) {
            h->Scale(source.sample->scale);
        }
        if (!source.sample->long_label.empty()) {
            h->SetTitle(source.sample->long_label.c_str());
        } else {
            h->SetTitle(source.sample->label.c_str());
        }
    }

    return h;
}

std::unique_ptr<TH1> H1D::removeLastBin(TH1 *hist,
                                        const std::vector<double> &binEdgesNoLast)
{
    if (hist->GetNbinsX() != static_cast<int>(binEdgesNoLast.size() - 1)) {
        hist->SetBinContent(hist->GetNbinsX(), 0);
        hist->SetBinError(hist->GetNbinsX(), 0);
    }

    return rebin(hist, binEdgesNoLast);
}

void H1D::divideByBinWidth(TH1 *hist)
{
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        hist->SetBinContent(i, hist->GetBinContent(i) / hist->GetBinWidth(i));
        hist->SetBinError(i, hist->GetBinError(i) / hist->GetBinWidth(i));
    }
}

void H1D::processNegativeBins(TH1 *hist)
{
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        if (hist->GetBinContent(i) < 0.) {
            hist->SetBinContent(i, EpsilonValue);
        }
    }
}

void H1D::processOverflow(TH1 *hist,
                          bool disableOverflow)
{
    if (!disableOverflow) {
        hist->SetBinContent(hist->GetNbinsX(), hist->GetBinContent(hist->GetNbinsX() + 1) + hist->GetBinContent(hist->GetNbinsX()));
        hist->SetBinError(hist->GetNbinsX(), std::sqrt((hist->GetBinError(hist->GetNbinsX() + 1) * hist->GetBinError(hist->GetNbinsX() + 1)) + (hist->GetBinError(hist->GetNbinsX()) * hist->GetBinError(hist->GetNbinsX()))));
    }
    // clear the overflow
    hist->SetBinContent(hist->GetNbinsX() + 1, 0.);
    hist->SetBinError(hist->GetNbinsX() + 1, 0.);
}

void H1D::processUnderflow(TH1 *hist,
                           bool disableOverflow)
{
    if (!disableOverflow) {
        hist->SetBinContent(1, hist->GetBinContent(0) + hist->GetBinContent(1));
        hist->SetBinError(1, std::sqrt((hist->GetBinError(0) * hist->GetBinError(0)) + (hist->GetBinError(1) * hist->GetBinError(1))));
    }
    // clear the underflow
    hist->SetBinContent(0, 0.);
    hist->SetBinError(0, 0.);
}

std::unique_ptr<TH1> H1D::rebin(const TH1 *histOrig,
                                const std::vector<double> &binEdges,
                                const std::string &name)
{
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-const-cast)
    return std::unique_ptr<TH1>(const_cast<TH1 *>(histOrig)->Rebin(static_cast<int>(binEdges.size() - 1), !name.empty() ? name.c_str() : histOrig->GetName(), binEdges.data()));
}

} // namespace TNAnalysis::Histograms
