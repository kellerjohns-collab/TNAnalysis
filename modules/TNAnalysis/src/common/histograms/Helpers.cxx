#include "common/histograms/Helpers.h"

#include "common/Constants.h"
#include "common/errors/Exceptions.h"
#include "common/errors/IOError.h"
#include "common/histograms/Source.h"

#include <TFile.h>
#include <TH1.h>

#include <iostream>
#include <memory>
#include <string>

namespace TNAnalysis::Histograms
{

std::unique_ptr<TH1> retrieveCutflow(const Source &source,
                                     const std::string &tree,
                                     const std::string &name)
{
    TH1 *h{};
    for (const std::unique_ptr<TFile> &file : source.files) {
        const std::string outName = std::string(tree).append("/cutflow/").append(name);
        h = file->Get<TH1>(outName.c_str());
        if (h != nullptr) {
            break;
        }
    }

    if (h != nullptr) {
        return std::unique_ptr<TH1>(h);
    }

    std::cerr << "Error: Histogram 'cutflow/" + name + "' does not exist for tree '" << tree << "' and source '" << source.sample->id << "'!\n";
    throw RuntimeError(std::string("cutflow/") + name + "+" + tree + "+" + source.sample->id, IOError::InputHistogramMissing);
}

std::unique_ptr<TH1> retrieveCutflow(const std::unique_ptr<TFile> &file,
                                     const std::string &tree,
                                     const std::string &name)
{
    auto *h = file->Get<TH1>((tree + "/cutflow/" + name).c_str());
    if (h != nullptr) {
        return std::unique_ptr<TH1>(h);
    }

    std::cerr << "Error: Histogram 'cutflow/" + name + "' does not exist!\n";
    throw RuntimeError(std::string("cutflow/") + name, IOError::InputHistogramMissing);
}

void processFakeUncertainty(double error,
                            TH1 *hist)
{
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        if (hist->GetBinContent(i) < 0.) {
            hist->SetBinContent(i, EpsilonValue);
        }

        if (error > 0 && hist->GetBinContent(i) <= EpsilonValue) {
            hist->SetBinContent(i, EpsilonValue);
            hist->SetBinError(i, error);
        }
    }
}

} // namespace TNAnalysis::Histograms
