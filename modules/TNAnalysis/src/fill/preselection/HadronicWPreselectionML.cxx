#include "fill/preselection/HadronicWPreselectionML.h"
#include "fill/FillAlgorithm.h"

#include "common/Helpers.h"
#include "common/LorentzChargeVector.h"
#include "common/Quantity.h"
#include "common/Triggers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "config/ConfigManager.h"
#include "config/JobConfig.h"
#include "fill/EventData.h"
#include "fill/SampleInfoManager.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/EventReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"
#include "fill/readers/PhotonReader.h"
#include "fill/readers/PreselectionReader.h"
#include "fill/readers/TriggerReader.h"

#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

namespace TNAnalysis
{

HadronicWPreselectionML::HadronicWPreselectionML(ConfigManager *config,
                                                 SampleInfoManager *sampleInfo,
                                                 SystematicsManager *systematics,
                                                 std::unique_ptr<TChain> chain)
    : FillAlgorithm(config, sampleInfo, systematics, std::move(chain))
{
    setupPreselection();
}

void HadronicWPreselectionML::init()
{
    trigger()->configure(Trigger::SingleLepton);
}

void HadronicWPreselectionML::processEvent(double weight)
{
    const double baseWeight = weight;
    double correctionWeight = 1;

    if (!validateJets(&correctionWeight)) {
        return;
    }
    addToCutFlow("number_of_jets", baseWeight * correctionWeight);

    if (event()->crackVetoCleaning()) {
        return;
    }
    addToCutFlow("crack_veto_cleaning", baseWeight * correctionWeight);

    const LeptonChannel::Type channel = validateChannel(Fill::SingleLeptonPreselection, &correctionWeight, baseWeight);
    if (channel == LeptonChannel::Unknown) {
        return;
    }

    if (!hasFakeLeptons() && !hasFakesManager()) {
        addToCutFlow("one_tight_lepton", baseWeight * correctionWeight);

        processTrueEvent(channel, baseWeight, correctionWeight);
    } else if (hasFakesManager()
               && electrons()->looseFakes().empty()
               && muons()->looseFakes().empty()) {
        processFakeEvent(channel, baseWeight, correctionWeight);
    }
}

void HadronicWPreselectionML::processTrueEvent(LeptonChannel::Type channel,
                                               double baseWeight,
                                               double correctionWeight)
{
    double weight = correctionWeight;
    weight *= electrons()->process(Selection::Tight);
    weight *= muons()->process(Selection::Tight);

    event()->setCorrectionWeight(weight);

    weight *= baseWeight;

    const std::vector<LorentzChargeVector> jet_v = jets()->vectorsLight();
    const std::vector<LorentzChargeVector> bjet_v = jets()->vectorsB();
    const std::vector<LorentzChargeVector> cjet_v = jets()->vectorsC();
    const std::vector<LorentzChargeVector> &el_v = electrons()->vectorsTight();
    const std::vector<LorentzChargeVector> &mu_v = muons()->vectorsTight();

    // Build event data
    auto eventData = std::make_unique<EventData>(missingET()->vectorPtr(), jet_v, el_v, mu_v);
    eventData->setBJets(bjet_v);
    eventData->setCJets(cjet_v);
    if (photons() != nullptr) {
        eventData->setPhotons(photons()->vectors());
    }
    if (sampleInfo()->isMC()) {
        truthSelection(eventData.get());
    }

    if (!validateLeptonPt(eventData->leptons())) {
        return;
    }

    pairSelection(eventData.get());

    bool passed{};
    for (const Variation &variation : config()->jobConfig()->variations()) {
        if (variation.channel != channel) {
            continue;
        }

        addToCutFlow("channel", weight, &variation);

        if (!validateCharge(eventData->leptons(), variation, &weight)) {
            continue;
        }

        if (variation.truthMatch && !validateTruthMatch(channel, variation, eventData.get(), &weight)) {
            continue;
        }

        if (!validateRanges(variation, eventData.get(), &weight)) {
            continue;
        }

        // Fill jets
        bool valid{true};
        std::vector<LorentzChargeVector> lightJets = jets()->vectorsLight();
        for (size_t i{}; i < lightJets.size() - 1; i++) {
            for (size_t j{i + 1}; j < lightJets.size(); j++) {
                eventData->setLightJets({lightJets[i], lightJets[j]});

                preselectionReader()->setRunNumber(outputTree(variation), event()->runNumber());
                preselectionReader()->setEventNumber(outputTree(variation), event()->eventNumber());
                preselectionReader()->setEventWeight(outputTree(variation), static_cast<float>(weight));
                for (const Quantity::Type q : config()->jobConfig()->quantitiesML()) {
                    preselectionReader()->setQuantityValue(outputTree(variation), q, static_cast<float>(getQuantityValue(q, eventData.get(), &valid)));
                }

                // Fill the tree
                outputTree(variation)->Fill();
            }
        }

        passed = true;
    }

    if (passed) {
        increaseCounter();
    }
}

void HadronicWPreselectionML::processFakeEvent(LeptonChannel::Type channel,
                                               double /* baseWeight */,
                                               double correctionWeight)
{
    double weight = correctionWeight;
    weight *= electrons()->process(Selection::Tight);
    weight *= electrons()->process(Selection::StrictlyLoose);
    weight *= muons()->process(Selection::Tight);
    weight *= muons()->process(Selection::StrictlyLoose);

    event()->setCorrectionWeight(weight);

    const std::vector<LorentzChargeVector> el_v = join<LorentzChargeVector>(electrons()->vectorsTight(), electrons()->vectorsStrictlyLoose());
    const std::vector<LorentzChargeVector> mu_v = join<LorentzChargeVector>(muons()->vectorsTight(), muons()->vectorsStrictlyLoose());
    const std::vector<LorentzChargeVector> &jet_v = jets()->vectorsLight();
    const std::vector<LorentzChargeVector> &bjet_v = jets()->vectorsB();
    const std::vector<LorentzChargeVector> &cjet_v = jets()->vectorsC();

    // Build event data
    auto eventData = std::make_unique<EventData>(missingET()->vectorPtr(), jet_v, el_v, mu_v);
    eventData->setBJets(bjet_v);
    eventData->setCJets(cjet_v);
    if (photons() != nullptr) {
        eventData->setPhotons(photons()->vectors());
    }

    if (!validateLeptonPt(eventData->leptons())) {
        return;
    }

    pairSelection(eventData.get());

    bool passed{};
    for (const Variation &variation : config()->jobConfig()->variations()) {
        if (variation.channel != channel) {
            continue;
        }

        if (!validateCharge(eventData->leptons(), variation)) {
            continue;
        }

        if (variation.truthMatch && !validateTruthMatch(channel, variation, eventData.get())) {
            continue;
        }

        if (!validateRanges(variation, eventData.get())) {
            continue;
        }

        // Fill jets
        bool valid{true};
        std::vector<LorentzChargeVector> lightJets = jets()->vectorsLight();
        for (size_t i{}; i < lightJets.size() - 1; i++) {
            for (size_t j{i + 1}; j < lightJets.size(); j++) {
                eventData->setLightJets({lightJets[i], lightJets[j]});

                preselectionReader()->setRunNumber(outputTree(variation), event()->runNumber());
                preselectionReader()->setEventNumber(outputTree(variation), event()->eventNumber());
                preselectionReader()->setEventWeight(outputTree(variation), static_cast<float>(weight));
                for (const Quantity::Type q : config()->jobConfig()->quantitiesML()) {
                    preselectionReader()->setQuantityValue(outputTree(variation), q, static_cast<float>(getQuantityValue(q, eventData.get(), &valid)));
                }

                // Fill the tree
                outputTree(variation)->Fill();
            }
        }

        passed = true;
    }

    if (passed) {
        increaseCounter();
    }
}

} // namespace TNAnalysis
