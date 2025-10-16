#include "fill/readers/TruthElectronReader.h"
#include "fill/readers/TruthParticleReader.h"

#include "common/Constants.h"
#include "common/Helpers.h"
#include "common/LorentzChargeVector.h"
#include "common/Units.h"
#include "common/enums/Particles.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"
#include "fill/readers/TruthJetReader.h"

#include <Math/GenVector/VectorUtil.h>

#include <cstddef>
#include <cstdlib>
#include <utility>
#include <vector>

namespace TNAnalysis
{

TruthElectronReader::TruthElectronReader(TruthJetReader *truthJetReader,
                                         ConfigManager *config,
                                         SampleInfoManager *sampleInfo,
                                         SystematicsManager *systematics)
    : TruthParticleReader(config, sampleInfo, systematics, ElectronMass),
      _truthJetReader(truthJetReader) {}

size_t TruthElectronReader::process()
{
    using ROOT::Math::VectorUtil::DeltaR;

    _selected.clear();
    _selected_v.clear();

    if (preselection() && !sampleInfo()->isLite()) {
        t_tp_selected->clear();
    }

    if (sampleInfo()->isLite()) {
        for (size_t k = 0; k < t_tp_selected->size(); k++) {
            if (t_tp_selected->at(k)) {
                _selected.push_back(k);
                _selected_v.push_back(createVector(k));
            }
        }
    } else {
        for (size_t k = 0; k < t_tp_pt->size(); k++) {
            if (preselection() && !sampleInfo()->isLite()) {
                t_tp_selected->push_back(false);
            }

            if (!isPrompt(k)) {
                continue;
            }

            if (t_tp_pt->at(k) * Units::GeV < config()->globalConfig()->electronPtMin()) {
                continue;
            }

            LorentzChargeVector v = createVector(k);
            if (config()->globalConfig()->enableTruthOverlapRemoval()) {
                bool overlap{};
                const std::vector<LorentzChargeVector> allJets = join(_truthJetReader->vectorsLight(), _truthJetReader->vectorsB());
                for (const LorentzChargeVector &jet : allJets) {
                    if (std::abs(DeltaR(v, jet)) < 0.4) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        overlap = true;
                        break;
                    }
                }
                if (overlap) {
                    continue;
                }
            }

            if (t_tp_selected != nullptr) {
                t_tp_selected->back() = true;
            }
            _selected.push_back(k);
            _selected_v.push_back(std::move(v));
        }
    }

    return _selected.size();
}

bool TruthElectronReader::isPrompt(size_t index) const
{
    if (config()->globalConfig()->truthMCTC()) {
        return t_el_truthIsPrompt->at(index) == 1;
    }

    const auto type = static_cast<IFF::Type>(t_el_truthClassification->at(index));
    return type == IFF::Type::IsoElectron
           || type == IFF::Type::ChargeFlipIsoElectron;
}

void TruthElectronReader::setBranches(TChain *chain,
                                      std::vector<TBranch *> *branches)
{
    setBranch(chain, branches, "truthEl_charge", &t_tp_charge);
    setBranch(chain, branches, "truthEl_pt", &t_tp_pt);
    setBranch(chain, branches, "truthEl_eta", &t_tp_eta);
    setBranch(chain, branches, "truthEl_phi", &t_tp_phi);

    if (sampleInfo()->isLite()) {
        setBranch(chain, branches, "truthEl_selected", &t_tp_selected);
    } else {
        setBranch(chain, branches, "truthEl_truthClassification", &t_el_truthClassification);
        if (config()->globalConfig()->truthMCTC()) {
            setBranch(chain, branches, "truthEl_truthIsPrompt", &t_el_truthIsPrompt);
        }
        if (chain->FindBranch("truthEl_truthFromBSM") != nullptr) {
            setBranch(chain, branches, "truthEl_truthFromBSM", &t_el_truthFromBSM);
        }
        if (chain->FindBranch("truthEl_truthFromHadron") != nullptr) {
            setBranch(chain, branches, "truthEl_truthFromHadron", &t_el_truthFromHadron);
        }
        if (chain->FindBranch("truthEl_truthFromTau") != nullptr) {
            setBranch(chain, branches, "truthEl_truthFromTau", &t_el_truthFromTau);
        }
    }
}

void TruthElectronReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    t_tp_selected = new std::vector<bool>;

    setPreselectionBranch(tree, "truthEl_charge", &t_tp_charge);
    setPreselectionBranch(tree, "truthEl_pt", &t_tp_pt);
    setPreselectionBranch(tree, "truthEl_eta", &t_tp_eta);
    setPreselectionBranch(tree, "truthEl_phi", &t_tp_phi);
    setPreselectionBranch(tree, "truthEl_selected", &t_tp_selected);
}

} // namespace TNAnalysis
