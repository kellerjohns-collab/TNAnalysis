#include "fill/mode/MultiJetFill.h"
#include "fill/FillAlgorithm.h"

#include "common/Constants.h"
#include "common/LorentzChargeVector.h"
#include "common/SystematicsHelpers.h"
#include "common/Triggers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Systematics.h"
#include "config/JobConfig.h"
#include "fill/EventData.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"
#include "fill/readers/EventReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/TriggerReader.h"
#include "fill/readers/TruthJetReader.h"
#include "fill/readers/TruthMETReader.h"
#include "fill/readers/TruthTopReader.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis
{

MultiJetFill::MultiJetFill(ConfigManager *config,
                           SampleInfoManager *sampleInfo,
                           SystematicsManager *systematics,
                           std::unique_ptr<TChain> chain)
    : FillAlgorithm(config, sampleInfo, systematics, std::move(chain)) {}

void MultiJetFill::init()
{
    trigger()->configure(Trigger::Multijet);
}

void MultiJetFill::processEvent(double weight)
{
    double baseWeight = weight;

    if (!validateJets(&baseWeight)) {
        return;
    }
    addToCutFlow("number_of_jets", baseWeight);

    if (event()->crackVetoCleaning()) {
        return;
    }
    addToCutFlow("crack_veto_cleaning", baseWeight);

    const LeptonChannel::Type channel = validateChannel(Fill::ZeroLepton, &baseWeight);
    if (channel == LeptonChannel::Unknown) {
        return;
    }

    addToCutFlow("zero_leptons", baseWeight);

    processMultijetEvent(channel, baseWeight);
}

void MultiJetFill::processMultijetEvent(LeptonChannel::Type channel,
                                        double baseWeight)
{
    std::unique_ptr<EventData> eventData;
    if (sampleInfo()->isTruth()) {
        const std::vector<LorentzChargeVector> &jet_v = truthJets()->vectorsLight();
        const std::vector<LorentzChargeVector> &bjet_v = truthJets()->vectorsB();
        const std::vector<LorentzChargeVector> &cjet_v = truthJets()->vectorsC();

        // Build event data
        eventData = std::make_unique<EventData>(truthMissingET()->vectorPtr(), jet_v);
        eventData->setBJets(bjet_v);
        eventData->setCJets(cjet_v);

        // fill also truth information although duplicated
        truthSelection(eventData.get());
    } else {
        const std::vector<LorentzChargeVector> &jet_v = jets()->vectorsLight();
        const std::vector<LorentzChargeVector> &bjet_v = jets()->vectorsB();
        const std::vector<LorentzChargeVector> &cjet_v = jets()->vectorsC();

        // Build event data
        eventData = std::make_unique<EventData>(missingET()->vectorPtr(), jet_v);
        eventData->setBJets(bjet_v);
        eventData->setCJets(cjet_v);

        if (sampleInfo()->isMC()) {
            truthSelection(eventData.get());
        }
    }

    bool passed{};
    for (const Variation &variation : config()->jobConfig()->variations()) {
        if (variation.channel != channel) {
            continue;
        }

        addToCutFlow("channel", baseWeight, &variation);

        if (variation.truthMatch && !validateTruthMatch(channel, variation, eventData.get(), &baseWeight)) {
            continue;
        }

        if (!validateRanges(variation, eventData.get(), &baseWeight)) {
            continue;
        }

        // Common fill
        if (!sys()->theoryNominalOnly() && sys()->current().type == Systematics::Theory) {
            for (const Systematics::Info &sys : sys()->getSet(Systematics::Theory)) {
                double ratio = event()->MCEventWeight(sys.name) / event()->MCEventWeight();
                if (sampleInfo()->isSignal()) {
                    ratio *= sampleInfo()->initialSumOfWeightsForSys(event()->MCRunNumber(), event()->MCChannelNumber(), std::string(Systematics::TreeNominal))
                             / sampleInfo()->initialSumOfWeightsForSys(event()->MCRunNumber(), event()->MCChannelNumber(), sys.name);
                }
                if (truthTops() != nullptr) { // Do ttbar reweighting
                    ratio *= truthTops()->ttbarNNLOReweighting(sys) / truthTops()->ttbarNNLOReweighting();
                }
                fillQuantities(variation, eventData.get(), baseWeight * ratio, event()->truthWeight() * ratio, sys.name);
            }
        } else {
            fillQuantities(variation, eventData.get(), baseWeight, event()->truthWeight());
        }

        // Jet labels
        fillJetLabels(variation, eventData.get(), baseWeight);

        passed = true;
    }

    if (passed) {
        increaseCounter();
    }
}

} // namespace TNAnalysis
