#include "fill/FillAlgorithm.h"
#include "fill/FillAlgorithmBase.h"

#include "common/LorentzChargeVector.h"
#include "common/ParticlePair.h"
#include "common/Quantity.h"
#include "common/QuantityRange.h"
#include "common/Triggers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "common/enums/Systematics.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "fill/EventData.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"
#include "fill/ml/ClassifierMLManager.h"
#include "fill/ml/FakesMLManager.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/EventReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"
#include "fill/readers/PhotonReader.h"
#include "fill/readers/PreselectionReader.h"
#include "fill/readers/TauReader.h"
#include "fill/readers/TriggerReader.h"
#include "fill/readers/TruthBottomReader.h"
#include "fill/readers/TruthElectronReader.h"
#include "fill/readers/TruthJetReader.h"
#include "fill/readers/TruthMETReader.h"
#include "fill/readers/TruthMuonReader.h"
#include "fill/readers/TruthTopReader.h"
#include "fill/readers/TruthWReader.h"
#include "tools/FakesManager.h"

#ifdef WITH_FASTJET
#include "common/Helpers.h"
#include "tools/ReclusteredHadronicMass.h"
#endif

#include <TBranch.h>
#include <TChain.h>
#include <TObject.h>
#include <TTree.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis
{

FillAlgorithm::FillAlgorithm(ConfigManager *config,
                             SampleInfoManager *sampleInfo,
                             SystematicsManager *systematics,
                             std::unique_ptr<TChain> chain)
    : FillAlgorithmBase(config, sampleInfo, systematics, std::move(chain)),
      _truthMode(sampleInfo->isMC() ? config->globalConfig()->truthMode() : Truth::Nominal),
      _event(std::make_unique<EventReader>(config, sampleInfo, systematics)),
      _met(std::make_unique<METReader>(config, sampleInfo, systematics)),
      _jets(std::make_unique<JetReader>(config, sampleInfo, systematics))
{
    if (config->globalConfig()->enableLightLeptons()) {
        _electrons = std::make_unique<ElectronReader>(_met.get(), config, sampleInfo, systematics);
        _muons = std::make_unique<MuonReader>(_met.get(), config, sampleInfo, systematics);
    }

    if (config->globalConfig()->enableTaus()) {
        _taus = std::make_unique<TauReader>(config, sampleInfo, systematics);
    }

    if (config->globalConfig()->enablePhotons()) {
        _photons = std::make_unique<PhotonReader>(config, sampleInfo, systematics);
    }

    _trigger = std::make_unique<TriggerReader>(_electrons.get(), _muons.get(), _taus.get(), config, sampleInfo, systematics);

    if (sampleInfo->isMC() && config->globalConfig()->enableTruth()) {
        _truthMet = std::make_unique<TruthMETReader>(config, sampleInfo, systematics);
        _truthJets = std::make_unique<TruthJetReader>(config, sampleInfo, systematics);
        _truthElectrons = std::make_unique<TruthElectronReader>(_truthJets.get(), config, sampleInfo, systematics);
        _truthMuons = std::make_unique<TruthMuonReader>(_truthJets.get(), config, sampleInfo, systematics);
        _truthTops = std::make_unique<TruthTopReader>(config, sampleInfo, systematics);
        _truthBottoms = std::make_unique<TruthBottomReader>(config, sampleInfo, systematics);
        _truthWs = std::make_unique<TruthWReader>(config, sampleInfo, systematics);
    }
}

FillAlgorithm::~FillAlgorithm() = default;

void FillAlgorithm::execute()
{
    init();

    std::cout << "Processing events: " << minEvent() << " to " << maxEvent() << '\n';

    for (uint64_t i = minEvent(); i < maxEvent(); i++) {
        printSummary(i);

        loadEvent(i);

        if (!_event->acceptEvent()) {
            continue;
        }

        double baseWeight = _event->luminosityWeight();
        addToCutFlow("all", baseWeight);

        if (!initEvent(baseWeight)) {
            continue;
        }

        // Do ttbar reweighting
        if (_truthTops != nullptr) {
            baseWeight *= _truthTops->ttbarNNLOReweighting();
        }

        processEvent(baseWeight);
    }

    finalize();
}

void FillAlgorithm::finalize()
{
    std::cout << "All " << (maxEvent() - minEvent()) << " events done\n";
    std::cout << counter() << "/" << (maxEvent() - minEvent()) << " events passed the selection\n";

    for (const Variation &variation : config()->jobConfig()->variations()) {
        TTree *t = outputTree(variation);
        if (t != nullptr) {
            t->Write("", TObject::kOverwrite);
        }
    }

    chain()->PrintCacheStats();
}

void FillAlgorithm::setFakesManager(const FakesManager *fm)
{
    if (!config()->globalConfig()->enableLightLeptons()) {
        return;
    }

    _hasFakesManager = true;
    _electrons->setFakesManager(fm);
    _muons->setFakesManager(fm);
}

void FillAlgorithm::setMLBinaryClassifierManager(BinaryClassifierMLManager *mlm)
{
    _mlBinaryClassifierManager = mlm;
}

void FillAlgorithm::setMLElectronFakesManager(FakesMLManager *mlm)
{
    _hasFakesManager = true;
    _mlElectronFakesManager = mlm;
    _mlElectronFakesManager->setFeatures(_electrons.get(), _muons.get(), _met.get(), _jets.get());
}

void FillAlgorithm::setTTbarNNLOReweighting(const TTbarNNLOReweighting *ttbarNNLO)
{
    if (_truthTops != nullptr) {
        _truthTops->setTTbarNNLOReweighting(ttbarNNLO);
    }
}

bool FillAlgorithm::initEvent(double /* weight */)
{
    // Common for each event
    _trigger->setRunNumber(_event->runNumber());
    if (!sampleInfo()->isTruth()) {
        _met->process();
    }
    if (_truthMet != nullptr) {
        _truthMet->process();
    }

    return true;
}

bool FillAlgorithm::validateJets(double *weight)
{
    if (truthJets() != nullptr && sys()->current().type == Systematics::HeavyFlavour) {
        truthJets()->processHeavyFlavourSys(weight);
    }

    if (sampleInfo()->isTruth()) {
        return truthJets()->groupAndProcess(weight);
    }

    return jets()->groupAndProcess(weight);
}

LeptonChannel::Type FillAlgorithm::validateChannel(Fill::Mode mode,
                                                   double *weight,
                                                   double baseWeight)
{
    if (mode != Fill::ZeroLepton
        && mode != Fill::SingleLepton
        && mode != Fill::DiLepton
        && mode != Fill::TriLepton
        && mode != Fill::FourLepton
        && mode != Fill::FiveLepton
        && mode != Fill::SingleLeptonPreselection
        && mode != Fill::DiLeptonPreselection
        && mode != Fill::TriLeptonPreselection
        && mode != Fill::FourLeptonPreselection) {
        return LeptonChannel::Unknown;
    }

    LeptonChannel::Type channel = LeptonChannel::Unknown;
    const Trigger::Type triggerType = config()->jobConfig()->triggerType();
    const bool enableLightLeptons = config()->globalConfig()->enableLightLeptons();
    const bool dataPrescaled = triggerType == Trigger::SingleElectronFakes || triggerType == Trigger::SingleMuonFakes;

    size_t electrons{};
    size_t muons{};
    size_t taus{};
    if (sampleInfo()->isTruth()) {
        if (_truthElectrons != nullptr) {
            electrons = _truthElectrons->process();
        }
        if (_truthMuons != nullptr) {
            muons = _truthMuons->process();
        }
    } else if (enableLightLeptons) {
        // First we count without truth matching
        const size_t electronsAll = _electrons->groupAndCount(false);
        const size_t muonsAll = _muons->groupAndCount(false);
        const size_t tausAll = _taus ? _taus->groupAndCount(false) : 0;

        // Then we also count with truth matching
        electrons = _electrons->groupAndCount(true);
        muons = _muons->groupAndCount(true);
        taus = _taus ? _taus->groupAndCount(true) : 0;

        // Reject MC fakes
        if (electrons != electronsAll || muons != muonsAll || taus != tausAll) {
            return LeptonChannel::Unknown;
        }
    }

    if (mode == Fill::ZeroLepton) {
        if (electrons + muons + taus > 0) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("zero_loose_leptons", *weight * baseWeight);

        channel = LeptonChannel::ZeroLepton;

        if (!sampleInfo()->isTruth() && !_trigger->validate()) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("triggers", *weight * baseWeight);
    } else if (mode == Fill::SingleLepton || mode == Fill::SingleLeptonPreselection) {
        if (electrons + muons + taus != 1) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("one_loose_lepton", *weight * baseWeight);

        if (electrons == 1) {
            channel = LeptonChannel::SingleElectron;
        } else if (muons == 1) {
            channel = LeptonChannel::SingleMuon;
        } else if (taus == 1) {
            channel = LeptonChannel::SingleTau;
        } else {
            return LeptonChannel::Unknown;
        }

        // Preselection has one channel
        if (preselection()
            || (config()->jobConfig()->channels().size() == 1 && config()->jobConfig()->channels().back() == LeptonChannel::SingleLepton)) {
            channel = LeptonChannel::SingleLepton;
        }

        if (!sampleInfo()->isTruth() && !_trigger->validate()) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("triggers", *weight * baseWeight);

        if (!config()->globalConfig()->disableTriggerMatching()) {
            if (!sampleInfo()->isTruth() && !_trigger->match(_electrons->loose(), _muons->loose(), _taus ? _taus->loose() : std::vector<size_t>{}, weight, dataPrescaled)) {
                return LeptonChannel::Unknown;
            }
            addToCutFlow("one_trigger_matched_loose_lepton", *weight * baseWeight);
        }
    } else if (mode == Fill::DiLepton || mode == Fill::DiLeptonPreselection) {
        if (electrons + muons + taus != 2) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("two_loose_leptons", *weight * baseWeight);

        if (electrons == 2) {
            channel = LeptonChannel::DiElectron;
        } else if (muons == 2) {
            channel = LeptonChannel::DiMuon;
        } else if (taus == 2) {
            channel = LeptonChannel::DiTau;
        } else if (electrons == 1 && muons == 1) {
            channel = LeptonChannel::ElectronMuon;
        } else if (electrons == 1 && taus == 1) {
            channel = LeptonChannel::ElectronTau;
        } else if (muons == 1 && taus == 1) {
            channel = LeptonChannel::MuonTau;
        } else {
            return LeptonChannel::Unknown;
        }

        // Preselection has one channel
        if (preselection()
            || (config()->jobConfig()->channels().size() == 1 && config()->jobConfig()->channels().back() == LeptonChannel::DiLepton)) {
            channel = LeptonChannel::DiLepton;
        }

        if (!sampleInfo()->isTruth() && !_trigger->validate()) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("triggers", *weight * baseWeight);

        if (!config()->globalConfig()->disableTriggerMatching()) {
            if (!sampleInfo()->isTruth() && !_trigger->match(_electrons->loose(), _muons->loose(), _taus ? _taus->loose() : std::vector<size_t>{}, weight, dataPrescaled)) {
                return LeptonChannel::Unknown;
            }
            addToCutFlow("two_trigger_matched_loose_leptons", *weight * baseWeight);
        }

        if (config()->globalConfig()->vetoSameFlavourLeptons() && channel == LeptonChannel::ElectronMuon) {
            if (_electrons->fromTau(_electrons->loose().back()) && _muons->fromTau(_muons->loose().back())) {
                return LeptonChannel::Unknown;
            }
            addToCutFlow("same_flavour_leptons_veto", *weight * baseWeight);
        }
    } else if (mode == Fill::TriLepton || mode == Fill::TriLeptonPreselection) {
        if (electrons + muons + taus != 3) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("three_loose_leptons", *weight * baseWeight);

        if (electrons == 3) {
            channel = LeptonChannel::TriElectron;
        } else if (muons == 3) {
            channel = LeptonChannel::TriMuon;
        } else if (taus == 3) {
            channel = LeptonChannel::TriTau;
        } else if (electrons == 2 && muons == 1) {
            channel = LeptonChannel::DiElectronMuon;
        } else if (electrons == 1 && muons == 2) {
            channel = LeptonChannel::ElectronDiMuon;
        } else if (electrons == 2 && taus == 1) {
            channel = LeptonChannel::DiElectronTau;
        } else if (electrons == 1 && taus == 2) {
            channel = LeptonChannel::ElectronDiTau;
        } else if (muons == 2 && taus == 1) {
            channel = LeptonChannel::DiMuonTau;
        } else if (muons == 1 && taus == 2) {
            channel = LeptonChannel::MuonDiTau;
        } else if (electrons == 1 && muons == 1 && taus == 1) {
            return LeptonChannel::ElectronMuonTau;
        } else {
            return LeptonChannel::Unknown;
        }

        // Preselection has one channel
        if (preselection()
            || (config()->jobConfig()->channels().size() == 1 && config()->jobConfig()->channels().back() == LeptonChannel::TriLepton)) {
            channel = LeptonChannel::TriLepton;
        }

        if (!sampleInfo()->isTruth() && !_trigger->validate()) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("triggers", *weight * baseWeight);

        if (!config()->globalConfig()->disableTriggerMatching()) {
            if (!sampleInfo()->isTruth() && !_trigger->match(_electrons->loose(), _muons->loose(), _taus ? _taus->loose() : std::vector<size_t>{}, weight, dataPrescaled)) {
                return LeptonChannel::Unknown;
            }
            addToCutFlow("three_trigger_matched_loose_leptons", *weight * baseWeight);
        }
    } else if (mode == Fill::FourLepton || mode == Fill::FourLeptonPreselection) {
        if ((mode == Fill::FourLepton && electrons + muons + taus != 4)
            || (mode == Fill::FourLeptonPreselection && electrons + muons + taus < 4)) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("four_loose_leptons", *weight * baseWeight);

        if (electrons == 4) {
            channel = LeptonChannel::FourElectron;
        } else if (muons == 4) {
            channel = LeptonChannel::FourMuon;
        } else if (taus == 4) {
            channel = LeptonChannel::FourTau;
        } else if (electrons == 2 && muons == 2) {
            channel = LeptonChannel::DiElectronDiMuon;
        } else if (electrons == 3 && muons == 1) {
            channel = LeptonChannel::TriElectronMuon;
        } else if (electrons == 3 && taus == 1) {
            channel = LeptonChannel::TriElectronTau;
        } else if (electrons == 2 && taus == 2) {
            channel = LeptonChannel::DiElectronDiTau;
        } else if (electrons == 1 && taus == 3) {
            channel = LeptonChannel::ElectronTriTau;
        } else if (electrons == 1 && muons == 3) {
            channel = LeptonChannel::TriMuonElectron;
        } else if (muons == 3 && taus == 1) {
            channel = LeptonChannel::TriMuonTau;
        } else if (muons == 2 && taus == 2) {
            channel = LeptonChannel::DiMuonDiTau;
        } else if (muons == 1 && taus == 3) {
            channel = LeptonChannel::MuonTriTau;
        } else if (electrons == 2 && muons == 1 && taus == 1) {
            channel = LeptonChannel::DiElectronMuonTau;
        } else if (electrons == 1 && muons == 2 && taus == 1) {
            channel = LeptonChannel::ElectronDiMuonTau;
        } else if (electrons == 1 && muons == 1 && taus == 2) {
            channel = LeptonChannel::ElectronMuonDiTau;
        } else {
            return LeptonChannel::Unknown;
        }

        // Preselection has one channel
        if (preselection()
            || (config()->jobConfig()->channels().size() == 1 && config()->jobConfig()->channels().back() == LeptonChannel::FourLepton)) {
            channel = LeptonChannel::FourLepton;
        }

        if (!sampleInfo()->isTruth() && !_trigger->validate()) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("triggers", *weight * baseWeight);

        if (!config()->globalConfig()->disableTriggerMatching()) {
            if (!sampleInfo()->isTruth() && !_trigger->match(_electrons->loose(), _muons->loose(), _taus ? _taus->loose() : std::vector<size_t>{}, weight, dataPrescaled)) {
                return LeptonChannel::Unknown;
            }
            addToCutFlow("four_trigger_matched_loose_leptons", *weight * baseWeight);
        }
    } else if (mode == Fill::FiveLepton) {
        if (electrons + muons + taus <= 4) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("five_loose_leptons", *weight * baseWeight);

        channel = LeptonChannel::FiveLepton;

        if (!sampleInfo()->isTruth() && !_trigger->validate()) {
            return LeptonChannel::Unknown;
        }
        addToCutFlow("triggers", *weight * baseWeight);

        if (!config()->globalConfig()->disableTriggerMatching()) {
            if (!sampleInfo()->isTruth() && !_trigger->match(_electrons->loose(), _muons->loose(), _taus ? _taus->loose() : std::vector<size_t>{}, weight, dataPrescaled)) {
                return LeptonChannel::Unknown;
            }
            addToCutFlow("five_trigger_matched_loose_leptons", *weight * baseWeight);
        }
    }

    // Apply bad muon veto
    if (!sampleInfo()->isTruth() && _muons != nullptr && _muons->applyBadMuonVeto()) {
        return LeptonChannel::Unknown;
    }
    addToCutFlow("passes_bad_muon_veto", *weight * baseWeight);

    if (sampleInfo()->isTruth()) {
        _lep_tight = electrons + muons;
        _lep_loose = _lep_tight;
        _lep_strictlyloose = 0;
    } else if (enableLightLeptons) {
        _lep_tight = _electrons->tight().size() + _muons->tight().size();
        _lep_loose = _electrons->loose().size() + _muons->loose().size();
        _lep_strictlyloose = _electrons->strictlyLoose().size() + _muons->strictlyLoose().size();
    } else {
        _lep_tight = 0;
        _lep_loose = 0;
        _lep_strictlyloose = 0;
    }

    return channel;
}

bool FillAlgorithm::validateRange(const Quantity::Range &range,
                                  const Variation &variation,
                                  const EventData *event,
                                  const double *weight)
{
    bool valid = true;
    const double value = getQuantityValue(range.quantity, event, &valid);
    double valueScale{};
    if (range.scale != Quantity::Unknown) {
        valueScale = getQuantityValue(range.scale, event, &valid);
    }
    if (range.optional && !valid) {
        return true;
    }

    if (range.scale != Quantity::Unknown) {
        valid &= range.validate(range.quantity, value, valueScale, variation.channel);
    } else {
        valid &= range.validate(range.quantity, value, variation.channel);
    }

    if (weight != nullptr) {
        std::string label = "range_";
        if (range.truthMatch) {
            label.append("match_");
        }
        if (range.cutout) {
            label.append("cutout_");
        }
        label.append(Quantity::name(range.quantity));

        addToCutFlow(label, valid ? *weight : 0, &variation, range.cutout);
    }

    return valid;
}

bool FillAlgorithm::validateRanges(const Variation &variation,
                                   const EventData *event,
                                   const double *weight)
{
    bool valid = true;
    for (const Quantity::Range &range : variation.ranges) {
        valid &= validateRange(range, variation, event, weight);
        if (!valid) {
            break;
        }
        if (variation.truthMatch) {
            Quantity::Range rangeTruthMatch = range;
            rangeTruthMatch.quantity = Quantity::toTruth(range.quantity);
            rangeTruthMatch.truthMatch = true;
            if (rangeTruthMatch.quantity == Quantity::TruthIgnored) {
                continue;
            }

            valid &= validateRange(rangeTruthMatch, variation, event, weight);
            if (!valid) {
                break;
            }
        }
    }
    if (valid && !variation.cutout.empty()) {
        bool validCutout = true;
        for (const Quantity::Range &range : variation.cutout) {
            validCutout &= validateRange(range, variation, event, weight);
            if (!validCutout) {
                break;
            }
            if (variation.truthMatch) {
                Quantity::Range rangeTruthMatch = range;
                rangeTruthMatch.quantity = Quantity::toTruth(range.quantity);
                rangeTruthMatch.truthMatch = true;
                if (rangeTruthMatch.quantity == Quantity::TruthIgnored) {
                    continue;
                }

                validCutout &= validateRange(rangeTruthMatch, variation, event, weight);
                if (!validCutout) {
                    break;
                }
            }
        }

        if (weight != nullptr) {
            addToCutFlow("range_cutout", !validCutout ? *weight : 0, &variation);
        }

        if (validCutout) {
            valid = false;
        }
    }
    return valid;
}

bool FillAlgorithm::validateTruthMatch(LeptonChannel::Type channel,
                                       const Variation &variation,
                                       const EventData *event,
                                       const double *weight)
{
    bool valid = true;
    if (variation.truthMatch) {
        const size_t jets = event->truthLightJets().size() + event->truthBJets().size();
        if (config()->jobConfig()->minJets() > 0) {
            if (std::cmp_less(jets, config()->jobConfig()->minJets())) {
                valid = false;
            }
        }

        if (config()->jobConfig()->maxJets() >= 0) {
            if (std::cmp_greater(jets, config()->jobConfig()->maxJets())) {
                valid = false;
            }
        }
        if (weight != nullptr) {
            addToCutFlow("match_number_of_jets", valid ? *weight : 0, &variation);
        }
        if (!valid) {
            return false;
        }

        const size_t electrons = event->truthElectrons().size();
        const size_t muons = event->truthMuons().size();
        switch (channel) {
        case LeptonChannel::SingleLepton:
            if (electrons + muons != 1) {
                valid = false;
            }
            break;
        case LeptonChannel::SingleElectron:
            if (electrons != 1 || muons != 0) {
                valid = false;
            }
            break;
        case LeptonChannel::SingleMuon:
            if (electrons != 0 || muons != 1) {
                valid = false;
            }
            break;
        case LeptonChannel::DiLepton:
            if (electrons + muons != 2) {
                valid = false;
            }
            break;
        case LeptonChannel::DiElectron:
            if (electrons != 2 || muons != 0) {
                valid = false;
            }
            break;
        case LeptonChannel::DiMuon:
            if (electrons != 0 || muons != 2) {
                valid = false;
            }
            break;
        case LeptonChannel::ElectronMuon:
            if (electrons != 1 || muons != 1) {
                valid = false;
            }
            break;
        case LeptonChannel::TriLepton:
            if (electrons + muons != 3) {
                valid = false;
            }
            break;
        case LeptonChannel::TriElectron:
            if (electrons != 3 || muons != 0) {
                valid = false;
            }
            break;
        case LeptonChannel::TriMuon:
            if (electrons != 0 || muons != 3) {
                valid = false;
            }
            break;
        case LeptonChannel::DiElectronMuon:
            if (electrons != 2 || muons != 1) {
                valid = false;
            }
            break;
        case LeptonChannel::ElectronDiMuon:
            if (electrons != 1 || muons != 2) {
                valid = false;
            }
            break;
        case LeptonChannel::FourLepton:
            if (electrons + muons != 4) {
                valid = false;
            }
            break;
        case LeptonChannel::FourElectron:
            if (electrons != 4 || muons != 0) {
                valid = false;
            }
            break;
        case LeptonChannel::FourMuon:
            if (electrons != 0 || muons != 4) {
                valid = false;
            }
            break;
        case LeptonChannel::DiElectronDiMuon:
            if (electrons != 2 || muons != 2) {
                valid = false;
            }
            break;
        case LeptonChannel::TriElectronMuon:
            if (electrons != 3 || muons != 1) {
                valid = false;
            }
            break;
        case LeptonChannel::TriMuonElectron:
            if (electrons != 1 || muons != 3) {
                valid = false;
            }
            break;
        case LeptonChannel::FiveLepton:
            if (electrons + muons != 5) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                valid = false;
            }
            break;
        default:
            valid = false;
            break;
        }

        if (weight != nullptr) {
            addToCutFlow("match_number_of_leptons", valid ? *weight : 0, &variation);
        }
        if (!valid) {
            return false;
        }
    }
    return valid;
}

void FillAlgorithm::truthSelection(EventData *event)
{
    if (_truthElectrons != nullptr) {
        _truthElectrons->process();
        event->setTruthElectrons(_truthElectrons->vectors());
    }
    if (_truthMuons != nullptr) {
        _truthMuons->process();
        event->setTruthMuons(_truthMuons->vectors());
    }
    if (_truthJets != nullptr) {
        _truthJets->groupAndProcess();
        event->setTruthLightJets(_truthJets->vectorsLight());
        event->setTruthBJets(_truthJets->vectorsB());
    }
    if (_truthMet != nullptr) {
        event->setTruthMET(_truthMet->vectorPtr());
    }
    if (_truthBottoms != nullptr) {
        event->setTruthBottoms(_truthBottoms->vectorsBottoms());
    }
    if (_truthWs != nullptr) {
        _truthWs->groupAndProcess();
        event->setTruthHadronicWs(_truthWs->vectorsHadronicW());
        event->setTruthLeptonicWs(_truthWs->vectorsLeptonicW());

        event->setTruthHadronicParticleW(truthJets()->findHadronicW(config()->jobConfig()->hadronicWEstimationMode()));
        event->setTruthLeptonicParticleW(calculateLeptonicW(event->truthLeptons(), *event->truthMET()));

        const std::vector<std::vector<LorentzChargeVector>> topsHadLep
            = calculateTruthHadronicLeptonicTop(event->truthLeptons(), event->truthBJets(), event->truthHadronicParticleW());

        if (!topsHadLep.empty()) {
            event->setTruthHadronicTops(topsHadLep[0]);
            event->setTruthLeptonicTops(topsHadLep[1]);
        }
    }
}

void FillAlgorithm::pairSelection(const EventData *event)
{
    _pairs_OS.clear();
    _pairs_SS.clear();
    _pairs_SF.clear();
    _candidates_W = 0;
    _candidates_Z_lep = 0;
    _candidates_Z_had = 0;
    _candidates_H = 0;
    _candidates_WH = 0;

    if (event->leptons().size() >= 2) {
        for (size_t i = 0; i < event->leptons().size() - 1; i++) {
            for (size_t j = i + 1; j < event->leptons().size(); j++) {
                if (event->leptons()[i].Charge() != event->leptons()[j].Charge()) {
                    _pairs_OS.emplace_back(event->leptons()[i], event->leptons()[j]);
                } else {
                    _pairs_SS.emplace_back(event->leptons()[i], event->leptons()[j]);
                }
            }
        }
    }

    if (event->electrons().size() >= 2) {
        for (size_t i = 0; i < event->electrons().size() - 1; i++) {
            for (size_t j = i + 1; j < event->electrons().size(); j++) {
                if (event->electrons()[i].Charge() != event->electrons()[j].Charge() || config()->globalConfig()->ZCandidateIncludeSS()) {
                    _pairs_SF.emplace_back(event->electrons()[i], event->electrons()[j]);
                }
            }
        }
    }

    if (event->muons().size() >= 2) {
        for (size_t i = 0; i < event->muons().size() - 1; i++) {
            for (size_t j = i + 1; j < event->muons().size(); j++) {
                if (event->muons()[i].Charge() != event->muons()[j].Charge()) {
                    _pairs_SF.emplace_back(event->muons()[i], event->muons()[j]);
                }
            }
        }
    }

    std::ranges::sort(_pairs_OS, ParticlePair::compareByHt);
    std::ranges::sort(_pairs_SS, ParticlePair::compareByHt);
    std::ranges::sort(_pairs_SF, ParticlePair::compareByHt);

    for (const ParticlePair &pair : _pairs_SF) {
        if (pair.M >= config()->globalConfig()->ZCandidateMassMin()
            && pair.M < config()->globalConfig()->ZCandidateMassMax()) {
            _candidates_Z_lep++;
        }
    }

    if (event->lightJets().size() >= 2) {
        for (size_t i = 0; i < event->lightJets().size() - 1; i++) {
            for (size_t j = i + 1; j < event->lightJets().size(); j++) {
                const ParticlePair pair(event->lightJets()[i], event->lightJets()[j]);
                if (pair.M >= config()->globalConfig()->WCandidateMassMin()
                    && pair.M < config()->globalConfig()->WCandidateMassMax()) {
                    _candidates_W++;
                    _candidates_WH++;
                }
                if (pair.M >= config()->globalConfig()->ZCandidateMassMin()
                    && pair.M < config()->globalConfig()->ZCandidateMassMax()) {
                    _candidates_Z_had++;
                }
            }
        }
    }

    if (!event->lightJets().empty() && event->bJets().size() == 1) {
        const LorentzChargeVector &b = event->bJets().back();
        for (const LorentzChargeVector &j : event->lightJets()) {
            const ParticlePair pair(b, j);
            if (pair.M >= config()->globalConfig()->HCandidateMassMin()
                && pair.M < config()->globalConfig()->HCandidateMassMax()) {
                _candidates_H++;
                _candidates_WH++;
            }
        }
    }

    if (event->bJets().size() >= 2) {
        for (size_t i = 0; i < event->bJets().size() - 1; i++) {
            for (size_t j = i + 1; j < event->bJets().size(); j++) {
                const ParticlePair pair(event->bJets()[i], event->bJets()[j]);
                if (pair.M >= config()->globalConfig()->HCandidateMassMin()
                    && pair.M < config()->globalConfig()->HCandidateMassMax()) {
                    _candidates_H++;
                    _candidates_WH++;
                }
            }
        }
    }
}

void FillAlgorithm::fillCommon(const Variation &variation,
                               double weight,
                               const std::string &suffix)
{
    fillValue(variation, Quantity::MET, _met->vector().Pt(), weight, suffix);
    fillValue(variation, Quantity::METSig, _met->significance(), weight, suffix);
    fillValue(variation, Quantity::NJets, static_cast<double>(_jets->selectedJets().size()), weight, suffix);
    fillValue(variation, Quantity::NLightJets, static_cast<double>(_jets->lightJets().size()), weight, suffix);
    fillValue(variation, Quantity::NBJets, static_cast<double>(_jets->bJets().size()), weight, suffix);
    fillValue(variation, Quantity::Mu, _event->correctedMu(), weight, suffix);

    fillValueNegative(variation, Quantity::MCEventWeight, _event->MCEventWeight(), 1, suffix);

    fillValue(variation, Quantity::MET, Quantity::METSig, _met->vector().Pt(), _met->significance(), weight, suffix);

    fillValue(variation, Quantity::WWClassification, static_cast<double>(_event->WWClassification()), weight, suffix);
}

void FillAlgorithm::fillJetLabels(const Variation &variation,
                                  const EventData *event,
                                  double weight,
                                  const std::string &suffix)
{
    for (const LorentzChargeVector &j : event->lightJets()) {
        fillValue(variation, Quantity::JetTruthClassification, static_cast<double>(_jets->truthLabel(j.reference())), weight, suffix);
        fillValue(variation, Quantity::JetFlavourClassification, static_cast<double>(_jets->flavourLabel(j.reference())), weight, suffix);
    }

    for (const LorentzChargeVector &j : event->bJets()) {
        fillValue(variation, Quantity::BJetTruthClassification, static_cast<double>(_jets->truthLabel(j.reference())), weight, suffix);
        fillValue(variation, Quantity::BJetFlavourClassification, static_cast<double>(_jets->flavourLabel(j.reference())), weight, suffix);
    }
}

void FillAlgorithm::fillFakeLeptons(const Variation &variation,
                                    const std::vector<IFF::Type> &el,
                                    const std::vector<IFF::Type> &mu,
                                    double weight,
                                    const std::string &suffix)
{
    if (el.empty() && mu.empty()) {
        return;
    }

    fillValue(variation, Quantity::LeptonClassification, static_cast<double>(el.size() + mu.size() - 1), weight, suffix);
    for (const IFF::Type e : el) {
        fillValue(variation, Quantity::ElectronClassification, static_cast<double>(e), weight, suffix);
    }
    for (const IFF::Type m : mu) {
        fillValue(variation, Quantity::MuonClassification, static_cast<double>(m), weight, suffix);
    }
}

void FillAlgorithm::fillMomentumResolution(const Variation &variation,
                                           double weight,
                                           const std::string &suffix)
{
    for (const size_t k : muons()->loose()) {
        fillValue(variation, Quantity::PtResMuon, muons()->momentumResolution(k), weight, suffix);
    }
}

void FillAlgorithm::setupBranches(TChain *chain,
                                  std::vector<TBranch *> *branches)
{
    branches->clear();

    _event->setBranches(chain, branches);
    if (!sampleInfo()->isTruth()) {
        _met->setBranches(chain, branches);
        _jets->setBranches(chain, branches);
        _trigger->setBranches(chain, branches);

        if (_electrons != nullptr) {
            _electrons->setBranches(chain, branches);
        }

        if (_muons != nullptr) {
            _muons->setBranches(chain, branches);
        }

        if (_taus != nullptr) {
            _taus->setBranches(chain, branches);
        }

        if (_photons != nullptr) {
            _photons->setBranches(chain, branches);
        }
    }

    if (_truthMet != nullptr) {
        _truthMet->setBranches(chain, branches);
    }
    if (_truthElectrons != nullptr) {
        _truthElectrons->setBranches(chain, branches);
    }
    if (_truthMuons != nullptr) {
        _truthMuons->setBranches(chain, branches);
    }
    if (_truthJets != nullptr) {
        _truthJets->setBranches(chain, branches);
    }
    if (_truthTops != nullptr) {
        _truthTops->setBranches(chain, branches);
    }
    if (_truthBottoms != nullptr) {
        _truthBottoms->setBranches(chain, branches);
    }
    if (_truthWs != nullptr) {
        _truthWs->setBranches(chain, branches);
    }
}

void FillAlgorithm::setupPreselection()
{
    enablePreselection();
    setupOutputTrees();

    for (const Variation &variation : config()->jobConfig()->variations()) {
        if (_preselectionReader == nullptr) {
            _preselectionReader = std::make_unique<PreselectionReader>(config(), sampleInfo(), sys());
        }
        _preselectionReader->setPreselectionBranches(outputTree(variation));

        if (!config()->jobConfig()->quantitiesML().empty()) {
            continue;
        }

        _event->setPreselectionBranches(outputTree(variation));
        _met->setPreselectionBranches(outputTree(variation));
        _jets->setPreselectionBranches(outputTree(variation));
        _trigger->setPreselectionBranches(outputTree(variation));

        if (_electrons != nullptr) {
            _electrons->setPreselectionBranches(outputTree(variation));
        }

        if (_muons != nullptr) {
            _muons->setPreselectionBranches(outputTree(variation));
        }

        if (_photons != nullptr) {
            _photons->setPreselectionBranches(outputTree(variation));
        }
        if (_truthMet != nullptr) {
            _truthMet->setPreselectionBranches(outputTree(variation));
        }
        if (_truthElectrons != nullptr) {
            _truthElectrons->setPreselectionBranches(outputTree(variation));
        }
        if (_truthMuons != nullptr) {
            _truthMuons->setPreselectionBranches(outputTree(variation));
        }
        if (_truthJets != nullptr) {
            _truthJets->setPreselectionBranches(outputTree(variation));
        }
        if (_truthTops != nullptr) {
            _truthTops->setPreselectionBranches(outputTree(variation));
        }
        if (_truthBottoms != nullptr) {
            _truthBottoms->setPreselectionBranches(outputTree(variation));
        }
        if (_truthWs != nullptr) {
            _truthWs->setPreselectionBranches(outputTree(variation));
        }
    }
}

std::vector<LorentzChargeVector> FillAlgorithm::calculateLeptonicW(const std::vector<LorentzChargeVector> &leptons,
                                                                   const LorentzChargeVector &met)
{
    std::vector<LorentzChargeVector> W_lep_v;
    const double pdg_mass_W = 80.385;
    double pv_z = 0.;
    double Ev = 0.;

    if (leptons.empty()) {
        return W_lep_v;
    }

    const LorentzChargeVector &leadingLepton = leptons[0];
    const double alpha = std::pow(pdg_mass_W, 2) + (2 * leadingLepton.Px() * met.Px()) + (2 * leadingLepton.Py() * met.Py());
    const double a = 4 * (std::pow(leadingLepton.E(), 2) - std::pow(leadingLepton.Pz(), 2));
    const double b = 4 * leadingLepton.Pz() * alpha;
    const double c = (4 * std::pow(leadingLepton.E(), 2) * std::pow(met.Pt(), 2)) - std::pow(alpha, 2);

    const double disc = pow(b, 2) - (4 * a * c);
    const bool is_good = (disc > 0);

    if (is_good) {
        const double pvz1 = (b + sqrt(disc)) / (2 * a);
        const double pvz2 = (b - sqrt(disc)) / (2 * a);
        pv_z = (std::abs(pvz1) < std::abs(pvz2)) ? pvz1 : pvz2;
    } else {
        pv_z = b / (2 * a);
    }

    Ev = sqrt(pow(met.Px(), 2) + pow(met.Py(), 2) + pow(pv_z, 2));
    LorentzChargeVector neutrino(0., 0., 0., 0., 0.);
    neutrino.SetPxPyPzE(met.Px(), met.Py(), pv_z, Ev);

    const LorentzChargeVector W_lep_cand = leadingLepton + neutrino;
    W_lep_v.push_back(W_lep_cand);

    return W_lep_v;
}

std::vector<std::vector<LorentzChargeVector>> FillAlgorithm::calculateHadronicLeptonicTop(const std::vector<LorentzChargeVector> &leptons,
                                                                                          const std::vector<LorentzChargeVector> &lightJets,
                                                                                          const std::vector<LorentzChargeVector> &bJets,
                                                                                          const std::vector<LorentzChargeVector> &Whads)
{
    std::vector<std::vector<LorentzChargeVector>> all_tops_v;

    const double pdg_mass_top = 172.76;

    // Reclustering
#ifdef WITH_FASTJET
    if (config()->jobConfig()->hadronicTopEstimationMode() == HadronicTopEstimation::Reclustered) {
        const std::vector<LorentzChargeVector> jets = join(lightJets, bJets);

        const ReclusteredHadronicMass reclustering;
        std::tuple<double, LorentzChargeVector, std::vector<size_t>, double> candidateInfo
            = reclustering.applyReclustering(jets, pdg_mass_top);

        // Prepare result
        std::vector<LorentzChargeVector> hadronic_tops_v;
        if (std::get<0>(candidateInfo) == 0) { // R
            return all_tops_v;
        }

        // set vectors
        const LorentzChargeVector &candidate = std::get<1>(candidateInfo);
        hadronic_tops_v.push_back(candidate);
        for (const size_t i : std::get<2>(candidateInfo)) { // constituents
            hadronic_tops_v.push_back(jets[i]);
        }

        // extra (unused) info
        // double R = std::get<0>(candidateInfo);
        // double maxDR = std::get<3>(candidateInfo);

        std::sort(hadronic_tops_v.begin() + 1, hadronic_tops_v.end(), LorentzChargeVector::compareByPt);
        all_tops_v.push_back(hadronic_tops_v);

        const std::vector<LorentzChargeVector> leptonic_tops_v;
        all_tops_v.push_back(leptonic_tops_v);

        return all_tops_v;
    }
#else
    (void)lightJets;
#endif

    std::vector<LorentzChargeVector> hadronic_tops_v;
    std::vector<LorentzChargeVector> leptonic_tops_v;

    if (leptons.empty() || bJets.size() < 2 || Whads.empty()) {
        return all_tops_v;
    }

    const double lep_mass_top = 100.;
    const double had_top_width = 20.;
    const double lep_top_width = 30.;

    const LorentzChargeVector &leadingLepton = leptons[0];
    const LorentzChargeVector &leadingbjet = bJets[0];
    const LorentzChargeVector &subleadingbjet = bJets[1];
    const LorentzChargeVector &whad = Whads[0];

    const LorentzChargeVector had_top_cand_leading = whad + leadingbjet;
    const LorentzChargeVector had_top_cand_subleading = whad + subleadingbjet;
    const LorentzChargeVector lep_top_cand_leading = leadingLepton + leadingbjet;
    const LorentzChargeVector lep_top_cand_subleading = leadingLepton + subleadingbjet;

    bool combine_hadronicW_leading_bjet = true;

    if (config()->jobConfig()->hadronicTopEstimationMode() == HadronicTopEstimation::ClosestMass) {
        if (std::abs(had_top_cand_leading.M() - pdg_mass_top) > std::abs(had_top_cand_subleading.M() - pdg_mass_top)) {
            combine_hadronicW_leading_bjet = false;
        }
    } else if (config()->jobConfig()->hadronicTopEstimationMode() == HadronicTopEstimation::SmallestChiSquare) {
        const double chi_square_1 = pow((had_top_cand_leading.M() - pdg_mass_top) / had_top_width, 2) + pow((lep_top_cand_subleading.M() - lep_mass_top) / lep_top_width, 2);
        const double chi_square_2 = pow((had_top_cand_subleading.M() - pdg_mass_top) / had_top_width, 2) + pow((lep_top_cand_leading.M() - lep_mass_top) / lep_top_width, 2);

        if (chi_square_1 > chi_square_2) {
            combine_hadronicW_leading_bjet = false;
        }
    } else if (config()->jobConfig()->hadronicTopEstimationMode() == HadronicTopEstimation::Minimax) {
        const double whad_b_leading_M = had_top_cand_leading.M();
        const double whad_b_subleading_M = had_top_cand_subleading.M();
        const double lepton_b_leading_M = lep_top_cand_leading.M();
        const double lepton_b_subleading_M = lep_top_cand_subleading.M();

        if (std::max(whad_b_leading_M, lepton_b_subleading_M) > std::max(whad_b_subleading_M, lepton_b_leading_M)) {
            combine_hadronicW_leading_bjet = false;
        }
    }

    if (combine_hadronicW_leading_bjet) {
        hadronic_tops_v.push_back(had_top_cand_leading);
        hadronic_tops_v.push_back(whad);
        hadronic_tops_v.push_back(leadingbjet);

        leptonic_tops_v.push_back(lep_top_cand_subleading);
        leptonic_tops_v.push_back(leadingLepton);
        leptonic_tops_v.push_back(subleadingbjet);
    } else {
        hadronic_tops_v.push_back(had_top_cand_subleading);
        hadronic_tops_v.push_back(whad);
        hadronic_tops_v.push_back(subleadingbjet);

        leptonic_tops_v.push_back(lep_top_cand_leading);
        leptonic_tops_v.push_back(leadingLepton);
        leptonic_tops_v.push_back(leadingbjet);
    }

    all_tops_v.push_back(hadronic_tops_v);
    all_tops_v.push_back(leptonic_tops_v);

    return all_tops_v;
}

std::vector<std::vector<LorentzChargeVector>> FillAlgorithm::calculateTruthHadronicLeptonicTop(const std::vector<LorentzChargeVector> &truthLeptons,
                                                                                               const std::vector<LorentzChargeVector> &truthBJets,
                                                                                               const std::vector<LorentzChargeVector> &truthWhads)
{
    const double pdg_mass_top = 172.76;
    const double lep_mass_top = 100.;
    const double had_top_width = 20.;
    const double lep_top_width = 30.;

    std::vector<std::vector<LorentzChargeVector>> all_tops_v;
    std::vector<LorentzChargeVector> hadronic_tops_v;
    std::vector<LorentzChargeVector> leptonic_tops_v;

    if (truthBJets.empty() || truthWhads.empty() || truthLeptons.empty()) {
        return all_tops_v;
    }

    if (truthBJets.size() < 2) {
        return all_tops_v;
    }

    const LorentzChargeVector &leadingbjet = truthBJets[0];
    const LorentzChargeVector &subleadingbjet = truthBJets[1];
    const LorentzChargeVector &whad = truthWhads[0];
    const LorentzChargeVector &leadingLepton = truthLeptons[0];

    const LorentzChargeVector whad_b_leading = whad + leadingbjet;
    const LorentzChargeVector whad_b_subleading = whad + subleadingbjet;
    const LorentzChargeVector lep_b_leading = leadingLepton + leadingbjet;
    const LorentzChargeVector lep_b_subleading = leadingLepton + subleadingbjet;

    bool combine_hadronicW_leading_bjet = true;

    if (config()->jobConfig()->hadronicTopEstimationMode() == HadronicTopEstimation::ClosestMass) {
        if (std::abs(whad_b_leading.M() - pdg_mass_top) > std::abs(whad_b_subleading.M() - pdg_mass_top)) {
            combine_hadronicW_leading_bjet = false;
        }
    } else if (config()->jobConfig()->hadronicTopEstimationMode() == HadronicTopEstimation::SmallestChiSquare) {
        const double chi_square_1 = pow((whad_b_leading.M() - pdg_mass_top) / had_top_width, 2) + pow((lep_b_subleading.M() - lep_mass_top) / lep_top_width, 2);
        const double chi_square_2 = pow((whad_b_subleading.M() - pdg_mass_top) / had_top_width, 2) + pow((lep_b_leading.M() - lep_mass_top) / lep_top_width, 2);

        if (chi_square_1 > chi_square_2) {
            combine_hadronicW_leading_bjet = false;
        }
    } else if (config()->jobConfig()->hadronicTopEstimationMode() == HadronicTopEstimation::Minimax) {
        const double whad_b_leading_M = whad_b_leading.M();
        const double whad_b_subleading_M = whad_b_subleading.M();
        const double lepton_b_leading_M = lep_b_leading.M();
        const double lepton_b_subleading_M = lep_b_subleading.M();

        if (std::max(whad_b_leading_M, lepton_b_subleading_M) > std::max(whad_b_subleading_M, lepton_b_leading_M)) {
            combine_hadronicW_leading_bjet = false;
        }
    }

    if (combine_hadronicW_leading_bjet) {
        hadronic_tops_v.push_back(whad_b_leading);
        hadronic_tops_v.push_back(whad);
        hadronic_tops_v.push_back(leadingbjet);

        leptonic_tops_v.push_back(lep_b_subleading);
        leptonic_tops_v.push_back(leadingLepton);
        leptonic_tops_v.push_back(subleadingbjet);
    } else {
        hadronic_tops_v.push_back(whad_b_subleading);
        hadronic_tops_v.push_back(whad);
        hadronic_tops_v.push_back(subleadingbjet);

        leptonic_tops_v.push_back(lep_b_leading);
        leptonic_tops_v.push_back(leadingLepton);
        leptonic_tops_v.push_back(leadingbjet);
    }

    all_tops_v.push_back(hadronic_tops_v);
    all_tops_v.push_back(leptonic_tops_v);

    return all_tops_v;
}

} // namespace TNAnalysis
