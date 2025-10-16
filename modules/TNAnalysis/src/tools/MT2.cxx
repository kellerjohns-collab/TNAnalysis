#include "tools/MT2.h"

#include "common/LorentzChargeVector.h"

#include "Mt2/lester_mt2_bisect.h"

#include <vector>

namespace TNAnalysis
{

double MT2::compute(const LorentzChargeVector &visA,
                    const LorentzChargeVector &visB,
                    const LorentzChargeVector &MET,
                    double mA,
                    double mB)
{
    asymm_mt2_lester_bisect::disableCopyrightMessage();
    return asymm_mt2_lester_bisect::get_mT2(visA.M(), visA.Px(), visA.Py(), visB.M(), visB.Px(), visB.Py(), MET.Px(), MET.Py(), mA, mB);
}

double MT2::compute(const std::vector<LorentzChargeVector> &visA,
                    const std::vector<LorentzChargeVector> &visB,
                    const LorentzChargeVector &MET,
                    double mA,
                    double mB)
{
    LorentzChargeVector sumVisA(0., 0., 0., 0., 0.);
    LorentzChargeVector sumVisB(0., 0., 0., 0., 0.);
    for (const LorentzChargeVector &v : visA) {
        sumVisA += v;
    }
    for (const LorentzChargeVector &v : visB) {
        sumVisB += v;
    }

    return compute(sumVisA, sumVisB, MET, mA, mB);
}

} // namespace TNAnalysis
