#include "fill/mode/FakeElectronTPFill.h"
#include "fill/FillAlgorithm.h"

#include "common/LorentzChargeVector.h"
#include "common/Quantity.h"
#include "common/Triggers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "common/enums/WorkingPoints.h"
#include "common/histograms/H3D.h"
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

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

namespace TNAnalysis
{

FakeElectronTPFill::FakeElectronTPFill(ConfigManager *config,
                                       SampleInfoManager *sampleInfo,
                                       SystematicsManager *systematics,
                                       std::unique_ptr<TChain> chain)
    : FillAlgorithm(config, sampleInfo, systematics, std::move(chain)) {}

void FakeElectronTPFill::init()
{
    // Set the trigger configuration
    trigger()->configure(Trigger::SingleMuon);

    // Override muon WP
    config()->globalConfig()->overrideMuonRecoTight(MuonReco::Tight);

    // Calculate max pt and max MET
    double maxTight = -1;
    double maxLoose = -1;
    double maxTightMET = -1;
    double maxLooseMET = -1;
    for (const Histograms::H3D &h : config()->jobConfig()->histograms3D()) {
        if (h.quantityX == Quantity::PtTight) {
            maxTight = h.binEdgesX[h.binEdgesX.size() - 1];
            maxTightMET = h.binEdgesZ[h.binEdgesZ.size() - 1];
        } else if (h.quantityX == Quantity::PtStrictlyLoose) {
            maxLoose = h.binEdgesX[h.binEdgesX.size() - 1];
            maxLooseMET = h.binEdgesZ[h.binEdgesZ.size() - 1];
        }
    }

    if (maxTight != maxLoose) {
        std::cerr << "Warning: Tight and loose max pt do not match\n";
    }

    if (maxTightMET != maxLooseMET) {
        std::cerr << "Warning: Tight and loose max MET do not match\n";
    }

    _ptMax = maxTight;
    _metMax = maxTightMET;
}

void FakeElectronTPFill::processEvent(double weight)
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

    const size_t &i = electrons()->loose().front();
    const std::vector<LorentzChargeVector> lep_v{electrons()->createVector(i)};
    const LorentzChargeVector &v = lep_v.front();

    // Build event data
    const std::vector<LorentzChargeVector> dummy;
    auto eventData = std::make_unique<EventData>(missingET()->vectorPtr(), jets()->vectorsLight(), lep_v, dummy);
    eventData->setBJets(jets()->vectorsB());

    bool passed{};
    for (const Variation &variation : config()->jobConfig()->variations()) {
        if (!validateRanges(variation, eventData.get(), &baseWeight)) {
            continue;
        }

        if (!electrons()->tight().empty()) {
            double weight = baseWeight;
            weight *= electrons()->process(Selection::Tight);

            fillCommon(variation, weight);

            fillValue(variation, Quantity::PtTight, std::min(_ptMax - 1, v.Pt()), weight);
            fillValue(variation, Quantity::EtaTight, v.Eta(), weight);
            fillValue(variation, Quantity::EtaCCTight, electrons()->caloClusterEta(i), weight);
            fillValue(variation, Quantity::METTight, std::min(_metMax - 1, missingET()->vector().Pt()), weight);

            fillValue(variation, Quantity::PtTight, Quantity::EtaCCTight, Quantity::METTight, std::min(_ptMax - 1, v.Pt()), std::abs(electrons()->caloClusterEta(i)), std::min(_metMax - 1, missingET()->vector().Pt()), weight);
        }

        if (!electrons()->strictlyLoose().empty()) {
            double weight = baseWeight;
            weight *= electrons()->process(Selection::StrictlyLoose);

            fillCommon(variation, weight);

            fillValue(variation, Quantity::PtStrictlyLoose, std::min(_ptMax - 1, v.Pt()), weight);
            fillValue(variation, Quantity::EtaStrictlyLoose, v.Eta(), weight);
            fillValue(variation, Quantity::EtaCCStrictlyLoose, electrons()->caloClusterEta(i), weight);
            fillValue(variation, Quantity::METStrictlyLoose, std::min(_metMax - 1, missingET()->vector().Pt()), weight);

            fillValue(variation, Quantity::PtStrictlyLoose, Quantity::EtaCCStrictlyLoose, Quantity::METStrictlyLoose, std::min(_ptMax - 1, v.Pt()), std::abs(electrons()->caloClusterEta(i)), std::min(_metMax - 1, missingET()->vector().Pt()), weight);
        }

        // fake composition
        if (truthMode() == Truth::FakeOnly) {
            fillFakeLeptons(variation, electrons()->tightFakes(), {}, weight);
        }

        passed = true;
    }

    if (passed) {
        increaseCounter();
    }
}

} // namespace TNAnalysis
