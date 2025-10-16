#ifndef TN_HISTOGRAMS_H3D_
#define TN_HISTOGRAMS_H3D_

#include "common/Quantity.h"
#include "common/Variation.h"

#include <TH3.h>

#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis::Histograms
{

struct H3D {
    H3D(Quantity::Type quantityX_,
        const std::vector<double> &binEdgesX_,
        Quantity::Type quantityY_,
        std::vector<double> binEdgesY_,
        Quantity::Type quantityZ_,
        std::vector<double> binEdgesZ_,
        std::string suffix_ = "",
        const Variation *variation = nullptr)
        : variation(variation),
          quantityX(quantityX_), binEdgesX(binEdgesX_), binEdgesXOrig(binEdgesX_),
          quantityY(quantityY_), binEdgesY(std::move(binEdgesY_)),
          quantityZ(quantityZ_), binEdgesZ(std::move(binEdgesZ_)),
          suffix(std::move(suffix_))

    {
        prefix = variation != nullptr ? variation->name : "";
        name = Quantity::name(quantityX, quantityY, quantityZ, suffix, prefix);
        nameWithoutSuffix = Quantity::name(quantityX, quantityY, quantityZ, "", prefix);
    }

    [[nodiscard]] std::unique_ptr<TH3> create() const;

    [[nodiscard]] static std::unique_ptr<TH3> rebin(const TH3 *histOrig,
                                                    const std::vector<double> &binEdgesX,
                                                    const std::vector<double> &binEdgesY,
                                                    const std::vector<double> &binEdgesZ);

    const Variation *const variation; // NOLINT(cppcoreguidelines-avoid-const-or-ref-data-members)
    Quantity::Type quantityX;
    std::vector<double> binEdgesX;
    std::vector<double> binEdgesXOrig;
    Quantity::Type quantityY;
    std::vector<double> binEdgesY;
    Quantity::Type quantityZ;
    std::vector<double> binEdgesZ;
    std::string name;
    std::string nameWithoutSuffix;
    std::string prefix;
    std::string suffix;
};

}; // namespace TNAnalysis::Histograms

#endif // TN_HISTOGRAMS_H3D_
