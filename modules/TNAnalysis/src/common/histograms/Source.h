#ifndef TN_HISTOGRAMS_SOURCE_
#define TN_HISTOGRAMS_SOURCE_

#include "common/Sample.h"

#include <TFile.h>

#include <memory>
#include <utility>
#include <vector>

namespace TNAnalysis::Histograms
{

struct Source {
    explicit Source(std::unique_ptr<Sample> sample_)
        : sample(std::move(sample_)) {}

    std::unique_ptr<Sample> sample;
    std::vector<std::unique_ptr<TFile>> files;
    bool fit{};
    bool inPublicResults{};
};

}; // namespace TNAnalysis::Histograms

#endif // TN_HISTOGRAMS_SOURCE_
