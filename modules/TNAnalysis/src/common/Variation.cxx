#include "common/Variation.h"

#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/enums/Config.h"
#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"

#include <string>
#include <utility>

namespace TNAnalysis
{

Variation::Variation(std::string id_,
                     LeptonSign::Type sign_,
                     LeptonChannel::Type channel_,
                     std::string label_,
                     bool truthMatch_,
                     bool excluded_,
                     bool recoOnly_,
                     bool mcOnly_)
    : id(std::move(id_)),
      label(std::move(label_)),
      sign(sign_),
      channel(channel_),
      truthMatch(truthMatch_),
      excluded(excluded_),
      recoOnly(recoOnly_),
      mcOnly(mcOnly_)
{
    if (channel == LeptonChannel::Unknown) {
        throw RuntimeError("variation: unknown channel", ConfigError::GenericConfigurationError);
    }

    if (truthMatch) {
        id = "matched_" + id;
    }

    if (sign != LeptonSign::AnySign) {
        if (!prefix.empty()) {
            prefix += "_";
        }
        prefix += LeptonSign::string(sign);
    }

    const std::string channelId = LeptonChannel::id(channel);
    if (!channelId.empty()) {
        if (!prefix.empty()) {
            prefix += "_";
        }
        prefix += channelId;
    }

    if (!id.empty() && !prefix.empty()) {
        name = prefix + "_" + id;
    } else {
        name = id;
    }
}

bool Variation::isInclusive() const
{
    return channel == LeptonChannel::SingleLepton || channel == LeptonChannel::DiLepton || channel == LeptonChannel::TriLepton || channel == LeptonChannel::FourLepton;
}

bool Variation::ignored(bool truth,
                        bool mc) const
{
    if (truth && (recoOnly || truthMatch)) {
        return true;
    }

    if (!mc && (mcOnly || truthMatch)) {
        return true;
    }

    return false;
}

std::string cutflowLabel(const std::string &id)
{
    if (id == "initial") {
        return "Initial sum of weights";
    }
    if (id == "all") {
        return "Preselection";
    }
    if (id == "number_of_jets") {
        return "Number of jets";
    }
    if (id == "event_cleaning") {
        return "Event cleaning";
    }
    if (id == "crack_veto_cleaning") {
        return "Crack veto cleaning";
    }
    if (id == "triggers") {
        return "Triggers";
    }
    if (id == "one_loose_lepton") {
        return "One loose lepton";
    }
    if (id == "two_loose_leptons") {
        return "Two loose leptons";
    }
    if (id == "three_loose_leptons") {
        return "Three loose leptons";
    }
    if (id == "one_truth_matched_loose_lepton"
        || id == "two_truth_matched_loose_leptons"
        || id == "three_truth_matched_loose_leptons"
        || id == "four_truth_matched_loose_leptons") {
        return "Truth matching";
    }
    if (id == "one_trigger_matched_loose_lepton"
        || id == "two_trigger_matched_loose_leptons"
        || id == "three_trigger_matched_loose_leptons"
        || id == "four_trigger_matched_loose_leptons") {
        return "Trigger matching";
    }
    if (id == "one_tight_lepton") {
        return "One tight lepton";
    }
    if (id == "two_tight_leptons") {
        return "Two tight leptons";
    }
    if (id == "three_tight_leptons") {
        return "Three tight leptons";
    }
    if (id == "charge") {
        return "Charge";
    }
    if (id == "passes_bad_muon_veto") {
        return "Bad muon veto";
    }
    if (id == "channel") {
        return "Analysis channel";
    }
    if (id == "range_cutout") {
        return "Selection cutout";
    }

    const std::string rangePrefix = "range_";
    if (id.starts_with(rangePrefix)) {
        return Quantity::latex(Quantity::type(id.substr(rangePrefix.size())));
    }

    return id;
}

Variation Variation::unmatchedVariation() const
{
    Variation v = *this;
    v.id = replaceAll(v.id, "matched_", "");
    v.name = replaceAll(v.name, "matched_", "");
    return v;
}

} // namespace TNAnalysis
