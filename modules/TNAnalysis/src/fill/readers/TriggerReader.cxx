#include "fill/readers/TriggerReader.h"
#include "fill/readers/BaseReader.h"

#include "common/Helpers.h"
#include "common/LorentzChargeVector.h"
#include "common/Triggers.h"
#include "common/enums/Particles.h"
#include "common/enums/Systematics.h"
#include "common/enums/WorkingPoints.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "common/errors/TriggerError.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/MuonReader.h"
#include "fill/readers/TauReader.h"
#include "fill/trigger/ScaleFactorTool.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace TNAnalysis
{

TriggerReader::TriggerReader(ElectronReader *electronReader,
                             MuonReader *muonReader,
                             TauReader * /*tauReader*/,
                             ConfigManager *config,
                             SampleInfoManager *sampleInfo,
                             SystematicsManager *systematics)
    : BaseReader(config, sampleInfo, systematics),
      _electronReader(electronReader),
      _muonReader(muonReader)
{
}

void TriggerReader::setRunNumber(uint32_t runNumber)
{
    _runNumber = runNumber;
}

void TriggerReader::configure(Trigger::Type type)
{
    if (config()->jobConfig()->triggerType() != Trigger::Unknown) {
        type = config()->jobConfig()->triggerType();
    }

    if (_currentType == type) {
        return;
    }

    _currentType = type;

    _sfTool = std::make_unique<Trigger::ScaleFactorTool>(type, this, _electronReader, _muonReader);
    _sfTool->initialize();
}

bool TriggerReader::validate()
{
    if (sampleInfo()->isLite() || _currentType == Trigger::Disabled) {
        return true;
    }

    if (!t_GRLPassedMap.empty()) {
        bool passedAny{};
        for (const auto &[GRL, passed] : t_GRLPassedMap) {
            passedAny = passedAny || passed > 0;
        }
        if (!passedAny) {
            return false;
        }
    }

    _currentTriggers.clear();

    for (const Trigger::RunInfo &info : Trigger::get(_currentType, isLegacy())) {
        if (info.min_run > _runNumber || info.max_run <= _runNumber) {
            continue;
        }

        for (const std::string &trigger : info.triggers) {
            if (t_trigPassedMap.at(trigger)) {
                _currentTriggers.push_back(info);
                if (!sampleInfo()->isMC()) {
                    auto it = t_triggerPrescalesLumiMap.find(trigger);
                    if (it != t_triggerPrescalesLumiMap.end() && it->second > 0) {
                        _currentTriggers.back().prescale = it->second;
                    }
                }
            }
        }
    }

    return !_currentTriggers.empty();
}

void TriggerReader::getEfficiencyMC(const std::string &trigger,
                                    Particle::Type particle,
                                    size_t index,
                                    double *efficiency) const
{
    if (particle == Particle::Electron) {
        if (!contains(_electronReader->tight(), index)) {
            *efficiency = 1;
            return;
        }
    } else if (particle == Particle::Muon) {
        if (!contains(_muonReader->tight(), index)) {
            *efficiency = 1;
            return;
        }
    }

    if (trigger == "e24_lhmedium_L1EM20VH_OR_e60_lhmedium_OR_e120_lhloose"
        || trigger == "e26_lhtight_nod0_ivarloose_OR_e60_lhmedium_nod0_OR_e140_lhloose_nod0") {
        if (t_el_effMC_Trig_SINGLE_E != nullptr) {
            *efficiency = t_el_effMC_Trig_SINGLE_E->at(index);
        } else {
            *efficiency = 1;
        }
    } else if (trigger == "e12_lhloose_L1EM10VH"
               || trigger == "e17_lhvloose_nod0"
               || trigger == "e24_lhvloose_nod0_L1EM20VH") {
        *efficiency = t_el_effMC_Trig_DI_E->at(index);
    } else if (trigger == "e17_lhvloose_nod0_L1EM15VHI") {
        *efficiency = t_el_effMC_Trig_DI_E_LOW->at(index);
    } else if (trigger == "e17_lhloose"
               || trigger == "e17_lhloose_nod0") {
        *efficiency = t_el_effMC_Trig_MULTI_E_e17->at(index);
    } else if (trigger == "mu20_iloose_L1MU15_OR_mu40" || trigger == "mu20_iloose_L1MU15_OR_mu50") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effMC_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40_HighPt->at(index);
        } else {
            *efficiency = t_mu_effMC_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40->at(index);
        }
    } else if (trigger == "mu26_ivarmedium_OR_mu50") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effMC_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50_HighPt->at(index);
        } else {
            *efficiency = t_mu_effMC_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50->at(index);
        }
    } else if (trigger == "mu8noL1") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effMC_Trig_HLT_mu8noL1_HighPt->at(index);
        } else {
            *efficiency = t_mu_effMC_Trig_HLT_mu8noL1->at(index);
        }
    } else if (trigger == "mu14") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effMC_Trig_HLT_mu14_HighPt->at(index);
        } else {
            *efficiency = t_mu_effMC_Trig_HLT_mu14->at(index);
        }
    } else if (trigger == "mu18") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effMC_Trig_HLT_mu18_HighPt->at(index);
        } else {
            *efficiency = t_mu_effMC_Trig_HLT_mu18->at(index);
        }
    } else if (trigger == "mu22") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effMC_Trig_HLT_mu22_HighPt->at(index);
        } else {
            *efficiency = t_mu_effMC_Trig_HLT_mu22->at(index);
        }
    } else {
        throw RuntimeError(trigger, TriggerError::UnknownChainError);
    }
}

void TriggerReader::getEfficiencyData(const std::string &trigger,
                                      Particle::Type particle,
                                      size_t index,
                                      double *efficiency) const
{
    if (particle == Particle::Electron) {
        if (!contains(_electronReader->tight(), index)) {
            *efficiency = 1;
            return;
        }
    } else if (particle == Particle::Muon) {
        if (!contains(_muonReader->tight(), index)) {
            *efficiency = 1;
            return;
        }
    }

    if (trigger == "e24_lhmedium_L1EM20VH_OR_e60_lhmedium_OR_e120_lhloose"
        || trigger == "e26_lhtight_nod0_ivarloose_OR_e60_lhmedium_nod0_OR_e140_lhloose_nod0") {
        if (t_el_effMC_Trig_SINGLE_E != nullptr) {
            *efficiency = t_el_effMC_Trig_SINGLE_E->at(index);
        } else {
            *efficiency = 1;
        }
    } else if (trigger == "e12_lhloose_L1EM10VH"
               || trigger == "e17_lhvloose_nod0"
               || trigger == "e24_lhvloose_nod0_L1EM20VH") {
        *efficiency = t_el_effSF_Trig_DI_E->at(index) * t_el_effMC_Trig_DI_E->at(index);
    } else if (trigger == "e17_lhvloose_nod0_L1EM15VHI") {
        *efficiency = t_el_effSF_Trig_DI_E_LOW->at(index) * t_el_effMC_Trig_DI_E_LOW->at(index);
    } else if (trigger == "e17_lhloose"
               || trigger == "e17_lhloose_nod0") {
        *efficiency = t_el_effSF_Trig_MULTI_E_e17->at(index) * t_el_effMC_Trig_MULTI_E_e17->at(index);
    } else if (trigger == "mu20_iloose_L1MU15_OR_mu40" || trigger == "mu20_iloose_L1MU15_OR_mu50") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effData_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40_HighPt->at(index);
        } else {
            *efficiency = t_mu_effData_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40->at(index);
        }
    } else if (trigger == "mu26_ivarmedium_OR_mu50") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effData_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50_HighPt->at(index);
        } else {
            *efficiency = t_mu_effData_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50->at(index);
        }
    } else if (trigger == "mu8noL1") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effData_Trig_HLT_mu8noL1_HighPt->at(index);
        } else {
            *efficiency = t_mu_effData_Trig_HLT_mu8noL1->at(index);
        }
    } else if (trigger == "mu14") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effData_Trig_HLT_mu14_HighPt->at(index);
        } else {
            *efficiency = t_mu_effData_Trig_HLT_mu14->at(index);
        }
    } else if (trigger == "mu18") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effData_Trig_HLT_mu18_HighPt->at(index);
        } else {
            *efficiency = t_mu_effData_Trig_HLT_mu18->at(index);
        }
    } else if (trigger == "mu22") {
        if (_muonReader->isHighPt(index)) {
            *efficiency = t_mu_effData_Trig_HLT_mu22_HighPt->at(index);
        } else {
            *efficiency = t_mu_effData_Trig_HLT_mu22->at(index);
        }
    } else {
        throw RuntimeError(trigger, TriggerError::UnknownChainError);
    }
}

bool TriggerReader::match(const std::vector<size_t> &electrons,
                          const std::vector<size_t> &muons,
                          const std::vector<size_t> &taus,
                          double *weight,
                          bool dataUnprescale) const
{
    if (sampleInfo()->isLite()) {
        return true;
    }

    int count = 0;
    bool matched = false;

    for (const Trigger::RunInfo &triggerInfo : _currentTriggers) {
        for (const std::string &trigger : triggerInfo.triggers) {
            const auto &electronList = t_el_trigMatchMap.find(trigger);
            const auto &muonList = t_mu_trigMatchMap.find(trigger);
            const auto &dileptonList = t_trigMatchMapDilep.find(trigger);

            switch (Trigger::type(trigger)) {
            case Trigger::SingleElectron:
                for (const size_t i : electrons) {
                    if (_electronReader->pt(i) < triggerInfo.min_pt || _electronReader->pt(i) >= triggerInfo.max_pt) {
                        continue;
                    }

                    if (trigger.find("etcut") != std::string::npos) {
                        // temporarily disable etcut trigger matching
                        count++;
                        break;
                    }

                    if (electronList->second->at(i)) {
                        count++;
                        break;
                    }
                }
                if (count >= 1) {
                    matched = true;
                }
                break;
            case Trigger::DiElectron:
                if (electrons.size() < 2) {
                    break;
                }

                if (dileptonList == t_trigMatchMapDilep.end() || dileptonList == nullptr) {
                    throw RuntimeError(trigger, InternalError::UndefinedBehaviour);
                }

                for (const auto &[e1, e2] : *dileptonList->second) {
                    for (size_t i = 0; i < electrons.size() - 1; i++) {
                        for (size_t j = i + 1; j < electrons.size(); j++) {
                            if (e1 == electrons[i] && e2 == electrons[j]) {
                                matched = true;
                                break;
                            }
                        }

                        if (matched) {
                            break;
                        }
                    }

                    if (matched) {
                        break;
                    }
                }
                break;
            case Trigger::SingleMuon:
                for (const size_t i : muons) {
                    if (_muonReader->pt(i) < triggerInfo.min_pt || _muonReader->pt(i) >= triggerInfo.max_pt) {
                        continue;
                    }

                    if (muonList->second->at(i)) {
                        count++;
                        break;
                    }
                }
                if (count >= 1) {
                    matched = true;
                }
                break;
            case Trigger::DiMuon:
                if (muons.size() < 2) {
                    break;
                }

                if (dileptonList == t_trigMatchMapDilep.end() || dileptonList == nullptr) {
                    throw RuntimeError(trigger, InternalError::UndefinedBehaviour);
                }

                for (const auto &[m1, m2] : *dileptonList->second) {
                    for (size_t i = 0; i < muons.size() - 1; i++) {
                        for (size_t j = i + 1; j < muons.size(); j++) {
                            if (m1 == muons[i] && m2 == muons[j]) {
                                matched = true;
                                break;
                            }
                        }

                        if (matched) {
                            break;
                        }
                    }

                    if (matched) {
                        break;
                    }
                }
                break;
            case Trigger::DiLeptonElectronMuon:
                if (electrons.empty() || muons.empty()) {
                    break;
                }

                if (dileptonList == t_trigMatchMapDilep.end() || dileptonList == nullptr) {
                    throw RuntimeError(trigger, InternalError::UndefinedBehaviour);
                }

                for (const auto &[l1, l2] : *dileptonList->second) {
                    for (const size_t electron : electrons) {
                        for (const size_t muon : muons) {
                            if (l1 == electron && l2 == muon) {
                                matched = true;
                                break;
                            }
                        }

                        if (matched) {
                            break;
                        }
                    }

                    if (matched) {
                        break;
                    }
                }
                break;
            case Trigger::DiTau:
                if (taus.size() < 2) {
                    break;
                }

                if (dileptonList == t_trigMatchMapDilep.end() || dileptonList == nullptr) {
                    throw RuntimeError(trigger, InternalError::UndefinedBehaviour);
                }

                for (const auto &[t1, t2] : *dileptonList->second) {
                    for (size_t i = 0; i < taus.size() - 1; i++) {
                        for (size_t j = i + 1; j < taus.size(); j++) {
                            if (t1 == taus[i] && t2 == taus[j]) {
                                matched = true;
                                break;
                            }
                        }
                        if (matched) {
                            break;
                        }
                    }
                    if (matched) {
                        break;
                    }
                }
                break;
            case Trigger::SingleLepton:
            case Trigger::SingleElectronFakes:
            case Trigger::SingleMuonFakes:
            case Trigger::DiLepton:
            case Trigger::Multijet:
            case Trigger::JetAll:
            case Trigger::JetLooseOnly:
            case Trigger::BJetAll:
            case Trigger::Disabled:
            case Trigger::Unknown:
                throw RuntimeError("", InternalError::UndefinedBehaviour);
            }

            if (matched) {
                break;
            }
        }

        if (matched) {
            if (weight != nullptr && !sampleInfo()->isMC() && dataUnprescale && triggerInfo.prescale > 0) {
                (*weight) *= triggerInfo.prescale;
            }
            break;
        }
    }

    // TODO(tau-SFs): Remove the DiTau exclusion when SF are implemented for tau triggers
    if (matched && weight != nullptr && !dataUnprescale && sampleInfo()->isMC() && _sfTool != nullptr && _currentType != Trigger::DiTau) {
        const double sf = _sfTool->getEfficiencyScaleFactor(_runNumber);
        if (sf > 0) {
            (*weight) *= sf;
        } else {
            return false;
        }
    }

    return matched;
}

LorentzChargeVector TriggerReader::createVector(size_t /* index */) const
{
    return {0, 0, 0, 0, 0};
}

void TriggerReader::setBranches(TChain *chain,
                                std::vector<TBranch *> *branches)
{
    if (_currentType == Trigger::Unknown) {
        throw RuntimeError("Not configured", TriggerError::UnknownTypeError);
    }

    if (sampleInfo()->isLite()) {
        return;
    }

    const std::string electronID = ElectronID::string(config()->globalConfig()->electronIdTight());
    const std::string electronIsol = ElectronIsolation::string(config()->globalConfig()->electronIsolation());
    const std::string muonReco = MuonReco::string(config()->globalConfig()->muonRecoTight());
    const std::string muonRecoHighPt = MuonReco::string(MuonReco::HighPt);

    t_trigPassedMap.clear();
    t_triggerPrescalesLumiMap.clear();
    t_el_trigMatchMap.clear();
    t_mu_trigMatchMap.clear();
    t_trigMatchMapDilep.clear();
    t_GRLPassedMap.clear();

    for (const Trigger::RunInfo &info : Trigger::get(_currentType, isLegacy())) {
        for (const std::string &trigger : info.triggers) {
            const std::string triggerBranchName = replaceAll(replaceAll(trigger, ".", "p"), "-", "_");
            auto [it, inserted] = t_trigPassedMap.emplace(trigger, false);
            if (inserted) {
                setBranch(chain, branches, "trigPassed_" + triggerBranchName, &it->second);
            }

            if (!sampleInfo()->isMC() && (_currentType == Trigger::SingleElectronFakes || _currentType == Trigger::SingleMuonFakes)) {
                auto [it, inserted] = t_triggerPrescalesLumiMap.emplace(trigger, 0);
                if (inserted) {
                    setBranch(chain, branches, "trigPrescale_" + triggerBranchName, &it->second);
                }
            }

            const Trigger::Type type = Trigger::type(trigger);
            if (type == Trigger::SingleElectron) {
                auto [it, inserted] = t_el_trigMatchMap.emplace(trigger, nullptr);
                if (inserted) {
                    setBranch(chain, branches, (isLegacy() ? "el_matched_" : "el_trigMatched_") + triggerBranchName, &it->second);
                }
            } else if (type == Trigger::SingleMuon) {
                auto [it, insertion] = t_mu_trigMatchMap.emplace(trigger, nullptr);
                if (insertion) {
                    setBranch(chain, branches, (isLegacy() ? "mu_matched_" : "mu_trigMatched_") + triggerBranchName, &it->second);
                }
            } else if (type == Trigger::DiElectron || type == Trigger::DiMuon || type == Trigger::DiLeptonElectronMuon || type == Trigger::DiTau) {
                auto [it, insertion] = t_trigMatchMapDilep.emplace(trigger, nullptr);
                if (insertion) {
                    setBranch(chain, branches, (isLegacy() ? "trigMatchedPairs_" : "trigMatched_") + triggerBranchName, &it->second);
                }
            } else if (type != Trigger::Multijet) {
                throw RuntimeError("", InternalError::UndefinedBehaviour);
            }
        }
    }

    std::vector<std::string> GRLBranches;
    if (_currentType == Trigger::JetAll) {
        GRLBranches = {"GRL2015", "GRL2016", "GRL2017_JetHLT", "GRL2018"};
    } else if (_currentType == Trigger::Multijet || _currentType == Trigger::BJetAll) {
        GRLBranches = {"GRL2015", "GRL2016_BjetHLT", "GRL2017_BjetHLT", "GRL2018_BjetHLT"};
    }
    for (const std::string &GRLBranch : GRLBranches) {
        auto [it, inserted] = t_GRLPassedMap.emplace(GRLBranch, 0);
        if (inserted) {
            setBranch(chain, branches, GRLBranch, &it->second);
        }
    }

    if (sampleInfo()->isMC()) {
        if (config()->globalConfig()->electronIsolation() != ElectronIsolation::PLVTight && config()->globalConfig()->electronIsolation() != ElectronIsolation::PLVLoose) {
            if (_currentType == Trigger::SingleLepton || _currentType == Trigger::SingleElectron) {
                setBranch(chain, branches, sys()->branchName("el_effSF_Trig_" + electronID + "_" + electronIsol + "_SINGLE_E_2015_e24_lhmedium_L1EM20VH_OR_e60_lhmedium_OR_e120_lhloose_2016_2018_e26_lhtight_nod0_ivarloose_OR_e60_lhmedium_nod0_OR_e140_lhloose_nod0", Systematics::ElectronEffTriggerSF), &t_el_effSF_Trig_SINGLE_E);
                setBranch(chain, branches, sys()->branchName("el_effMC_Trig_" + electronID + "_" + electronIsol + "_SINGLE_E_2015_e24_lhmedium_L1EM20VH_OR_e60_lhmedium_OR_e120_lhloose_2016_2018_e26_lhtight_nod0_ivarloose_OR_e60_lhmedium_nod0_OR_e140_lhloose_nod0", Systematics::ElectronEffTriggerMC), &t_el_effMC_Trig_SINGLE_E);
            }
        }

        if (_currentType == Trigger::DiLepton || _currentType == Trigger::DiElectron) {
            setBranch(chain, branches, sys()->branchName("el_effSF_Trig_" + electronID + "_" + electronIsol + "_DI_E_2015_e12_lhloose_L1EM10VH_2016_e17_lhvloose_nod0_2017_2018_e24_lhvloose_nod0_L1EM20VH", Systematics::ElectronEffTriggerSF), &t_el_effSF_Trig_DI_E);
            setBranch(chain, branches, sys()->branchName("el_effMC_Trig_" + electronID + "_" + electronIsol + "_DI_E_2015_e12_lhloose_L1EM10VH_2016_e17_lhvloose_nod0_2017_2018_e24_lhvloose_nod0_L1EM20VH", Systematics::ElectronEffTriggerMC), &t_el_effMC_Trig_DI_E);

            setBranch(chain, branches, sys()->branchName("el_effSF_Trig_" + electronID + "_" + electronIsol + "_DI_E_2015_e12_lhloose_L1EM10VH_2016_e17_lhvloose_nod0_2017_2018_e17_lhvloose_nod0_L1EM15VHI", Systematics::ElectronEffTriggerSF), &t_el_effSF_Trig_DI_E_LOW);
            setBranch(chain, branches, sys()->branchName("el_effMC_Trig_" + electronID + "_" + electronIsol + "_DI_E_2015_e12_lhloose_L1EM10VH_2016_e17_lhvloose_nod0_2017_2018_e17_lhvloose_nod0_L1EM15VHI", Systematics::ElectronEffTriggerMC), &t_el_effMC_Trig_DI_E_LOW);
        }

        if (_currentType == Trigger::SingleLepton || _currentType == Trigger::SingleMuon) {
            if (isLegacy()) {
                setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonReco + "_HLT_mu20_iloose_L1MU15_OR_HLT_mu50", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40);
                setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonReco + "_HLT_mu20_iloose_L1MU15_OR_HLT_mu50", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40);
            } else {
                setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonReco + "_HLT_mu20_iloose_L1MU15_OR_HLT_mu40", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40);
                setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonReco + "_HLT_mu20_iloose_L1MU15_OR_HLT_mu40", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40);
            }
            setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonReco + "_HLT_mu26_ivarmedium_OR_HLT_mu50", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50);
            setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonReco + "_HLT_mu26_ivarmedium_OR_HLT_mu50", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50);

            if (config()->globalConfig()->muonHighPtThreshold() > 0) {
                if (isLegacy()) {
                    setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonRecoHighPt + "_HLT_mu20_iloose_L1MU15_OR_HLT_mu50", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40_HighPt);
                    setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonRecoHighPt + "_HLT_mu20_iloose_L1MU15_OR_HLT_mu50", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40_HighPt);
                } else {
                    setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonRecoHighPt + "_HLT_mu20_iloose_L1MU15_OR_HLT_mu40", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40_HighPt);
                    setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonRecoHighPt + "_HLT_mu20_iloose_L1MU15_OR_HLT_mu40", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40_HighPt);
                }
                setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonRecoHighPt + "_HLT_mu26_ivarmedium_OR_HLT_mu50", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50_HighPt);
                setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonRecoHighPt + "_HLT_mu26_ivarmedium_OR_HLT_mu50", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50_HighPt);
            }
        }

        if (_currentType == Trigger::DiLepton || _currentType == Trigger::DiMuon) {
            setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonReco + "_HLT_mu8noL1", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu8noL1);
            setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonReco + "_HLT_mu8noL1", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu8noL1);
            setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonReco + "_HLT_mu18", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu18);
            setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonReco + "_HLT_mu18", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu18);
            setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonReco + "_HLT_mu22", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu22);
            setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonReco + "_HLT_mu22", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu22);

            if (config()->globalConfig()->muonHighPtThreshold() > 0) {
                setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonRecoHighPt + "_HLT_mu8noL1", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu8noL1_HighPt);
                setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonRecoHighPt + "_HLT_mu8noL1", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu8noL1_HighPt);
                setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonRecoHighPt + "_HLT_mu18", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu18_HighPt);
                setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonRecoHighPt + "_HLT_mu18", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu18_HighPt);
                setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonRecoHighPt + "_HLT_mu22", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu22_HighPt);
                setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonRecoHighPt + "_HLT_mu22", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu22_HighPt);
            }
        }

        if (_currentType == Trigger::DiLepton || _currentType == Trigger::DiLeptonElectronMuon) {
            setBranch(chain, branches, sys()->branchName("el_effSF_Trig_" + electronID + "_" + electronIsol + "_MULTI_L_2015_e17_lhloose_2016_2018_e17_lhloose_nod0", Systematics::ElectronEffTriggerSF), &t_el_effSF_Trig_MULTI_E_e17);
            setBranch(chain, branches, sys()->branchName("el_effMC_Trig_" + electronID + "_" + electronIsol + "_MULTI_L_2015_e17_lhloose_2016_2018_e17_lhloose_nod0", Systematics::ElectronEffTriggerMC), &t_el_effMC_Trig_MULTI_E_e17);
            setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonReco + "_HLT_mu14", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu14);
            setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonReco + "_HLT_mu14", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu14);

            if (config()->globalConfig()->muonHighPtThreshold() > 0) {
                setBranch(chain, branches, sys()->branchName("mu_effData_Trig_" + muonRecoHighPt + "_HLT_mu14", Systematics::MuonEffTrigger), &t_mu_effData_Trig_HLT_mu14_HighPt);
                setBranch(chain, branches, sys()->branchName("mu_effMC_Trig_" + muonRecoHighPt + "_HLT_mu14", Systematics::MuonEffTrigger), &t_mu_effMC_Trig_HLT_mu14_HighPt);
            }
        }
    }
}

void TriggerReader::setPreselectionBranches(TTree * /* tree */)
{
}

} // namespace TNAnalysis
