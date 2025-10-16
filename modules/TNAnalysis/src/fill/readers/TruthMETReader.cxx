#include "fill/readers/TruthMETReader.h"

#include "common/LorentzChargeVector.h"
#include "common/Units.h"

#include <cstddef>
#include <vector>

namespace TNAnalysis
{

bool TruthMETReader::process()
{
    _vector = createVector(0);

    return true;
}

LorentzChargeVector TruthMETReader::createVector(size_t index) const
{
    return {t_met->at(index) * Units::GeV,
            0,
            t_metPhi->at(index),
            0,
            0,
            index};
}

void TruthMETReader::setBranches(TChain *chain,
                                 std::vector<TBranch *> *branches)
{
    setBranch(chain, branches, "truthMet", &t_met);
    setBranch(chain, branches, "truthMet_phi", &t_metPhi);
}

void TruthMETReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    setPreselectionBranch(tree, "truthMet", &t_met);
    setPreselectionBranch(tree, "truthMet_phi", &t_metPhi);
}

} // namespace TNAnalysis
