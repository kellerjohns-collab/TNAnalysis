#ifndef TN_HISTOGRAMS_HELPERS_
#define TN_HISTOGRAMS_HELPERS_

#include "common/histograms/Source.h"

#include <TFile.h>
#include <TH1.h>

#include <memory>
#include <string>

namespace TNAnalysis::Histograms
{

struct Options {
    bool disableOverflow{};
    bool divideByBinWidth{};
    bool lineOnly{};
    bool removeLastBin{};
};

std::unique_ptr<TH1> retrieveCutflow(const Source &source,
                                     const std::string &tree,
                                     const std::string &name);
std::unique_ptr<TH1> retrieveCutflow(const std::unique_ptr<TFile> &file,
                                     const std::string &tree,
                                     const std::string &name);

void processFakeUncertainty(double error,
                            TH1 *hist);

}; // namespace TNAnalysis::Histograms

#endif // TN_HISTOGRAMS_HELPERS_
