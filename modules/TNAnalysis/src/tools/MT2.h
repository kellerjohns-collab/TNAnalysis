#ifndef TN_MT2_
#define TN_MT2_

#include "common/LorentzChargeVector.h"

#include <vector>

namespace TNAnalysis::MT2
{

double compute(const std::vector<LorentzChargeVector> &visA,
               const std::vector<LorentzChargeVector> &visB,
               const LorentzChargeVector &MET,
               double mA,
               double mB);

double compute(const LorentzChargeVector &visA,
               const LorentzChargeVector &visB,
               const LorentzChargeVector &MET,
               double mA,
               double mB);

} // namespace TNAnalysis::MT2

#endif // TN_MT2_
