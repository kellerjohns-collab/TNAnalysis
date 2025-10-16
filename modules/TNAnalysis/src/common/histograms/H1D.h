#ifndef TN_HISTOGRAMS_H1D_
#define TN_HISTOGRAMS_H1D_

#include "common/Quantity.h"
#include "common/Variation.h"
#include "common/enums/Plotting.h"
#include "common/histograms/Helpers.h"
#include "common/histograms/Source.h"

#include <TFile.h>
#include <TH1.h>

#include <libs/json.hpp>
using json = nlohmann::json;

#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis::Histograms
{

struct H1D {
    H1D(Quantity::Type quantity_,
        std::vector<double> binEdges_,
        bool logx_ = false,
        bool logy_ = false,
        std::string suffix_ = "",
        const Variation *variation_ = nullptr)
        : variation(variation_), quantity(quantity_), suffix(std::move(suffix_)),
          logx(logx_), logy(logy_),
          _binEdges(std::move(binEdges_))
    {
        prefix = variation != nullptr ? variation->name : "";
        name = Quantity::name(quantity, suffix, prefix);
        nameWithoutSuffix = Quantity::name(quantity, "", prefix);

        _binEdgesNoLast = std::vector<double>(_binEdges.begin(), _binEdges.end() - 1);
    }

    [[nodiscard]] const std::vector<double> &binEdges(const Options &options) const;

    [[nodiscard]] std::unique_ptr<TH1> create(bool final = false) const;

    [[nodiscard]] std::unique_ptr<TH1> retrieve(const Source &source,
                                                const std::string &tree,
                                                const std::string &suffixOverride = "",
                                                bool optional = false) const;
    [[nodiscard]] std::unique_ptr<TH1> retrieve(const std::unique_ptr<TFile> &file,
                                                const std::string &tree,
                                                const std::string &suffixOverride = "",
                                                bool optional = false) const;

    [[nodiscard]] std::unique_ptr<TH1> retrieveAndProcess(const Source &source,
                                                          const Options &options,
                                                          const std::string &tree,
                                                          const std::string &suffixOverride = "",
                                                          bool optional = false) const;
    [[nodiscard]] std::unique_ptr<TH1> retrieveAndProcess(const std::unique_ptr<TFile> &file,
                                                          const Options &options,
                                                          const std::string &tree,
                                                          const std::string &suffixOverride = "",
                                                          bool optional = false) const;
    [[nodiscard]] std::unique_ptr<TH1> retrieveAndProcess(const json &data,
                                                          const Source &source,
                                                          const Options &options,
                                                          const std::string &type) const;

    static std::unique_ptr<TH1> removeLastBin(TH1 *hist,
                                              const std::vector<double> &binEdgesNoLast);
    static void divideByBinWidth(TH1 *hist);
    static void processNegativeBins(TH1 *hist);
    static void processOverflow(TH1 *hist,
                                bool disableOverflow = false);
    static void processUnderflow(TH1 *hist,
                                 bool disableOverflow = false);

    [[nodiscard]] static std::unique_ptr<TH1> rebin(const TH1 *histOrig,
                                                    const std::vector<double> &binEdges,
                                                    const std::string &name = "");

    // NOLINTBEGIN(cppcoreguidelines-non-private-member-variables-in-classes,misc-non-private-member-variables-in-classes)
    const Variation *const variation; // NOLINT(cppcoreguidelines-avoid-const-or-ref-data-members)
    Quantity::Type quantity;
    std::string name;
    std::string nameWithoutSuffix;
    std::string suffix;
    std::string prefix;
    float ymin{};
    float ymax{};
    float yminUnfolded{};
    float ymaxUnfolded{};
    float ratioMin{};
    float ratioMax{};
    float sysMax{};
    float sysMaxTheory{};
    int ratioDivisions{};
    bool logx{};
    bool logy{};
    bool logyAuto{};
    Ratio::Type ratio{Ratio::Normal};
    bool fit{};
    bool systematics{};
    bool exported{};
    bool keepOverflowBin{};
    uint8_t legendColumns{2};
    bool legendSignalLeft{};
    bool labelsBottom{};
    bool reverseSignificance{};
    std::vector<std::string> variations;
    // NOLINTEND(cppcoreguidelines-non-private-member-variables-in-classes,misc-non-private-member-variables-in-classes)

private:
    std::vector<double> _binEdges;
    std::vector<double> _binEdgesNoLast;
};

}; // namespace TNAnalysis::Histograms

#endif // TN_HISTOGRAMS_H1D_
