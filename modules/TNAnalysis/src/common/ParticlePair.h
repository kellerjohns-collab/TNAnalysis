#ifndef TN_PARTICLEPAIR_
#define TN_PARTICLEPAIR_

#include "common/LorentzChargeVector.h"

#include <Math/GenVector/VectorUtil.h>

#include <cstdlib>

namespace TNAnalysis
{

struct ParticlePair {
    ParticlePair(const LorentzChargeVector &v1,
                 const LorentzChargeVector &v2)
        : M((v1 + v2).M()),
          Ht(v1.Pt() + v2.Pt()),
          Pt((v1 + v2).Pt()),
          DeltaR(std::abs(ROOT::Math::VectorUtil::DeltaR(v1, v2)))
    {
    }

    double M;
    double Ht;
    double Pt;
    double DeltaR;

    // Sort by M
    static bool compareByM(const ParticlePair &a,
                           const ParticlePair &b)
    {
        return a.M > b.M;
    }

    // Sort by Ht
    static bool compareByHt(const ParticlePair &a,
                            const ParticlePair &b)
    {
        return a.Ht > b.Ht;
    }

    // Sort by Pt
    static bool compareByPt(const ParticlePair &a,
                            const ParticlePair &b)
    {
        return a.Pt > b.Pt;
    }
};

} // namespace TNAnalysis

#endif // TN_PARTICLEPAIR_
