#ifndef TN_HISTOGRAMS_H2D_
#define TN_HISTOGRAMS_H2D_

#include "common/Quantity.h"
#include "common/Variation.h"
#include "common/histograms/Helpers.h"
#include "common/histograms/Source.h"

#include <TFile.h>
#include <TH2.h>

#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis::Histograms
{

struct H2D {
    H2D(Quantity::Type quantityX_,
        std::vector<double> binEdgesX_,
        Quantity::Type quantityY_,
        std::vector<double> binEdgesY_,
        bool logx_ = false,
        bool logy_ = false,
        std::string suffix_ = "",
        const Variation *variation = nullptr)
        : variation(variation),
          quantityX(quantityX_),
          quantityY(quantityY_),
          suffix(std::move(suffix_)),
          logx(logx_), logy(logy_),
          _binEdgesX(std::move(binEdgesX_)),
          _binEdgesY(std::move(binEdgesY_))
    {
        prefix = variation != nullptr ? variation->name : "";
        name = Quantity::name(quantityX, quantityY, suffix, prefix);
        nameWithoutSuffix = Quantity::name(quantityX, quantityY, "", prefix);

        _binEdgesXNoLast = std::vector<double>(_binEdgesX.begin(), _binEdgesX.end() - 1);
        _binEdgesYNoLast = std::vector<double>(_binEdgesY.begin(), _binEdgesY.end() - 1);
    }

    [[nodiscard]] const std::vector<double> &binEdgesX(const Options &options) const;
    [[nodiscard]] const std::vector<double> &binEdgesY(const Options &options) const;

    [[nodiscard]] std::unique_ptr<TH2> create(bool final = false,
                                              bool transposed = false) const;

    [[nodiscard]] std::unique_ptr<TH2> retrieve(const Source &source,
                                                const std::string &tree,
                                                const std::string &suffixOverride = "",
                                                bool optional = false) const;
    [[nodiscard]] std::unique_ptr<TH2> retrieve(const std::unique_ptr<TFile> &file,
                                                const std::string &tree,
                                                const std::string &suffixOverride = "",
                                                bool optional = false) const;
    [[nodiscard]] std::unique_ptr<TH2> retrieveAndProcess(const Source &source,
                                                          const Options &options,
                                                          const std::string &tree,
                                                          const std::string &suffixOverride = "",
                                                          bool optional = false) const;
    [[nodiscard]] std::unique_ptr<TH2> retrieveAndProcess(const std::unique_ptr<TFile> &file,
                                                          const Options &options,
                                                          const std::string &tree,
                                                          const std::string &suffixOverride = "",
                                                          bool optional = false) const;

    static std::unique_ptr<TH2> removeLastBin(TH2 *hist,
                                              const std::vector<double> &binEdgesXNoLast,
                                              const std::vector<double> &binEdgesYNoLast);
    static void processNegativeBins(TH2 *hist);
    static void processOverflow(TH2 *hist,
                                bool disableOverflow = false);
    static void processUnderflow(TH2 *hist,
                                 bool disableOverflow = false);
    static void clearUnderOverflow(TH2 *hist);

    [[nodiscard]] static std::unique_ptr<TH2> rebin(const TH2 *histOrig,
                                                    const std::vector<double> &binEdgesX,
                                                    const std::vector<double> &binEdgesY,
                                                    const std::string &name = "");

    // NOLINTBEGIN(cppcoreguidelines-non-private-member-variables-in-classes,misc-non-private-member-variables-in-classes)
    const Variation *const variation; // NOLINT(cppcoreguidelines-avoid-const-or-ref-data-members)
    Quantity::Type quantityX;
    Quantity::Type quantityY;
    std::string name;
    std::string nameWithoutSuffix;
    std::string prefix;
    std::string suffix;
    float sysMax{};
    float sysMaxTheory{};
    bool logx;
    bool logy;
    bool systematics{};
    bool unfolded{};
    bool expanded{};
    bool keepOverflowBin{};
    std::vector<std::string> variations;
    // NOLINTEND(cppcoreguidelines-non-private-member-variables-in-classes,misc-non-private-member-variables-in-classes)

private:
    std::vector<double> _binEdgesX;
    std::vector<double> _binEdgesXNoLast;
    std::vector<double> _binEdgesY;
    std::vector<double> _binEdgesYNoLast;
};

}; // namespace TNAnalysis::Histograms

#endif // TN_HISTOGRAMS_H2D_
