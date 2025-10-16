#include "tools/ReclusteredHadronicMass.h"

#include "common/LorentzChargeVector.h"

#include <fastjet/ClusterSequence.hh>

#include <cstddef>
#include <tuple>
#include <utility>
#include <vector>

namespace
{
constexpr double c_initialR{3.0}; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
constexpr double c_Rup{0.3};      // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
constexpr double c_Rdown{0.5};    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
} // namespace

ReclusteredHadronicMass::ReclusteredHadronicMass()
{
    fastjet::ClusterSequence::set_fastjet_banner_stream(nullptr);
}

std::tuple<double, LorentzChargeVector, std::vector<size_t>, double>
ReclusteredHadronicMass::applyReclustering(const std::vector<LorentzChargeVector> &jets,
                                           double candidateMass) const
{
    // Select initial jets for reclustering
    const std::vector<fastjet::PseudoJet> initialJets = selectInitialJets(jets);

    // Initial reclustering of the signal jets with a radius of R0 = 3.0
    const fastjet::JetDefinition jetDefinition(fastjet::antikt_algorithm, c_initialR);
    // NOLINTNEXTLINE(clang-analyzer-optin.cplusplus.VirtualCall)
    const fastjet::ClusterSequence clusterSequence(initialJets, jetDefinition);
    const std::vector<fastjet::PseudoJet> candidates = fastjet::sorted_by_pt(clusterSequence.inclusive_jets());

    // Final candidates with reclustering decision
    std::vector<std::pair<bool, fastjet::PseudoJet>> selectedJets;
    std::vector<std::pair<bool, fastjet::PseudoJet>> badJets;

    for (const fastjet::PseudoJet &candidate : candidates) {
        std::pair<bool, fastjet::PseudoJet> clusteredJet = recursiveRecluster(candidateMass, candidate, c_initialR, 0);

        if (std::get<0>(clusteredJet)) {
            selectedJets.push_back(std::move(clusteredJet));
        } else {
            badJets.push_back(std::move(clusteredJet));
        }
    }

    // Return the reclustered jet mass
    // diff, mass, R
    std::vector<std::tuple<double, double, double>> massInfo;

    double maxDR{};

    // Select the candiate that has mass closer to the top mass
    if (!selectedJets.empty()) {
        for (const std::pair<bool, fastjet::PseudoJet> &clusteredJet : selectedJets) {
            massInfo.emplace_back(
                std::abs(std::get<1>(clusteredJet).m() - candidateMass),
                std::get<1>(clusteredJet).m(),
                std::get<1>(clusteredJet).associated_cluster_sequence()->jet_def().R());
        }

        std::ranges::sort(massInfo);

        const std::tuple<double, double, double> &m = massInfo.front();
        for (const std::pair<bool, fastjet::PseudoJet> &clusteredJet : selectedJets) {
            if (std::get<1>(clusteredJet).m() == std::get<1>(m)) {
                auto v = LorentzChargeVector(
                    std::get<1>(clusteredJet).pt(),
                    std::get<1>(clusteredJet).eta(),
                    std::get<1>(clusteredJet).phi(),
                    std::get<1>(clusteredJet).m(),
                    0.);

                std::vector<fastjet::PseudoJet> constituents = std::get<1>(clusteredJet).constituents();
                std::vector<size_t> constituentIndices;
                constituentIndices.reserve(constituents.size());
                for (const fastjet::PseudoJet &constituent : constituents) {
                    constituentIndices.push_back(constituent.user_index());
                }
                for (size_t i{}; i < constituents.size() - 1; i++) {
                    for (size_t j{i + 1}; j < constituents.size(); j++) {
                        const double dR = constituents.at(i).delta_R(constituents.at(j));
                        if (dR > maxDR) {
                            maxDR = dR;
                        }
                    }
                }

                return std::make_tuple(std::get<2>(m), v, constituentIndices, maxDR);
            }
        }
    }

    return std::make_tuple(0, LorentzChargeVector(0., 0., 0., 0., 0.), std::vector<size_t>(), -1);
}

std::vector<fastjet::PseudoJet> ReclusteredHadronicMass::selectInitialJets(const std::vector<LorentzChargeVector> &jets)
{
    // Select initial jets for reclustering
    std::vector<fastjet::PseudoJet> initialJets;
    for (size_t i{}; i < jets.size(); i++) {
        const LorentzChargeVector &jet = jets.at(i);

        fastjet::PseudoJet smallJet(jet.Px(), jet.Py(), jet.Pz(), jet.E());
        smallJet.set_user_index(static_cast<int>(i));
        initialJets.push_back(smallJet);
    }
    return initialJets;
}

// This is the central part of the algorithm.
std::pair<bool, fastjet::PseudoJet> ReclusteredHadronicMass::recursiveRecluster(double candidateMass,
                                                                                const fastjet::PseudoJet &candidate,
                                                                                double currentRadius,
                                                                                size_t step) const
{
    // Calculate pT-dependent radius R(pT) = 2*M/pt
    const double RpT = radius(candidate.pt(), candidateMass);

    // Discard the candidate if R(pT) > R0 + Rup
    if (RpT > currentRadius + c_Rup) {
        return std::make_pair(false, candidate);
    }

    // if not, recluster again
    if (RpT < currentRadius - c_Rdown) {
        // do not iterate too long
        if (step >= 10) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return std::make_pair(false, candidate);
        }

        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double newR = _limitShrink ? std::max(RpT + c_Rdown, currentRadius * 0.5) : RpT + c_Rdown;

        const fastjet::JetDefinition jetDefinition(fastjet::antikt_algorithm, newR);
        // NOLINTNEXTLINE(clang-analyzer-optin.cplusplus.VirtualCall)
        auto clusterSequence = std::make_unique<fastjet::ClusterSequence>(candidate.constituents(), jetDefinition);

        std::vector<fastjet::PseudoJet> reclusteredJets;
        reclusteredJets = fastjet::sorted_by_pt(clusterSequence->inclusive_jets());
        if (reclusteredJets.empty()) {
            return std::make_pair(false, candidate);
        }

        fastjet::ClusterSequence *cachedSequence = clusterSequence.release();
        cachedSequence->delete_self_when_unused();

        const fastjet::PseudoJet &newCandidate = reclusteredJets.front();
        return recursiveRecluster(candidateMass, newCandidate, newR, step + 1);
    }

    // Select the candidate
    return std::make_pair(true, candidate);
}
