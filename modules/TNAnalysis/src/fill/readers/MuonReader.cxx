#include "fill/readers/MuonReader.h"
#include "fill/readers/LeptonReader.h"

#include "common/Constants.h"
#include "common/LorentzChargeVector.h"
#include "common/Units.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "common/enums/Systematics.h"
#include "common/enums/WorkingPoints.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"
#include "fill/readers/METReader.h"
#include "tools/FakesManager.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

namespace TNAnalysis
{

MuonReader::MuonReader(METReader *metReader,
                       ConfigManager *config,
                       SampleInfoManager *sampleInfo,
                       SystematicsManager *systematics)
    : LeptonReader(config, sampleInfo, systematics),
      _metReader(metReader)
{
}

MuonReader::~MuonReader()
{
    delete t_mu_type;
}

size_t MuonReader::groupAndCount(bool onlyTrueLeptons)
{
    const Truth::Mode &truthMode = config()->globalConfig()->truthMode();

    _tight.clear();
    _loose.clear();
    _strictlyLoose.clear();

    if (truthMode == Truth::FakeOnly) {
        _tight_fakes.clear();
        _loose_fakes.clear();
    }

    if (preselection() && !sampleInfo()->isLite()) {
        t_mu_type->clear();
    }

    if (sampleInfo()->isLite()) {
        for (size_t k = 0; k < t_mu_type->size(); k++) {
            if (t_mu_type->at(k) == Selection::Tight) {
                _tight.push_back(k);
            } else if (t_mu_type->at(k) == Selection::StrictlyLoose) {
                _strictlyLoose.push_back(k);
            } else {
                continue;
            }

            _loose.push_back(k);
        }

        return _loose.size();
    }

    for (size_t k = 0; k < t_mu_pt->size(); k++) {
        if (preselection() && !sampleInfo()->isLite()) {
            t_mu_type->push_back(Selection::Unknown);
        }

        if (!t_mu_selected->at(k)) {
            continue;
        }

        bool isFake = false;
        if (onlyTrueLeptons && sampleInfo()->isMC() && truthMode != Truth::AllMC) {
            isFake = !isPrompt(k);
            if (isFake && truthMode != Truth::FakeOnly) {
                continue;
            }
        }

        if (t_mu_pt->at(k) * Units::GeV < config()->globalConfig()->muonPtMin()) {
            continue;
        }

        if (config()->globalConfig()->muonHighPtThreshold() > 0) {
            if (t_mu_pt->at(k) * Units::GeV >= config()->globalConfig()->muonHighPtThreshold() && !t_mu_isHighPt->at(k)) {
                continue;
            }
        }

        _loose.push_back(k);
        if (isFake) {
            _loose_fakes.push_back(particleType(k));
        }

        if (t_mu_isIsolated->at(k) == 1) {
            _tight.push_back(k);
            if (preselection() && !sampleInfo()->isLite()) {
                t_mu_type->back() = Selection::Tight;
            } else if (isFake) {
                _tight_fakes.push_back(particleType(k));
            }
        } else {
            _strictlyLoose.push_back(k);
            if (preselection() && !sampleInfo()->isLite()) {
                t_mu_type->back() = Selection::StrictlyLoose;
            }
        }
    }

    return _loose.size();
}

double MuonReader::process(Selection::Type selection)
{
    if (selection == Selection::StrictlyLoose) {
        _strictlyLoose_v.clear();

        double weight = 1;
        for (const size_t j : _strictlyLoose) {
            const LorentzChargeVector v = createVector(j);
            _strictlyLoose_v.push_back(v);

            if (fakesManager() != nullptr && !preselection()) {
                int i_fakes{};
                if (sys()->current().type == Systematics::FakeFactors && sys()->current().category == Systematics::FakeFactorsMuon && sys()->current().name.find("down") != std::string::npos) {
                    i_fakes = 1;
                } else if (sys()->current().type == Systematics::FakeFactors && sys()->current().category == Systematics::FakeFactorsMuon && sys()->current().name.find("up") != std::string::npos) {
                    i_fakes = 2;
                }

                weight *= fakesManager()->getWeight(Particle::Muon, v.Pt(), v.Eta(), _metReader->vector().Pt(), i_fakes);
            }
        }
        return weight;
    }

    _tight_v.clear();

    double weight = 1;
    for (const size_t j : _tight) {
        const LorentzChargeVector v = createVector(j);
        _tight_v.push_back(v);

        if (sampleInfo()->isMC() && !sampleInfo()->isLite()) {
            weight *= t_mu_effSF_Isol->at(j);
            weight *= t_mu_effSF_TTVA->at(j);
            if (isHighPt(j)) {
                weight *= t_mu_effSF_Reco_HighPt->at(j);
                weight *= t_mu_effSF_BadMuonVeto_HighPt->at(j);
            } else {
                weight *= t_mu_effSF_Reco->at(j);
            }
        }
    }

    return weight;
}

bool MuonReader::applyBadMuonVeto() const
{
    if (sampleInfo()->isLite()) {
        return false;
    }

    return std::ranges::any_of(_loose, [this](size_t j) { return isBadMuon(j); });
}

bool MuonReader::isBadMuon(size_t index) const
{
    if (isHighPt(index)) {
        return t_mu_isBadMuon_HighPt->at(index);
    }

    return t_mu_isBadMuon->at(index);
}

bool MuonReader::isHighPt(size_t index) const
{
    if (config()->globalConfig()->muonHighPtThreshold() <= 0) {
        return false;
    }

    return t_mu_pt->at(index) * Units::GeV >= config()->globalConfig()->muonHighPtThreshold() && t_mu_isHighPt->at(index);
}

IFF::Type MuonReader::particleType(size_t index) const
{
    if (t_mu_truthSignal != nullptr && t_mu_truthSignal->at(index) == 1) {
        return IFF::Type::PromptMuon;
    }

    return static_cast<IFF::Type>(t_mu_truthClassification->at(index));
}

bool MuonReader::isPrompt(size_t index) const
{
    if (config()->globalConfig()->truthMCTC()) {
        return t_mu_truthIsPrompt->at(index) == 1;
    }

    const IFF::Type type = particleType(index);
    return type == IFF::Type::PromptMuon;
}

LorentzChargeVector MuonReader::createVector(size_t index) const
{
    return {t_mu_pt->at(index) * Units::GeV,
            t_mu_eta->at(index),
            t_mu_phi->at(index),
            MuonMass * Units::GeV,
            t_mu_charge->at(index),
            index};
}

std::string MuonReader::selectionSuffix()
{
    switch (config()->globalConfig()->ORSelection()) {
    case ORSelection::NoTaus:
        return "";
    case ORSelection::Taus:
        return "_taus";
    case ORSelection::BaselineTaus:
        return "_taus_anti";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

void MuonReader::setBranches(TChain *chain,
                             std::vector<TBranch *> *branches)
{
    const std::string reco = MuonReco::string(config()->globalConfig()->muonRecoTight());
    const std::string isol = MuonIsolation::string(config()->globalConfig()->muonIsolation());

    setBranch(chain, branches, "mu_charge", &t_mu_charge);
    setBranch(chain, branches, sys()->branchName("mu_pt", Systematics::MuonPt, sampleInfo()->isLite()), &t_mu_pt);
    setBranch(chain, branches, "mu_eta", &t_mu_eta);
    setBranch(chain, branches, "mu_phi", &t_mu_phi);

    if (!sampleInfo()->isLite()) {
        if (chain->FindBranch("mu_momentum_resolution") != nullptr) {
            setBranch(chain, branches, "mu_momentum_resolution", &t_mu_momentum_resolution);
        }
    }

    if (sampleInfo()->isLite()) {
        setBranch(chain, branches, "mu_type", &t_mu_type);
    } else {
        setBranch(chain, branches, sys()->branchName("mu_selected" + selectionSuffix(), Systematics::MuonSelected), &t_mu_selected);
        if (chain->FindBranch(sys()->branchName("mu_isBadMuon_" + reco, Systematics::MuonIsBadMuon).c_str()) != nullptr) {
            setBranch(chain, branches, sys()->branchName("mu_isBadMuon_" + reco, Systematics::MuonIsBadMuon), &t_mu_isBadMuon);
        } else {
            setBranch(chain, branches, sys()->branchName("mu_isBadMuon", Systematics::MuonIsBadMuon), &t_mu_isBadMuon);
        }
        setBranch(chain, branches, sys()->branchName("mu_isIsolated_" + isol, Systematics::MuonIsolated), &t_mu_isIsolated);

        if (config()->globalConfig()->muonHighPtThreshold() > 0) {
            setBranch(chain, branches, sys()->branchName("mu_HighPt", Systematics::MuonIsHighPt), &t_mu_isHighPt);
            setBranch(chain, branches, sys()->branchName("mu_isBadMuon_HighPt", Systematics::MuonIsBadMuon), &t_mu_isBadMuon_HighPt);
        }
    }

    if (!sampleInfo()->isLite() && sampleInfo()->isMC()) {
        setBranch(chain, branches, isLegacy() ? "mu_truthClassification" : "mu_truth_classification", &t_mu_truthClassification);

        if (config()->globalConfig()->truthMCTC()) {
            setBranch(chain, branches, isLegacy() ? "mu_truthIsPrompt" : "mu_truth_isPrompt", &t_mu_truthIsPrompt);
        }
        if (chain->FindBranch("mu_truthSignal") != nullptr) {
            setBranch(chain, branches, "mu_truthSignal", &t_mu_truthSignal);
        }
        if (chain->FindBranch("mu_truthFromBSM") != nullptr) {
            setBranch(chain, branches, "mu_truthFromBSM", &t_mu_truthFromBSM);
        }
        if (chain->FindBranch("mu_truthFromHadron") != nullptr) {
            setBranch(chain, branches, "mu_truthFromHadron", &t_mu_truthFromHadron);
        }
        if (chain->FindBranch("mu_truthFromTau") != nullptr) {
            setBranch(chain, branches, "mu_truthFromTau", &t_mu_truthFromTau);
        }

        setBranch(chain, branches, sys()->branchName("mu_effSF_Isol_" + isol, Systematics::MuonEffIsolation), &t_mu_effSF_Isol);
        if (chain->FindBranch(sys()->branchName("mu_effSF_Reco_" + reco, Systematics::MuonEffReco).c_str()) != nullptr) {
            setBranch(chain, branches, sys()->branchName("mu_effSF_Reco_" + reco, Systematics::MuonEffReco), &t_mu_effSF_Reco);
        } else {
            setBranch(chain, branches, sys()->branchName("mu_effSF_Reco", Systematics::MuonEffReco), &t_mu_effSF_Reco);
        }
        setBranch(chain, branches, sys()->branchName("mu_effSF_TTVA", Systematics::MuonEffTTVA), &t_mu_effSF_TTVA);

        if (config()->globalConfig()->muonHighPtThreshold() > 0) {
            setBranch(chain, branches, sys()->branchName("mu_effSF_Reco_HighPt", Systematics::MuonEffReco), &t_mu_effSF_Reco_HighPt);
            setBranch(chain, branches, sys()->branchName("mu_effSF_BadMuonVeto_HighPt", Systematics::MuonEffBadMuonVeto), &t_mu_effSF_BadMuonVeto_HighPt);
        }
    }
}

void MuonReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    t_mu_type = new std::vector<int>;

    setPreselectionBranch(tree, "mu_charge", &t_mu_charge);
    setPreselectionBranch(tree, "mu_pt", &t_mu_pt);
    setPreselectionBranch(tree, "mu_eta", &t_mu_eta);
    setPreselectionBranch(tree, "mu_phi", &t_mu_phi);
    setPreselectionBranch(tree, "mu_type", &t_mu_type);
}

} // namespace TNAnalysis
