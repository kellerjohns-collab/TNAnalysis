#include "fill/mode/MultiLeptonFill.h"
#include "fill/FillAlgorithm.h"

#include "common/Constants.h"
#include "common/Helpers.h"
#include "common/LorentzChargeVector.h"
#include "common/SystematicsHelpers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "common/enums/Systematics.h"
#include "config/ConfigManager.h"
#include "config/JobConfig.h"
#include "fill/EventData.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"
#include "fill/ml/FakesMLManager.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/EventReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"
#include "fill/readers/PhotonReader.h"
#include "fill/readers/TauReader.h"
#include "fill/readers/TruthElectronReader.h"
#include "fill/readers/TruthJetReader.h"
#include "fill/readers/TruthMETReader.h"
#include "fill/readers/TruthMuonReader.h"
#include "fill/readers/TruthTopReader.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis
{

MultiLeptonFill::MultiLeptonFill(ConfigManager *config,
                                 SampleInfoManager *sampleInfo,
                                 SystematicsManager *systematics,
                                 std::unique_ptr<TChain> chain)
    : FillAlgorithm(config, sampleInfo, systematics, std::move(chain)) {}

void MultiLeptonFill::processTrueEvent(LeptonChannel::Type channel,
                                       double baseWeight)
{
    double weight = baseWeight;
    std::unique_ptr<EventData> eventData;
    if (sampleInfo()->isTruth()) {
        const std::vector<LorentzChargeVector> &jet_v = truthJets()->vectorsLight();
        const std::vector<LorentzChargeVector> &bjet_v = truthJets()->vectorsB();
        const std::vector<LorentzChargeVector> &cjet_v = truthJets()->vectorsC();
        const std::vector<LorentzChargeVector> &el_v = truthElectrons()->vectors();
        const std::vector<LorentzChargeVector> &mu_v = truthMuons()->vectors();

        // Build event data
        eventData = std::make_unique<EventData>(truthMissingET()->vectorPtr(), jet_v, el_v, mu_v);
        eventData->setBJets(bjet_v);
        eventData->setCJets(cjet_v);

        eventData->setHadronicW(truthJets()->findHadronicW(config()->jobConfig()->hadronicWEstimationMode()));
        eventData->setLeptonicW(calculateLeptonicW(eventData->leptons(), *eventData->MET()));
	
        const std::vector<std::vector<LorentzChargeVector>> topsHadLep
            = calculateTruthHadronicLeptonicTop(eventData->leptons(), eventData->bJets(), eventData->hadronicW());

        if (!topsHadLep.empty()) {
            eventData->setHadronicTops(topsHadLep[0]);
            eventData->setLeptonicTops(topsHadLep[1]);
        }
	
        // fill also truth information although duplicated
        truthSelection(eventData.get());
    } else {
        if (truthMode() == Truth::FakeOnly) {
            if (!electrons()->tightFakes().empty() || !muons()->tightFakes().empty()) {
                addToCutFlow("fake_leptons", baseWeight);
            } else {
                return;
            }
        }

        weight *= electrons()->process(Selection::Tight);
        weight *= muons()->process(Selection::Tight);
        if (taus() != nullptr) {
            weight *= taus()->process(Selection::Tight);
        }
        const std::vector<LorentzChargeVector> &jet_v = jets()->vectorsLight();
        const std::vector<LorentzChargeVector> &bjet_v = jets()->vectorsB();
        const std::vector<LorentzChargeVector> &cjet_v = jets()->vectorsC();
        const std::vector<LorentzChargeVector> &el_v = electrons()->vectorsTight();
        const std::vector<LorentzChargeVector> &mu_v = muons()->vectorsTight();

        // Build event data
        eventData = std::make_unique<EventData>(missingET()->vectorPtr(), jet_v, el_v, mu_v);
        if (taus() != nullptr) {
            eventData->setTaus(taus()->vectorsTight());
        }
        eventData->setBJets(bjet_v);
        eventData->setCJets(cjet_v);
        if (photons() != nullptr) {
            eventData->setPhotons(photons()->vectors());
        }

        eventData->setHadronicW(jets()->findHadronicW(config()->jobConfig()->hadronicWEstimationMode()));
        eventData->setLeptonicW(calculateLeptonicW(eventData->leptons(), *eventData->MET()));

        const std::vector<std::vector<LorentzChargeVector>> topsHadLep
            = calculateHadronicLeptonicTop(eventData->leptons(), eventData->lightJets(), eventData->bJets(), eventData->hadronicW());
        if (!topsHadLep.empty()) {
            eventData->setHadronicTops(topsHadLep[0]);
            eventData->setLeptonicTops(topsHadLep[1]);
        }

        if (sampleInfo()->isMC()) {
            truthSelection(eventData.get());
        }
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
                fillQuantities(variation, eventData.get(), weight * ratio, event()->truthWeight() * ratio, sys.name);
            }
        } else {
            fillQuantities(variation, eventData.get(), weight, event()->truthWeight());
        }

        // Jet labels
        fillJetLabels(variation, eventData.get(), weight);

        // fake composition
        if (!sampleInfo()->isTruth() && truthMode() == Truth::FakeOnly) {
            fillFakeLeptons(variation, electrons()->tightFakes(), muons()->tightFakes(), weight);
        }

        // Momentum resolution
        if (!sampleInfo()->isTruth()) {
            fillMomentumResolution(variation, weight);
        }

        passed = true;
    }

    if (passed) {
        increaseCounter();
    }
}

void MultiLeptonFill::processFakeEvent(LeptonChannel::Type channel,
                                       double baseWeight)
{
    double weight = -baseWeight;
    weight *= electrons()->process(Selection::Tight);
    weight *= electrons()->process(Selection::StrictlyLoose);
    weight *= muons()->process(Selection::Tight);
    weight *= muons()->process(Selection::StrictlyLoose);

    if (mlElectronFakesManager() != nullptr) {
        weight *= static_cast<double>(mlElectronFakesManager()->evaluate());
    }

    if (taus() != nullptr) {
        weight *= taus()->process(Selection::Tight);
        weight *= taus()->process(Selection::StrictlyLoose);
    }

    const std::vector<LorentzChargeVector> el_v = join<LorentzChargeVector>(electrons()->vectorsTight(), electrons()->vectorsStrictlyLoose());
    const std::vector<LorentzChargeVector> mu_v = join<LorentzChargeVector>(muons()->vectorsTight(), muons()->vectorsStrictlyLoose());
    const std::vector<LorentzChargeVector> &jet_v = jets()->vectorsLight();
    const std::vector<LorentzChargeVector> &bjet_v = jets()->vectorsB();
    const std::vector<LorentzChargeVector> &cjet_v = jets()->vectorsC();

    // Build event data
    auto eventData = std::make_unique<EventData>(missingET()->vectorPtr(), jet_v, el_v, mu_v);
    if (taus() != nullptr) {
        eventData->setTaus(join<LorentzChargeVector>(taus()->vectorsTight(), taus()->vectorsStrictlyLoose()));
    }
    eventData->setBJets(bjet_v);
    eventData->setCJets(cjet_v);
    if (photons() != nullptr) {
        eventData->setPhotons(photons()->vectors());
    }

    eventData->setHadronicW(jets()->findHadronicW(config()->jobConfig()->hadronicWEstimationMode()));
    eventData->setLeptonicW(calculateLeptonicW(eventData->leptons(), *eventData->MET()));

    const std::vector<std::vector<LorentzChargeVector>> topsHadLep
        = calculateHadronicLeptonicTop(eventData->leptons(), eventData->lightJets(), eventData->bJets(), eventData->hadronicW());
    if (!topsHadLep.empty()) {
        eventData->setHadronicTops(topsHadLep[0]);
        eventData->setLeptonicTops(topsHadLep[1]);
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

        // Common fill
        fillQuantities(variation, eventData.get(), weight, event()->truthWeight(), "fakes");

        // Jet labels
        fillJetLabels(variation, eventData.get(), weight, "fakes");

        // Momentum resolution
        fillMomentumResolution(variation, weight, "fakes");

        passed = true;
    }

    if (passed) {
        increaseCounter();
    }
}

} // namespace TNAnalysis
