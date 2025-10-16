#ifndef TN_VARIATION_
#define TN_VARIATION_

#include "common/QuantityRange.h"
#include "common/enums/Config.h"

#include <string>
#include <unordered_map>
#include <vector>

namespace TNAnalysis
{

struct Variation {
    explicit Variation(std::string id_,
                       LeptonSign::Type sign_ = LeptonSign::AnySign,
                       LeptonChannel::Type channel_ = LeptonChannel::Unknown,
                       std::string label_ = "",
                       bool truthMatch_ = false,
                       bool excluded_ = false,
                       bool recoOnly_ = false,
                       bool mcOnly_ = false);

    std::string id;
    std::string name;
    std::string prefix;
    std::string label;
    std::vector<Quantity::Range> ranges;
    std::vector<Quantity::Range> cutout;
    LeptonSign::Type sign;
    LeptonChannel::Type channel;
    bool truthMatch;
    bool excluded;
    bool recoOnly;
    bool mcOnly;
    bool disableUnfolding{};

    [[nodiscard]] bool isInclusive() const;
    [[nodiscard]] bool ignored(bool truth,
                               bool mc) const;

    [[nodiscard]] Variation unmatchedVariation() const;
};

struct VariationCutFlow {
    std::vector<std::string> list;
    std::unordered_map<std::string, double> unit;
    std::unordered_map<std::string, double> weighted;
};

std::string cutflowLabel(const std::string &id);

} // namespace TNAnalysis

#endif // TN_VARIATION_
