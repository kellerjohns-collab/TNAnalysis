#ifndef TN_LORENTZCHARGEVECTOR_
#define TN_LORENTZCHARGEVECTOR_

#include <Math/GenVector/LorentzVector.h>
#include <Math/GenVector/PtEtaPhiM4D.h>

#include <cstddef>

using BaseCoordinateSystem = ROOT::Math::PtEtaPhiM4D<double>;
using BaseLorentzVector = ROOT::Math::LorentzVector<BaseCoordinateSystem>;

class LorentzChargeVector : public BaseLorentzVector
{
public:
    LorentzChargeVector(double pt,
                        double eta,
                        double phi,
                        double m,
                        double charge)
        : BaseLorentzVector(pt, eta, phi, m),
          _charge(charge) {}

    LorentzChargeVector(double pt,
                        double eta,
                        double phi,
                        double m,
                        double charge,
                        size_t reference)
        : BaseLorentzVector(pt, eta, phi, m),
          _charge(charge),
          _reference(reference) {}

    LorentzChargeVector(const BaseLorentzVector &vec,
                        double charge)
        : LorentzChargeVector(vec.Pt(), vec.Eta(), vec.Phi(), vec.M(), charge) {}

    LorentzChargeVector(const LorentzChargeVector &v)
        : LorentzChargeVector(v.Pt(), v.Eta(), v.Phi(), v.M(), v.charge(), v.reference()) {}

    ~LorentzChargeVector() = default;

    [[nodiscard]] double charge() const { return _charge; }
    [[nodiscard]] double Charge() const { return _charge; }
    void setCharge(double charge) { _charge = charge; }

    [[nodiscard]] size_t reference() const { return _reference; }
    void setReference(size_t reference) { _reference = reference; }

    LorentzChargeVector &operator=(const LorentzChargeVector &v)
    {
        BaseLorentzVector::operator= <BaseCoordinateSystem>(v);

        _charge = v._charge;
        _reference = v._reference;

        return *this;
    }

    LorentzChargeVector operator+(const LorentzChargeVector &q) const
    {
        return {BaseLorentzVector::operator+(q), _charge + q.charge()};
    }

    LorentzChargeVector &operator+=(const LorentzChargeVector &q)
    {
        BaseLorentzVector::operator+=(q);
        _charge += q.charge();
        return *this;
    }

    LorentzChargeVector operator-(const LorentzChargeVector &q) const
    {
        return {BaseLorentzVector::operator-(q), _charge - q.charge()};
    }

    LorentzChargeVector &operator-=(const LorentzChargeVector &q)
    {
        BaseLorentzVector::operator-=(q);
        _charge -= q.charge();
        return *this;
    }

    LorentzChargeVector operator-() const
    {
        return {BaseLorentzVector::operator-(), -_charge};
    }

    bool operator==(const LorentzChargeVector &q) const
    {
        return (Vect() == q.Vect() && T() == q.T() && charge() == q.charge());
    }

    bool operator!=(const LorentzChargeVector &q) const
    {
        return (Vect() != q.Vect() || T() != q.T() || charge() != q.charge());
    }

    // Sort by Pt
    static bool compareByPt(const LorentzChargeVector &a,
                            const LorentzChargeVector &b)
    {
        return a.Pt() > b.Pt();
    }

private:
    double _charge{};
    size_t _reference{};
};

#endif // TN_LORENTZCHARGEVECTOR_
