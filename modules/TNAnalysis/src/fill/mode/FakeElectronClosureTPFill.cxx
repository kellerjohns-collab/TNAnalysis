#include "fill/mode/FakeElectronClosureTPFill.h"
#include "fill/FillAlgorithm.h"

#include "common/LorentzChargeVector.h"
#include "common/Quantity.h"
#include "common/Triggers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "common/enums/WorkingPoints.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "fill/EventData.h"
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

FakeElectronClosureTPFill::FakeElectronClosureTPFill(ConfigManager *config,
                                                     SampleInfoManager *sampleInfo,
                                                     SystematicsManager *systematics,
                                                     std::unique_ptr<TChain> chain)
    : FillAlgorithm(config, sampleInfo, systematics, std::move(chain)) {}

void FakeElectronClosureTPFill::init()
{
    // Set the trigger configuration
    trigger()->configure(Trigger::SingleMuon);

    // Override muon WP
    config()->globalConfig()->overrideMuonRecoTight(MuonReco::Tight);
}

void FakeElectronClosureTPFill::processEvent(double weight)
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

    // Exactly one muon is required
    if (muons()->groupAndCount(false) != 1) {
        return;
    }
    addToCutFlow("one_loose_muon", baseWeight);

    // Exactly one truth-matched tight muon is required
    muons()->groupAndCount(true);
    if (muons()->tight().size() != 1) {
        return;
    }
    addToCutFlow("one_truth_matched_tight_muon", baseWeight);

    // Exactly one trigger-matched muon
    if (!trigger()->match({}, muons()->tight(), {}, &baseWeight)) {
        return;
    }
    addToCutFlow("one_trigger_matched_tight_muon", baseWeight);

    // Apply bad muon veto
    if (muons()->applyBadMuonVeto()) {
        return;
    }
    addToCutFlow("passes_bad_muon_veto", baseWeight);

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

    baseWeight *= muons()->process(Selection::Tight);

    // Pass the tag lepton pt cut
    if (muons()->vectorsTight().back().Pt() < config()->jobConfig()->tagLeptonPtMin()) {
        return;
    }
    addToCutFlow("tag_lepton_pt", baseWeight);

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
