#ifndef TN_EVENTSHAPEVARIABLES_H_
#define TN_EVENTSHAPEVARIABLES_H_

/**
   \class   EventShapeVariables EventShapeVariables.h "PhysicsTools/CandUtils/interface/EventShapeVariables.h"
   \brief   Class for the calculation of several event shape variables
   Class for the calculation of several event shape variables. Isotropy, sphericity,
   aplanarity and circularity are supported. The class supports vectors of 3d vectors
   and edm::Views of reco::Candidates as input. The 3d vectors can be given in
   cartesian, cylindrical or polar coordinates. It exploits the ROOT::TMatrixDSym
   for the calculation of the sphericity and aplanarity.
   See http://cepa.fnal.gov/psm/simulation/mcgen/lund/pythia_manual/pythia6.3/pythia6301/node213.html
   for an explanation of sphericity, aplanarity and the quantities C and D.
   Author: Sebastian Naumann-Emme, University of Hamburg
           Roger Wolf, University of Hamburg
           Christian Veelken, UC Davis
*/

#include "common/LorentzChargeVector.h"

#include <Math/SMatrix.h>
#include <Math/Vector3Dfwd.h>
#include <TMatrixDSymfwd.h>
#include <TVectorDfwd.h>

#include <cstdint>
#include <vector>

namespace TNAnalysis
{

using XYZVector = ROOT::Math::XYZVector;
using TensorMatrix = TMatrixDSym;

class EventShapeVariables
{

public:
    /// constructor from XYZ coordinates
    explicit EventShapeVariables(std::vector<XYZVector> inputVectors);
    /// constructor from LorentzChargeVector
    explicit EventShapeVariables(const std::vector<LorentzChargeVector> &inputVectors);

    /// the return value is 1 for spherical events and 0 for events linear in r-phi. This function
    /// needs the number of steps to determine how fine the granularity of the algorithm in phi
    /// should be
    [[nodiscard]] double isotropy(const uint32_t &numberOfSteps = 1000) const; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    /// the return value is 1 for spherical and 0 linear events in r-phi. This function needs the
    /// number of steps to determine how fine the granularity of the algorithm in phi should be
    [[nodiscard]] double circularity(const uint32_t &numberOfSteps = 1000) const; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    /// 1.5*(q1+q2) where 0<=q1<=q2<=q3 are the eigenvalues of the momemtum tensor
    /// sum{p_j[a]*p_j[b]}/sum{p_j**2} normalized to 1. Return values are 1 for spherical, 3/4 for
    /// plane and 0 for linear events
    [[nodiscard]] double sphericity(double r = 2.) const; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    /// 1.5*q1 where 0<=q1<=q2<=q3 are the eigenvalues of the momemtum tensor
    /// sum{p_j[a]*p_j[b]}/sum{p_j**2} normalized to 1. Return values are 0.5 for spherical and 0
    /// for plane and linear events
    [[nodiscard]] double aplanarity(double r = 2.) const; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    /// 3.*(q1*q2+q1*q3+q2*q3) where 0<=q1<=q2<=q3 are the eigenvalues of the momemtum tensor
    /// sum{p_j[a]*p_j[b]}/sum{p_j**2} normalized to 1. Return value is between 0 and 1
    /// and measures the 3-jet structure of the event (C vanishes for a "perfect" 2-jet event)
    [[nodiscard]] double C(double r = 2.) const; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    /// 27.*(q1*q2*q3) where 0<=q1<=q2<=q3 are the eigenvalues of the momemtum tensor
    /// sum{p_j[a]*p_j[b]}/sum{p_j**2} normalized to 1. Return value is between 0 and 1
    /// and measures the 4-jet structure of the event (D vanishes for a planar event)
    [[nodiscard]] double D(double r = 2.) const; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

private:
    /// helper function to fill the 3 dimensional momentum tensor from the inputVectors where
    /// needed
    [[nodiscard]] TensorMatrix compMomentumTensor(double r = 2.) const; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    [[nodiscard]] TVectorD compEigenValues(double r = 2.) const;        // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    /// cashing of input vectors
    std::vector<XYZVector> _inputVectors;
};

} // namespace TNAnalysis

#endif // TN_EVENTSHAPEVARIABLES_H_
