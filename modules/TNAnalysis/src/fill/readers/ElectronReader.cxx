#include "fill/readers/ElectronReader.h"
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
#include "config/JobConfig.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"
#include "fill/readers/METReader.h"
#include "tools/FakesManager.h"

#include <cstddef>
#include <string>
#include <vector>

namespace TNAnalysis
{

ElectronReader::ElectronReader(METReader *metReader,
                               ConfigManager *config,
                               SampleInfoManager *sampleInfo,
                               SystematicsManager *systematics)
    : LeptonReader(config, sampleInfo, systematics),
      _metReader(metReader) {}

ElectronReader::~ElectronReader()
{
    delete t_el_type;
}

size_t ElectronReader::groupAndCount(bool onlyTrueLeptons)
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
        t_el_type->clear();
    }

    if (sampleInfo()->isLite()) {
        for (size_t k = 0; k < t_el_type->size(); k++) {
            if (t_el_type->at(k) == Selection::Tight) {
                _tight.push_back(k);
            } else if (t_el_type->at(k) == Selection::StrictlyLoose) {
                _strictlyLoose.push_back(k);
            } else {
                continue;
            }

            _loose.push_back(k);
        }

        return _loose.size();
    }

    for (size_t k = 0; k < t_el_pt->size(); k++) {
        if (preselection() && !sampleInfo()->isLite()) {
            t_el_type->push_back(Selection::Unknown);
        }

        if (!t_el_selected->at(k)) {
            continue;
        }

        bool isFake = false;
        if (onlyTrueLeptons && sampleInfo()->isMC() && truthMode != Truth::AllMC) {
            isFake = !isPrompt(k);
            if (isFake && truthMode != Truth::FakeOnly) {
                continue;
            }
        }

        if (t_el_pt->at(k) * Units::GeV < config()->globalConfig()->electronPtMin()) {
            continue;
        }

        if (config()->jobConfig()->chargeFlipMode() == ChargeFlip::EgammaECIDS) {
            if (t_el_passesECIDS->at(k) == 0) {
                continue;
            }
        }

        if (config()->globalConfig()->alternativeElectronSelection()) {
            if (t_el_isIsolated->at(k) == 0 && t_el_idTight->at(k) == 0) {
                continue;
            }
        }

        _loose.push_back(k);
        if (isFake) {
            _loose_fakes.push_back(particleType(k));
        }

        if (t_el_isIsolated->at(k) == 1 && (config()->globalConfig()->electronIdEqual() || t_el_idTight->at(k) == 1)) {
            _tight.push_back(k);
            if (preselection() && !sampleInfo()->isLite()) {
                t_el_type->back() = Selection::Tight;
            } else if (isFake) {
                _tight_fakes.push_back(particleType(k));
            }
        } else {
            _strictlyLoose.push_back(k);
            if (preselection() && !sampleInfo()->isLite()) {
                t_el_type->back() = Selection::StrictlyLoose;
            }
        }
    }

    return _loose.size();
}

double ElectronReader::process(Selection::Type selection)
{
    if (selection == Selection::StrictlyLoose) {
        _strictlyLoose_v.clear();

        double weight = 1;
        for (const size_t j : _strictlyLoose) {
            const LorentzChargeVector v = createVector(j);
            _strictlyLoose_v.push_back(v);

            if (fakesManager() != nullptr && !preselection()) {
                int i_fakes{};
                if (sys()->current().type == Systematics::FakeFactors && sys()->current().category == Systematics::FakeFactorsElectron && sys()->current().name.find("down") != std::string::npos) {
                    i_fakes = 1;
                } else if (sys()->current().type == Systematics::FakeFactors && sys()->current().category == Systematics::FakeFactorsElectron && sys()->current().name.find("up") != std::string::npos) {
                    i_fakes = 2;
                }

                weight *= fakesManager()->getWeight(Particle::Electron, v.Pt(), t_el_caloCluster_eta->at(j), _metReader->vector().Pt(), i_fakes);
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
            weight *= t_el_effSF_Isol->at(j);
            weight *= t_el_effSF_PID->at(j);
            weight *= t_el_effSF_Reco->at(j);

            if ((config()->jobConfig()->chargeFlipMode() == ChargeFlip::Egamma || config()->jobConfig()->chargeFlipMode() == ChargeFlip::EgammaECIDS) && t_el_effSF_Chflip != nullptr) {
                weight *= t_el_effSF_Chflip->at(j);
            }

            if (config()->jobConfig()->chargeFlipMode() == ChargeFlip::EgammaECIDS && t_el_effSF_ECIDS != nullptr) {
                weight *= t_el_effSF_ECIDS->at(j);
            }
        }
    }

    return weight;
}

IFF::Type ElectronReader::particleType(size_t index) const
{
    if (t_el_truthSignal != nullptr && t_el_truthSignal->at(index) == 1) {
        return IFF::Type::IsoElectron;
    }

    return static_cast<IFF::Type>(t_el_truthClassification->at(index));
}

bool ElectronReader::isPrompt(size_t index) const
{
    if (config()->globalConfig()->truthMCTC()) {
        const bool isPrompt = t_el_truthIsPrompt->at(index) == 1;
        if (isPrompt) {
            return true;
        }

        if (config()->globalConfig()->truthMCTCChargeFlipFallback()) {
            const IFF::Type type = particleType(index);
            return type == IFF::Type::ChargeFlipIsoElectron;
        }

        return false;
    }

    const IFF::Type type = particleType(index);
    return type == IFF::Type::IsoElectron
           || type == IFF::Type::ChargeFlipIsoElectron;
}

LorentzChargeVector ElectronReader::createVector(size_t index) const
{
    return {t_el_pt->at(index) * Units::GeV,
            t_el_eta->at(index),
            t_el_phi->at(index),
            ElectronMass * Units::GeV,
            t_el_charge->at(index),
            index};
}

std::string ElectronReader::selectionSuffix()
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

void ElectronReader::setBranches(TChain *chain,
                                 std::vector<TBranch *> *branches)
{
    const std::string id = ElectronID::string(config()->globalConfig()->electronIdTight());
    const std::string isol = ElectronIsolation::string(config()->globalConfig()->electronIsolation());

    setBranch(chain, branches, "el_charge", &t_el_charge);
    setBranch(chain, branches, sys()->branchName("el_pt", Systematics::ElectronPt, sampleInfo()->isLite()), &t_el_pt);
    setBranch(chain, branches, "el_eta", &t_el_eta);
    setBranch(chain, branches, "el_caloCluster_eta", &t_el_caloCluster_eta);
    setBranch(chain, branches, "el_phi", &t_el_phi);

    if (sampleInfo()->isLite()) {
        setBranch(chain, branches, "el_type", &t_el_type);
    } else {
        setBranch(chain, branches, sys()->branchName("el_selected" + selectionSuffix(), Systematics::ElectronSelected), &t_el_selected);

        if (!config()->globalConfig()->electronIdEqual()) {
            setBranch(chain, branches, "el_likelihood_" + id, &t_el_idTight);
        }

        if (config()->jobConfig()->chargeFlipMode() == ChargeFlip::EgammaECIDS) {
            setBranch(chain, branches, "el_passesECIDSloose", &t_el_passesECIDS);
        }

        setBranch(chain, branches, sys()->branchName("el_isIsolated_" + isol, Systematics::ElectronIsolated), &t_el_isIsolated);
    }

    if (!sampleInfo()->isLite() && sampleInfo()->isMC()) {
        setBranch(chain, branches, isLegacy() ? "el_truthClassification" : "el_truth_classification", &t_el_truthClassification);

        if (config()->globalConfig()->truthMCTC()) {
            setBranch(chain, branches, isLegacy() ? "el_truthIsPrompt" : "el_truth_isPrompt", &t_el_truthIsPrompt);
        }
        if (chain->FindBranch("el_truthSignal") != nullptr) {
            setBranch(chain, branches, "el_truthSignal", &t_el_truthSignal);
        }
        if (chain->FindBranch("el_truthFromBSM") != nullptr) {
            setBranch(chain, branches, "el_truthFromBSM", &t_el_truthFromBSM);
        }
        if (chain->FindBranch("el_truthFromHadron") != nullptr) {
            setBranch(chain, branches, "el_truthFromHadron", &t_el_truthFromHadron);
        }
        if (chain->FindBranch("el_truthFromTau") != nullptr) {
            setBranch(chain, branches, "el_truthFromTau", &t_el_truthFromTau);
        }

        setBranch(chain, branches, sys()->branchName("el_effSF_Isol_" + id + "_" + isol, Systematics::ElectronEffIsolation), &t_el_effSF_Isol);
        setBranch(chain, branches, sys()->branchName("el_effSF_PID_" + id, Systematics::ElectronEffID), &t_el_effSF_PID);
        setBranch(chain, branches, sys()->branchName("el_effSF_Reco", Systematics::ElectronEffReco), &t_el_effSF_Reco);

        if (config()->jobConfig()->chargeFlipMode() == ChargeFlip::Egamma) {
            setBranch(chain, branches, sys()->branchName("el_effSF_Chflip_" + id + "_" + isol, Systematics::ElectronEffChargeFlip), &t_el_effSF_Chflip);
        } else if (config()->jobConfig()->chargeFlipMode() == ChargeFlip::EgammaECIDS) {
            setBranch(chain, branches, sys()->branchName("el_effSF_Chflip_" + id + "_Gradient_ECIDSloose", Systematics::ElectronEffChargeFlip), &t_el_effSF_Chflip);
            setBranch(chain, branches, sys()->branchName("el_effSF_ECIDS_" + id + "_Gradient_ECIDSloose", Systematics::ElectronEffECIDS), &t_el_effSF_ECIDS);
        }
    }
}

void ElectronReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    t_el_type = new std::vector<int>;

    setPreselectionBranch(tree, "el_charge", &t_el_charge);
    setPreselectionBranch(tree, "el_pt", &t_el_pt);
    setPreselectionBranch(tree, "el_eta", &t_el_eta);
    setPreselectionBranch(tree, "el_caloCluster_eta", &t_el_caloCluster_eta);
    setPreselectionBranch(tree, "el_phi", &t_el_phi);
    setPreselectionBranch(tree, "el_type", &t_el_type);
}

} // namespace TNAnalysis
