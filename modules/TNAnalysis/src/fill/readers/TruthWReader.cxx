#include "fill/readers/TruthWReader.h"

#include "common/LorentzChargeVector.h"
#include "common/Units.h"

#include <cstddef>
#include <vector>

namespace TNAnalysis
{

bool TruthWReader::groupAndProcess(double * /* weight */)
{
    _w_hadronic.clear();
    _w_leptonic.clear();
    _w_hadronic_v.clear();
    _w_leptonic_v.clear();

    for (size_t i = 0; i < t_w_m->size(); i++) {
        if (t_w_leptonicallyDecaying->at(i) == 1) {
            _w_leptonic.push_back(i);
        } else {
            _w_hadronic.push_back(i);
        }
    }

    for (const size_t w : _w_hadronic) {
        _w_hadronic_v.push_back(createVector(w));
    }

    for (const size_t w : _w_leptonic) {
        _w_leptonic_v.push_back(createVector(w));
    }

    return true;
}

LorentzChargeVector TruthWReader::createVector(size_t index) const
{
    return {t_w_pt->at(index) * Units::GeV,
            t_w_eta->at(index),
            t_w_phi->at(index),
            t_w_m->at(index) * Units::GeV,
            t_w_charge->at(index),
            index};
}

void TruthWReader::setBranches(TChain *chain,
                               std::vector<TBranch *> *branches)
{
    setBranch(chain, branches, "truthW_m", &t_w_m);
    setBranch(chain, branches, "truthW_pt", &t_w_pt);
    setBranch(chain, branches, "truthW_eta", &t_w_eta);
    setBranch(chain, branches, "truthW_phi", &t_w_phi);
    setBranch(chain, branches, "truthW_charge", &t_w_charge);

    setBranch(chain, branches, "truthW_leptonicallyDecaying", &t_w_leptonicallyDecaying);
}

void TruthWReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    setPreselectionBranch(tree, "truthW_m", &t_w_m);
    setPreselectionBranch(tree, "truthW_pt", &t_w_pt);
    setPreselectionBranch(tree, "truthW_eta", &t_w_eta);
    setPreselectionBranch(tree, "truthW_phi", &t_w_phi);
    setPreselectionBranch(tree, "truthW_charge", &t_w_charge);

    setPreselectionBranch(tree, "truthW_leptonicallyDecaying", &t_w_leptonicallyDecaying);
}

} // namespace TNAnalysis
