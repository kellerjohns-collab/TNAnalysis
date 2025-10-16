#include "fill/readers/TruthBottomReader.h"

#include "common/Constants.h"
#include "common/LorentzChargeVector.h"
#include "common/Units.h"

#include <cstddef>
#include <vector>

namespace TNAnalysis
{

bool TruthBottomReader::process()
{
    _bottoms.clear();
    _bottoms_bar.clear();

    for (size_t i = 0; i < t_truthBottom_charge->size(); i++) {
        if (t_truthBottom_charge->at(i) < 0) {
            _bottoms.push_back(i);
        } else {
            _bottoms_bar.push_back(i);
        }

        _vectors.push_back(createVector(i));
    }

    return true;
}

LorentzChargeVector TruthBottomReader::createVector(size_t index) const
{
    return {t_truthBottom_pt->at(index) * Units::GeV,
            t_truthBottom_eta->at(index),
            t_truthBottom_phi->at(index),
            t_truthBottom_m != nullptr ? t_truthBottom_m->at(index) * Units::GeV : BottomQuarkMass,
            t_truthBottom_charge->at(index),
            index};
}

void TruthBottomReader::setBranches(TChain *chain,
                                    std::vector<TBranch *> *branches)
{
    if (chain->FindBranch("truthBottom_m") != nullptr) {
        setBranch(chain, branches, "truthBottom_m", &t_truthBottom_m);
    }

    setBranch(chain, branches, "truthBottom_pt", &t_truthBottom_pt);
    setBranch(chain, branches, "truthBottom_eta", &t_truthBottom_eta);
    setBranch(chain, branches, "truthBottom_phi", &t_truthBottom_phi);
    setBranch(chain, branches, "truthBottom_charge", &t_truthBottom_charge);
}

void TruthBottomReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    setPreselectionBranch(tree, "truthBottom_m", &t_truthBottom_m);
    setPreselectionBranch(tree, "truthBottom_pt", &t_truthBottom_pt);
    setPreselectionBranch(tree, "truthBottom_eta", &t_truthBottom_eta);
    setPreselectionBranch(tree, "truthBottom_phi", &t_truthBottom_phi);
    setPreselectionBranch(tree, "truthBottom_charge", &t_truthBottom_charge);
}

} // namespace TNAnalysis
