#include "fill/preselection/MultiLeptonPreselection.h"
#include "fill/FillAlgorithm.h"

#include "common/Helpers.h"
#include "common/LorentzChargeVector.h"
#include "common/Quantity.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "config/ConfigManager.h"
#include "config/JobConfig.h"
#include "fill/EventData.h"
#include "fill/SampleInfoManager.h"
#include "fill/ml/FakesMLManager.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/EventReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"
#include "fill/readers/PhotonReader.h"
#include "fill/readers/PreselectionReader.h"
#include "fill/readers/TauReader.h"
#include "fill/readers/TruthElectronReader.h"
#include "fill/readers/TruthJetReader.h"
#include "fill/readers/TruthMETReader.h"
#include "fill/readers/TruthMuonReader.h"

#include <memory>
#include <utility>
#include <vector>

namespace TNAnalysis
{

MultiLeptonPreselection::MultiLeptonPreselection(ConfigManager *config,
                                                 SampleInfoManager *sampleInfo,
                                                 SystematicsManager *systematics,
                                                 std::unique_ptr<TChain> chain)
    : FillAlgorithm(config, sampleInfo, systematics, std::move(chain))
{
    setupPreselection();
}

void MultiLeptonPreselection::processTrueEvent(LeptonChannel::Type channel,
                                               double baseWeight,
                                               double correctionWeight)
{
    double weight = correctionWeight;
    std::unique_ptr<EventData> eventData;

    //std::cout<<"jk in ml preselection process true event, is truth = "<<sampleInfo()->isTruth()<<std::endl;
    if (sampleInfo()->isTruth()) {
        event()->setCorrectionWeight(weight);

        weight *= baseWeight;

        const std::vector<LorentzChargeVector> &jet_v = truthJets()->vectorsLight();
        const std::vector<LorentzChargeVector> &bjet_v = truthJets()->vectorsB();
        const std::vector<LorentzChargeVector> &cjet_v = truthJets()->vectorsC();
        const std::vector<LorentzChargeVector> &el_v = truthElectrons()->vectors();
        const std::vector<LorentzChargeVector> &mu_v = truthMuons()->vectors();

        // Build event data
        eventData = std::make_unique<EventData>(truthMissingET()->vectorPtr(), jet_v, el_v, mu_v);
        eventData->setBJets(bjet_v);
        eventData->setCJets(cjet_v);
        // fill also truth information although duplicated
        truthSelection(eventData.get());
    } else {
        weight *= electrons()->process(Selection::Tight);
        weight *= muons()->process(Selection::Tight);
        if (taus() != nullptr) {
            weight *= taus()->process(Selection::Tight);
        }

        event()->setCorrectionWeight(weight);

        weight *= baseWeight;

        const std::vector<LorentzChargeVector> jet_v = jets()->vectorsLight();
        const std::vector<LorentzChargeVector> bjet_v = jets()->vectorsB();
        const std::vector<LorentzChargeVector> cjet_v = jets()->vectorsC();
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
        if (sampleInfo()->isMC()) {
            truthSelection(eventData.get());
        }

        //jk try to find h->cc jets
	    float mindist = 99.;
	    size_t best1{}; size_t best2{};
        //const std::vector<LorentzChargeVector> &trucjet_v = truthJets()->vectorsC();
        //std::cout<<"jk trying to find c jets. normal vector size = "<<cjet_v.size()<<std::endl; //" truth vector size = "<<trucjet_v.size()<<std::endl;
	    if(cjet_v.size() > 1){
	      for(size_t i = 0; i < cjet_v.size()-1; i++){
	        for(size_t j = i+1; j < cjet_v.size(); j++){
	          float mass = (cjet_v.at(i) + cjet_v.at(j)).M();
	          if(std::fabs(mass - 120.) < mindist){
	    	mindist = std::fabs(mass - 120.);
	    	best1 = i;
	    	best2 = j;
	          }
	        }
	      }
	      std::vector<LorentzChargeVector> hcc_vec;
	      if(best2 > 0){
	        hcc_vec.push_back(cjet_v[best1]);
	        hcc_vec.push_back(cjet_v[best2]);
	      }
	      eventData->setHiggsCjets(hcc_vec);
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

        // Fill extra quantities
        if (!config()->jobConfig()->quantitiesML().empty()) {
            bool valid{true};
            preselectionReader()->setRunNumber(outputTree(variation), event()->runNumber());
            preselectionReader()->setEventNumber(outputTree(variation), event()->eventNumber());
            preselectionReader()->setEventWeight(outputTree(variation), static_cast<float>(weight));
            for (const Quantity::Type q : config()->jobConfig()->quantitiesML()) {
                preselectionReader()->setQuantityValue(outputTree(variation), q, static_cast<float>(getQuantityValue(q, eventData.get(), &valid)));
            }
        }

        // Fill the tree
        outputTree(variation)->Fill();

        // Fill the histograms
        fillQuantities(variation, eventData.get(), weight, event()->truthWeight());

        passed = true;
    }

    if (passed) {
        increaseCounter();
    }
}

void MultiLeptonPreselection::processFakeEvent(LeptonChannel::Type channel,
                                               double /* baseWeight */,
                                               double correctionWeight)
{
    double weight = correctionWeight;
    weight *= electrons()->process(Selection::Tight);
    weight *= electrons()->process(Selection::StrictlyLoose);

    if (mlElectronFakesManager() != nullptr) {
        weight *= static_cast<double>(mlElectronFakesManager()->evaluate());
    }

    weight *= muons()->process(Selection::Tight);
    weight *= muons()->process(Selection::StrictlyLoose);
    if (taus() != nullptr) {
        weight *= taus()->process(Selection::Tight);
        weight *= taus()->process(Selection::StrictlyLoose);
    }

    event()->setCorrectionWeight(weight);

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

        if (variation.truthMatch && !validateTruthMatch(channel, variation, eventData.get(), &weight)) {
            continue;
        }

        if (!validateRanges(variation, eventData.get())) {
            continue;
        }

        // Fill extra quantities
        if (!config()->jobConfig()->quantitiesML().empty()) {
            bool valid{true};
            preselectionReader()->setRunNumber(outputTree(variation), event()->runNumber());
            preselectionReader()->setEventNumber(outputTree(variation), event()->eventNumber());
            preselectionReader()->setEventWeight(outputTree(variation), static_cast<float>(weight));
            for (const Quantity::Type q : config()->jobConfig()->quantitiesML()) {
                preselectionReader()->setQuantityValue(outputTree(variation), q, static_cast<float>(getQuantityValue(q, eventData.get(), &valid)));
            }
        }

        // Fill the tree
        outputTree(variation)->Fill();

        // Fill the histograms
        fillQuantities(variation, eventData.get(), weight, event()->truthWeight(), "fakes");

        passed = true;
    }

    if (passed) {
        increaseCounter();
    }
}

} // namespace TNAnalysis
