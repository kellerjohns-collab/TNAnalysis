#include "fill/mode/FakeElectronClosureFill.h"
#include "fill/FillAlgorithm.h"

#include "common/LorentzChargeVector.h"
#include "common/Quantity.h"
#include "common/Triggers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "config/ConfigManager.h"
#include "config/JobConfig.h"
#include "fill/EventData.h"
#include "fill/ml/FakesMLManager.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/EventReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"
#include "fill/readers/TriggerReader.h"

#include <memory>
#include <utility>
#include <vector>

namespace TNAnalysis
{

FakeElectronClosureFill::FakeElectronClosureFill(ConfigManager *config,
                                                 SampleInfoManager *sampleInfo,
                                                 SystematicsManager *systematics,
                                                 std::unique_ptr<TChain> chain)
    : FillAlgorithm(config, sampleInfo, systematics, std::move(chain)) {}

void FakeElectronClosureFill::init()
{
    // Set the trigger configuration
    trigger()->configure(Trigger::SingleElectronFakes);
}

void FakeElectronClosureFill::processEvent(double weight)
{
    double baseWeight = weight;

    if (!trigger()->validate()) {
        return;
    }
    addToCutFlow("triggers", baseWeight);

    if (!validateJets(&baseWeight)) {
        return;
    }
    addToCutFlow("number_of_jets", baseWeight);

    if (event()->crackVetoCleaning()) {
        return;
    }
    addToCutFlow("crack_veto_cleaning", baseWeight);

    // No muons should be in the event
    if (muons()->groupAndCount(false) != 0) {
        return;
    }
    addToCutFlow("no_muons", baseWeight);

    // Exactly one electron is required
    if (electrons()->groupAndCount(false) != 1) {
        return;
    }
    addToCutFlow("one_loose_electron", baseWeight);

    // Exactly one truth-matched electron is required
    if (electrons()->groupAndCount(true) != 1) {
        return;
    }
    addToCutFlow("one_truth_matched_loose_electron", baseWeight);

    // Exactly one trigger-matched electron
    if (!trigger()->match(electrons()->loose(), {}, {}, &baseWeight, true)) {
        return;
    }
    addToCutFlow("one_trigger_matched_loose_electron", baseWeight);

    const LorentzChargeVector v = electrons()->createVector(electrons()->loose().front());
    const std::vector<LorentzChargeVector> lep_v = {v};

    // Build event data
    const std::vector<LorentzChargeVector> dummy;
    auto eventData = std::make_unique<EventData>(missingET()->vectorPtr(), jets()->vectorsLight(), lep_v, dummy);
    eventData->setBJets(jets()->vectorsB());
    const LorentzChargeVector transverse = transverseVector(eventData->leptons(), eventData->MET());

    bool passed{};
    for (const Variation &variation : config()->jobConfig()->variations()) {
        if (!validateRanges(variation, eventData.get(), &baseWeight)) {
            continue;
        }

        if (electrons()->tight().size() == 1) {
            if (truthMode() == Truth::FakeOnly) {
                if (!electrons()->tightFakes().empty()) {
                    addToCutFlow("fake_leptons", baseWeight);
                } else {
                    return;
                }
            }

            double weight = baseWeight;
            weight *= electrons()->process(Selection::Tight);

            fillValue(variation, Quantity::Ptl1, v.Pt(), weight);
            fillValue(variation, Quantity::Etal1, v.Eta(), weight);
            fillValue(variation, Quantity::TransverseMass, transverse.M(), weight);

            fillCommon(variation, weight);

            // fake composition
            if (truthMode() == Truth::FakeOnly) {
                fillFakeLeptons(variation, electrons()->tightFakes(), {}, weight);
            }

            passed = true;
        } else if (hasFakesManager() && electrons()->looseFakes().empty()) {
            double weight = -baseWeight;
            weight *= electrons()->process(Selection::StrictlyLoose);

            if (mlElectronFakesManager() != nullptr) {
                weight *= static_cast<double>(mlElectronFakesManager()->evaluate());
            }

            fillValue(variation, Quantity::Ptl1, v.Pt(), weight, "fakes");
            fillValue(variation, Quantity::Etal1, v.Eta(), weight, "fakes");
            fillValue(variation, Quantity::TransverseMass, transverse.M(), weight, "fakes");

            fillCommon(variation, weight, "fakes");

            passed = true;
        }
    }

    if (passed) {
        increaseCounter();
    }
}

} // namespace TNAnalysis
