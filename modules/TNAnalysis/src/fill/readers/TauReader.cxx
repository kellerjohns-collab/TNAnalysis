#include "fill/readers/TauReader.h"
#include "fill/readers/LeptonReader.h"

#include "common/LorentzChargeVector.h"
#include "common/Units.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "common/enums/Systematics.h"
#include "common/enums/WorkingPoints.h"
#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"

#include <cstddef>
#include <string>
#include <vector>

namespace TNAnalysis
{

TauReader::TauReader(ConfigManager *config,
                     SampleInfoManager *sampleInfo,
                     SystematicsManager *systematics)
    : LeptonReader(config, sampleInfo, systematics)
{
}

TauReader::~TauReader()
{
    delete t_tau_type;
}

size_t TauReader::groupAndCount(bool onlyTrueLeptons)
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
        t_tau_type->clear();
    }

    if (sampleInfo()->isLite()) {
        for (size_t k = 0; k < t_tau_type->size(); k++) {
            if (t_tau_type->at(k) == Selection::Tight) {
                _tight.push_back(k);
            } else if (t_tau_type->at(k) == Selection::StrictlyLoose) {
                _strictlyLoose.push_back(k);
            } else {
                continue;
            }

            _loose.push_back(k);
        }

        return _loose.size();
    }

    for (size_t k = 0; k < t_tau_pt->size(); k++) {
        if (preselection() && !sampleInfo()->isLite()) {
            t_tau_type->push_back(Selection::Unknown);
        }

        if (!t_tau_selected->at(k)) {
            continue;
        }

        if (t_tau_idLoose != nullptr) {
            if (t_tau_idLoose->at(k) != 1) {
                continue;
            }
        }

        bool isFake = false;
        if (onlyTrueLeptons && sampleInfo()->isMC() && truthMode != Truth::AllMC) {
            isFake = !isPrompt(k);
            if (isFake && truthMode != Truth::FakeOnly) {
                continue;
            }
        }

        if (t_tau_pt->at(k) * Units::GeV < config()->globalConfig()->tauPtMin()) {
            continue;
        }

        _loose.push_back(k);
        if (isFake) {
            _loose_fakes.push_back(particleType(k));
        }

        if (t_tau_idTight->at(k) == 1) {
            _tight.push_back(k);
            if (preselection() && !sampleInfo()->isLite()) {
                t_tau_type->back() = Selection::Tight;
            } else if (isFake) {
                _tight_fakes.push_back(particleType(k));
            }
        } else {
            _strictlyLoose.push_back(k);
            if (preselection() && !sampleInfo()->isLite()) {
                t_tau_type->back() = Selection::StrictlyLoose;
            }
        }
    }

    return _loose.size();
}

double TauReader::process(Selection::Type selection)
{
    if (selection == Selection::StrictlyLoose) {
        _strictlyLoose_v.clear();

        double weight = 1.0;
        for (const size_t j : _strictlyLoose) {
            const LorentzChargeVector v = createVector(j);
            _strictlyLoose_v.push_back(v);

            if (sampleInfo()->isMC() && !sampleInfo()->isLite()) {
                weight *= t_tau_effSF_Reco->at(j);
                if (t_tau_effSF_ID_loose != nullptr) {
                    weight *= t_tau_effSF_ID_loose->at(j);
                }
            }

            // TODO(tau-fakes): Apply tau FF weights here
        }
        return weight;
    }

    _tight_v.clear();

    double weight = 1.0;
    for (const size_t j : _tight) {
        const LorentzChargeVector v = createVector(j);
        _tight_v.push_back(v);

        if (sampleInfo()->isMC() && !sampleInfo()->isLite()) {
            weight *= t_tau_effSF_Reco->at(j);
            weight *= t_tau_effSF_ID_tight->at(j);
        }
    }

    return weight;
}

IFF::Type TauReader::particleType([[maybe_unused]] size_t index) const
{
    // TODO(tau-fakes): Implement tau particle type here
    return IFF::Type::Unknown;
}

bool TauReader::isPrompt([[maybe_unused]] size_t index) const
{
    // TODO(tau-fakes): Implement tau promptness here
    return true;
}

LorentzChargeVector TauReader::createVector(size_t index) const
{
    return {t_tau_pt->at(index) * Units::GeV,
            t_tau_eta->at(index),
            t_tau_phi->at(index),
            0.0, // In accordance with Tau CP, tau mass should be 0
            t_tau_charge->at(index),
            index};
}

std::string TauReader::selectionSuffix()
{
    switch (config()->globalConfig()->ORSelection()) {
    case ORSelection::NoTaus:
        throw LogicError("Invalid ORSelection mode with taus enabled", ConfigError::ORSelectionMisconfiguration);
    case ORSelection::Taus:
        return "";
    case ORSelection::BaselineTaus:
        return "_anti";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

void TauReader::setBranches(TChain *chain,
                            std::vector<TBranch *> *branches)
{
    const std::string id_loose = TauID::string(config()->globalConfig()->tauIdLoose());
    const std::string id_tight = TauID::string(config()->globalConfig()->tauIdTight());

    setBranch(chain, branches, "tau_charge", &t_tau_charge);
    setBranch(chain, branches, sys()->branchName("tau_pt", Systematics::TauPt, sampleInfo()->isLite()), &t_tau_pt);
    setBranch(chain, branches, "tau_eta", &t_tau_eta);
    setBranch(chain, branches, "tau_phi", &t_tau_phi);

    if (sampleInfo()->isLite()) {
        setBranch(chain, branches, "tau_type", &t_tau_type);
    } else {
        setBranch(chain, branches, sys()->branchName("tau_selected" + selectionSuffix(), Systematics::TauSelected), &t_tau_selected);
        if (config()->globalConfig()->tauIdLoose() != TauID::Baseline) {
            setBranch(chain, branches, sys()->branchName("tau_is" + id_loose, Systematics::TauID), &t_tau_idLoose);
        }
        setBranch(chain, branches, sys()->branchName("tau_is" + id_tight, Systematics::TauID), &t_tau_idTight);
    }

    if (sampleInfo()->isMC() && !sampleInfo()->isLite()) {
        setBranch(chain, branches, sys()->branchName("tau_effSF_Reco", Systematics::TauEffReco), &t_tau_effSF_Reco);
        if (config()->globalConfig()->tauIdLoose() != TauID::Baseline) {
            setBranch(chain, branches, sys()->branchName("tau_effSF_ID_" + id_loose, Systematics::TauEffID), &t_tau_effSF_ID_loose);
        }
        setBranch(chain, branches, sys()->branchName("tau_effSF_ID_" + id_tight, Systematics::TauEffID), &t_tau_effSF_ID_tight);
    }
}

void TauReader::setPreselectionBranches([[maybe_unused]] TTree *tree)
{
}

} // namespace TNAnalysis
