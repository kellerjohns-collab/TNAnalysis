#ifndef TN_RECLUSTEREDHADRONICMASS_
#define TN_RECLUSTEREDHADRONICMASS_

#include "common/LorentzChargeVector.h"

#include <cstddef>
#include <tuple>
#include <utility>
#include <vector>

namespace fastjet
{
class PseudoJet;
}

class ReclusteredHadronicMass
{

public:
    ReclusteredHadronicMass();

    [[nodiscard]] std::tuple<double, LorentzChargeVector, std::vector<size_t>, double>
    applyReclustering(const std::vector<LorentzChargeVector> &jets,
                      double candidateMass) const;

private:
    [[nodiscard]] std::pair<bool, fastjet::PseudoJet> recursiveRecluster(double candidateMass,
                                                                         const fastjet::PseudoJet &candidate,
                                                                         double currentRadius,
                                                                         size_t step) const;
    static std::vector<fastjet::PseudoJet> selectInitialJets(const std::vector<LorentzChargeVector> &jets);
    static double radius(double pT,
                         double mass)
    {
        return (2. * mass) / pT; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    bool _limitShrink{true};
};

#endif // TN_RECLUSTEREDHADRONICMASS_
