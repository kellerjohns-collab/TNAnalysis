#ifndef TN_LEPTONREADERBASE_
#define TN_LEPTONREADERBASE_

#include "common/LorentzChargeVector.h"
#include "common/enums/Particles.h"

#include <cstddef>
#include <vector>

namespace TNAnalysis
{

class LeptonReaderBase
{
protected:
    std::vector<size_t> _tight;
    std::vector<IFF::Type> _tight_fakes;
    std::vector<LorentzChargeVector> _tight_v;

    std::vector<size_t> _loose;
    std::vector<IFF::Type> _loose_fakes;

    std::vector<size_t> _strictlyLoose;
    std::vector<LorentzChargeVector> _strictlyLoose_v;
};

} // namespace TNAnalysis

#endif // TN_LEPTONREADERBASE_
