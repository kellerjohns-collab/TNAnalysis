#include "tools/EventShapeVariables.h"

#include "common/LorentzChargeVector.h"

#include <TVectorD.h> // NOLINT(misc-include-cleaner)
#include <TVectorDfwd.h>

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <numbers>
#include <utility>
#include <vector>

namespace TNAnalysis
{

/// constructor from XYZ coordinates
EventShapeVariables::EventShapeVariables(std::vector<XYZVector> inputVectors)
    : _inputVectors(std::move(inputVectors))
{
}

/// constructor from LorentzChargeVector
EventShapeVariables::EventShapeVariables(const std::vector<LorentzChargeVector> &inputVectors)
{
    _inputVectors.reserve(inputVectors.size());
    for (const LorentzChargeVector &v : inputVectors) {
        _inputVectors.emplace_back(v.x(), v.y(), v.z());
    }
}

/// the return value is 1 for spherical events and 0 for events linear in r-phi. This function
/// needs the number of steps to determine how fine the granularity of the algorithm in phi
/// should be
double EventShapeVariables::isotropy(const uint32_t &numberOfSteps) const
{
    const double deltaPhi{2 * std::numbers::pi / numberOfSteps};
    double phi{};
    double eIn{-1.};
    double eOut{-1.};
    for (uint32_t i{}; i < numberOfSteps; ++i) {
        phi += deltaPhi;
        double sum{};
        for (const XYZVector &v : _inputVectors) {
            // sum over inner product of unit vectors and momenta
            sum += std::abs((std::cos(phi) * v.x()) + (std::sin(phi) * v.y()));
        }
        if (eOut < 0. || sum < eOut) {
            eOut = sum;
        }
        if (eIn < 0. || sum > eIn) {
            eIn = sum;
        }
    }
    return (eIn - eOut) / eIn;
}

/// the return value is 1 for spherical and 0 linear events in r-phi. This function needs the
/// number of steps to determine how fine the granularity of the algorithm in phi should be
double EventShapeVariables::circularity(const uint32_t &numberOfSteps) const
{
    const double deltaPhi{2 * std::numbers::pi / numberOfSteps};
    double circularity{-1.};
    double phi{};
    double area{};
    for (const XYZVector &v : _inputVectors) {
        area += std::sqrt((v.x() * v.x()) + (v.y() * v.y()));
    }
    for (uint32_t i{}; i < numberOfSteps; ++i) {
        phi += deltaPhi;
        double sum{};
        for (const XYZVector &v : _inputVectors) {
            sum += std::abs((std::cos(phi) * v.x()) + (std::sin(phi) * v.y()));
        }
        const double tmp = std::numbers::pi / 2 * sum / area;
        if (circularity < 0 || tmp < circularity) {
            circularity = tmp;
        }
    }
    return circularity;
}

/// helper function to fill the 3 dimensional momentum tensor from the inputVectors where needed
TensorMatrix EventShapeVariables::compMomentumTensor(double r) const
{
    TensorMatrix momentumTensor(3);
    momentumTensor.Zero();
    if (_inputVectors.size() < 2) {
        return momentumTensor;
    }

    // fill momentumTensor from inputVectors
    double norm{1.};
    for (const XYZVector &v : _inputVectors) {
        const double p2 = v.Dot(v);
        // if r == 2 -> pR = p2
        // if r != 2 -> pR = p2^(0.5 * r)
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        norm += (r == 2.) ? p2 : std::pow(p2, 0.5 * r);
        // if r == 2 -> pRminus2 = 1
        // if r != 2 -> pRminus2 = p2^(0.5 * r-1)
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double pRminus2 = (r == 2.) ? 1. : std::pow(p2, (0.5 * r) - 1.);
        momentumTensor(0, 0) += pRminus2 * v.x() * v.x();
        momentumTensor(0, 1) += pRminus2 * v.x() * v.y();
        momentumTensor(0, 2) += pRminus2 * v.x() * v.z();
        momentumTensor(1, 0) += pRminus2 * v.y() * v.x();
        momentumTensor(1, 1) += pRminus2 * v.y() * v.y();
        momentumTensor(1, 2) += pRminus2 * v.y() * v.z();
        momentumTensor(2, 0) += pRminus2 * v.z() * v.x();
        momentumTensor(2, 1) += pRminus2 * v.z() * v.y();
        momentumTensor(2, 2) += pRminus2 * v.z() * v.z();
    }

    // return momentumTensor normalized to determinant 1
    return (1. / norm) * momentumTensor;
}

/// helper function to fill the 3 dimensional vector of eigen-values;
/// the largest (smallest) eigen-value is stored at index position 0 (2)
TVectorD EventShapeVariables::compEigenValues(double r) const
{
    TVectorD eigenValues(3);
    const TensorMatrix tensor = compMomentumTensor(r);
    if (tensor.IsSymmetric()) {
        if (tensor.NonZeros() != 0) {
            tensor.EigenVectors(eigenValues);
        }
    }
    return eigenValues;
}

/// 1.5*(q1+q2) where 0<=q1<=q2<=q3 are the eigenvalues of the momentum tensor sum{p_j[a]*p_j[b]}/sum{p_j**2}
/// normalized to 1. Return values are 1 for spherical, 3/4 for plane and 0 for linear events
double EventShapeVariables::sphericity(double r) const
{
    TVectorD eigenValues = compEigenValues(r);
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    return 1.5 * (eigenValues(1) + eigenValues(2));
}

/// 1.5*q1 where 0<=q1<=q2<=q3 are the eigenvalues of the momentum tensor sum{p_j[a]*p_j[b]}/sum{p_j**2}
/// normalized to 1. Return values are 0.5 for spherical and 0 for plane and linear events
double EventShapeVariables::aplanarity(double r) const
{
    TVectorD eigenValues = compEigenValues(r);
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    return 1.5 * eigenValues(2);
}

/// 3.*(q1*q2+q1*q3+q2*q3) where 0<=q1<=q2<=q3 are the eigenvalues of the momentum tensor sum{p_j[a]*p_j[b]}/sum{p_j**2}
/// normalized to 1. Return value is between 0 and 1
/// and measures the 3-jet structure of the event (C vanishes for a "perfect" 2-jet event)
double EventShapeVariables::C(double r) const
{
    TVectorD eigenValues = compEigenValues(r);
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    return 3. * (eigenValues(0) * eigenValues(1) + eigenValues(0) * eigenValues(2) + eigenValues(1) * eigenValues(2));
}

/// 27.*(q1*q2*q3) where 0<=q1<=q2<=q3 are the eigenvalues of the momemtum tensor sum{p_j[a]*p_j[b]}/sum{p_j**2}
/// normalized to 1. Return value is between 0 and 1
/// and measures the 4-jet structure of the event (D vanishes for a planar event)
double EventShapeVariables::D(double r) const
{
    TVectorD eigenValues = compEigenValues(r);
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    return 27. * eigenValues(0) * eigenValues(1) * eigenValues(2);
}

} // namespace TNAnalysis
