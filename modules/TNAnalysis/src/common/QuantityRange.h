#ifndef TN_QUANTITYRANGE_
#define TN_QUANTITYRANGE_

#include "common/Quantity.h"
#include "common/enums/Config.h"

#include <utility>
#include <vector>

namespace TNAnalysis::Quantity
{

struct Range {
    Range(Type quantity_,
          double lower_,
          double upper_,
          bool inversed_ = false,
          bool optional_ = false,
          Type scale_ = Unknown,
          double constant_ = 0.,
          std::vector<LeptonChannel::Type> channels_ = {})
        : quantity(quantity_),
          lower(lower_), upper(upper_),
          inversed(inversed_),
          optional(optional_),
          scale(scale_),
          constant(constant_),
          channels(std::move(channels_)) {}

    Type quantity;
    double lower;
    double upper;
    bool inversed;
    bool optional;
    Type scale;
    double constant;
    std::vector<LeptonChannel::Type> channels;
    bool truthMatch{};
    bool cutout{};

    [[nodiscard]] bool validate(Type q,
                                double value) const;
    [[nodiscard]] bool validate(Type q,
                                double value,
                                double scaleValue) const;
    [[nodiscard]] bool validate(Type q,
                                double value,
                                LeptonChannel::Type channel) const;
    [[nodiscard]] bool validate(Type q,
                                double value,
                                double scaleValue,
                                LeptonChannel::Type channel) const;
};

} // namespace TNAnalysis::Quantity

#endif // TN_QUANTITYRANGE_
