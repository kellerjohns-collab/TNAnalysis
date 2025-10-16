#include "common/QuantityRange.h"

#include "common/Quantity.h"
#include "common/enums/Config.h"

#include <algorithm>
#include <cfloat>

namespace TNAnalysis::Quantity
{

bool Range::validate(Type q,
                     double value) const
{
    if (q != quantity) {
        return true;
    }

    if (inversed) {
        return lower + constant > value || upper + constant <= value;
    }

    return ((lower == DBL_MIN || lower + constant <= value) && (upper == DBL_MAX || upper + constant > value))
           || (lower == upper && value == lower + constant);
}

bool Range::validate(Type q,
                     double value,
                     double scaleValue) const
{
    if (q != quantity) {
        return true;
    }

    if (inversed) {
        return lower * scaleValue + constant > value || upper * scaleValue + constant <= value;
    }

    return ((lower == DBL_MIN || lower * scaleValue + constant <= value) && (upper == DBL_MAX || upper * scaleValue + constant > value))
           || (lower == upper && value == lower * scaleValue + constant);
}

bool Range::validate(Type q,
                     double value,
                     LeptonChannel::Type channel) const
{
    if (channels.empty() || std::ranges::find(channels, channel) != channels.end()) {
        return validate(q, value);
    }

    return true;
}

bool Range::validate(Type q,
                     double value,
                     double scaleValue,
                     LeptonChannel::Type channel) const
{
    if (channels.empty() || std::ranges::find(channels, channel) != channels.end()) {
        return validate(q, value, scaleValue);
    }

    return true;
}

} // namespace TNAnalysis::Quantity
