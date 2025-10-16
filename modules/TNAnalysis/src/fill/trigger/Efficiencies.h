/*
  Copyright (C) 2002-2019 CERN for the benefit of the ATLAS collaboration
*/

#ifndef TRIGGER_EFFICIENCIES_H_
#define TRIGGER_EFFICIENCIES_H_

#include <utility>

namespace TNAnalysis::Trigger
{

class Efficiencies
{
public:
    Efficiencies() = default;
    explicit Efficiencies(double e) : m_effs(e, e) {}
    explicit Efficiencies(double vd, double vm) : m_effs(vd, vm) {}
    Efficiencies(const Efficiencies &) = default;
    Efficiencies(Efficiencies &&) = default;
    Efficiencies &operator=(const Efficiencies &) = default;
    Efficiencies &operator=(Efficiencies &&) = default;
    ~Efficiencies() = default;
    double &data() { return m_effs.first; }
    double &mc() { return m_effs.second; }
    [[nodiscard]] double data() const { return m_effs.first; }
    [[nodiscard]] double mc() const { return m_effs.second; }
    Efficiencies operator~() const { return Efficiencies(1.F - m_effs.first, 1.F - m_effs.second); }
    Efficiencies operator+(const Efficiencies &rhs) const { return Efficiencies(m_effs.first + rhs.m_effs.first, m_effs.second + rhs.m_effs.second); }
    Efficiencies operator-(const Efficiencies &rhs) const { return Efficiencies(m_effs.first - rhs.m_effs.first, m_effs.second - rhs.m_effs.second); }
    Efficiencies operator*(const Efficiencies &rhs) const { return Efficiencies(m_effs.first * rhs.m_effs.first, m_effs.second * rhs.m_effs.second); }
    Efficiencies &operator+=(const Efficiencies &rhs)
    {
        m_effs.first += rhs.m_effs.first;
        m_effs.second += rhs.m_effs.second;
        return *this;
    }
    Efficiencies &operator*=(const Efficiencies &rhs)
    {
        m_effs.first *= rhs.m_effs.first;
        m_effs.second *= rhs.m_effs.second;
        return *this;
    }

private:
    std::pair<double, double> m_effs;
};

} // namespace TNAnalysis::Trigger

#endif
