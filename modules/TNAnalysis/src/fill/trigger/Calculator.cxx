/*
  Copyright (C) 2002-2019 CERN for the benefit of the ATLAS collaboration
*/

#include "fill/trigger/Calculator.h"

#include "fill/trigger/Efficiencies.h"
#include "fill/trigger/HelperTypes.h"
#include "fill/trigger/ImportData.h"
#include "fill/trigger/ScaleFactorTool.h"
#include "fill/trigger/Trigger.h"

#include "common/enums/Particles.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "common/errors/TriggerError.h"

#include <gsl/util>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

using std::placeholders::_1; // NOLINT(bugprone-reserved-identifier)
using std::placeholders::_2; // NOLINT(bugprone-reserved-identifier)
using std::placeholders::_3; // NOLINT(bugprone-reserved-identifier)
using std::placeholders::_4; // NOLINT(bugprone-reserved-identifier)

namespace
{
constexpr int M_5 = 5;
constexpr int M_6 = 6;
constexpr int M_9 = 9;
} // namespace

namespace TNAnalysis::Trigger
{

Calculator::Calculator(ScaleFactorTool *tool, unsigned nPeriodsToReserve)
    : m_tool(tool)
{
    m_periods.reserve(nPeriodsToReserve);
}

bool Calculator::addPeriod(ImportData *data, const std::pair<uint32_t, uint32_t> &boundaries, const std::string &combination)
{
    bool success = true;
    const auto triggers = data->parseTriggerString(combination, &success);
    if (!success || triggers.empty()) {
        throw RuntimeError("", TriggerError::CombinationError);
    }

    /// Choose the appropriate function to compute efficiencies for this particular trigger combination
    Helper helper(triggers);
    if (helper.duplicates()) {
        throw RuntimeError(combination, TriggerError::CombinationDuplicateError);
    }

    success = helper.findAndBindFunction();
    if (!helper.m_formula) {
        throw RuntimeError("missing formula for " + combination, InternalError::NotSupported);
    }

    if (success) {
        m_periods.emplace_back(boundaries, std::move(helper.m_formula));
    } else {
        throw RuntimeError(combination, InternalError::NotSupported);
    }

    return true;
}

const Calculator::Period *Calculator::getPeriod(uint32_t runNumber) const
{
    const auto period = std::ranges::find_if(m_periods,
                                             [=](const Period &p) { return runNumber >= p.m_boundaries.first && runNumber <= p.m_boundaries.second; });
    if (period == m_periods.end()) {
        std::cerr << "No trigger combination has been specified for run " << runNumber << '\n';
        throw RuntimeError(std::to_string(runNumber), TriggerError::UnknownRunPeriodError);
    }
    return &*period;
}

bool Calculator::compute(const LeptonList &leptons, uint32_t runNumber, Efficiencies *efficiencies)
{
    const auto *period = getPeriod(runNumber);
    if (period == nullptr) {
        std::cerr << "Invalid period for run number " << runNumber << '\n';
        throw RuntimeError(std::to_string(runNumber), TriggerError::UnknownRunPeriodError);
        return false;
    }
    m_cachedEfficiencies.clear();

    if (!period->m_formula) {
        throw RuntimeError("Unknown formula", InternalError::NotSupported);
    }

    return period->m_formula(this, leptons, runNumber, efficiencies);
}

Efficiencies Calculator::getCachedTriggerLegEfficiencies(const Lepton &lepton, uint32_t /* runNumber */, size_t leg, bool *success)
{
    const auto insertion = m_cachedEfficiencies.emplace(std::make_pair(&lepton, leg), Efficiencies());
    Efficiencies &efficiencies = insertion.first->second;
    if (insertion.second) {
        bool cpSuccess = false;
        switch (lepton.first) {
        case Particle::Electron:
        case Particle::Muon:
        case Particle::Tau:
        case Particle::Photon:
            cpSuccess = m_tool->getTriggerLegEfficiencies(lepton, leg, &efficiencies);
            break;
        case Particle::Other:
            throw RuntimeError("", InternalError::UndefinedBehaviour);
        }
        if (!cpSuccess) {
            efficiencies.data() = -1;
            efficiencies.mc() = -1;
            *success = false;
        }
    }
    if (efficiencies.mc() == -1) {
        *success = false;
    }
    return efficiencies;
}

///
/// One single-lepton trigger
///
template <typename Trig1L>
bool Calculator::globalEfficiency(const LeptonList &leptons, uint32_t runNumber, const Trig1L trig, Efficiencies *globalEfficiencies)
    requires(Trig1L::is1L())
{

    if (!trig) {
        *globalEfficiencies = Efficiencies(0.);
        return true;
    }
    *globalEfficiencies = Efficiencies(1.);
    bool success = true;
    for (const auto &lepton : leptons) {
        if (trig.irrelevantFor(lepton.first) || !aboveThreshold(lepton, trig())) {
            continue;
        }
        const auto efficiencies = getCachedTriggerLegEfficiencies(lepton, runNumber, trig(), &success);
        *globalEfficiencies *= ~efficiencies;
    }
    *globalEfficiencies = ~(*globalEfficiencies);
    return success;
}

///
/// Two single-lepton triggers, two object types
///
template <typename Trig1L_obj1, typename Trig1L_obj2>
bool Calculator::globalEfficiency(const LeptonList &leptons, uint32_t runNumber, const Trig1L_obj1 trig1, const Trig1L_obj2 trig2, Efficiencies *globalEfficiencies)
    requires(Trig1L_obj1::is1L()
             && Trig1L_obj2::is1L()
             && Trig1L_obj1::object() != Trig1L_obj2::object())
{

    if (!trig1) {
        return globalEfficiency(leptons, runNumber, trig2, globalEfficiencies);
    }
    if (!trig2) {
        return globalEfficiency(leptons, runNumber, trig1, globalEfficiencies);
    }
    *globalEfficiencies = Efficiencies(1.);
    bool success = true;
    for (const auto &lepton : leptons) {
        size_t leg{};
        if (trig1.relevantFor(lepton.first)) {
            leg = trig1();
        } else if (trig2.relevantFor(lepton.first)) {
            leg = trig2();
        } else {
            continue;
        }
        if (!aboveThreshold(lepton, leg)) {
            continue;
        }
        const auto efficiencies = getCachedTriggerLegEfficiencies(lepton, runNumber, leg, &success);
        *globalEfficiencies *= ~efficiencies;
    }
    *globalEfficiencies = ~(*globalEfficiencies);
    return success;
}

///
/// Several single-lepton triggers, one object type
///
template <typename Trig1L>
bool Calculator::globalEfficiency(const LeptonList &leptons, uint32_t runNumber, const std::set<Trig1L> &trigs, Efficiencies *globalEfficiencies)
    requires(Trig1L::is1L())
{

    if (trigs.size() == 1) {
        return globalEfficiency(leptons, runNumber, *trigs.cbegin(), globalEfficiencies);
    }
    if (trigs.empty()) {
        *globalEfficiencies = Efficiencies(0.);
        return true;
    }
    *globalEfficiencies = Efficiencies(1.);
    bool success = true;
    for (const auto &lepton : leptons) {
        if (Trig1L::irrelevantFor(lepton.first)) {
            continue;
        }
        const size_t loosestLeg = getLoosestLegAboveThreshold(lepton, trigs);
        if (loosestLeg && success) {
            const auto efficiencies = getCachedTriggerLegEfficiencies(lepton, runNumber, loosestLeg, &success);
            *globalEfficiencies *= ~efficiencies;
        }
    }
    *globalEfficiencies = ~(*globalEfficiencies);
    return success;
}

///
/// Several single-lepton triggers, two object types
///
template <typename Trig1L_obj1, typename Trig1L_obj2>
bool Calculator::globalEfficiency(const LeptonList &leptons,
                                  uint32_t runNumber,
                                  const std::set<Trig1L_obj1> &trigs1,
                                  const std::set<Trig1L_obj2> &trigs2,
                                  Efficiencies *globalEfficiencies)
    requires(Trig1L_obj1::is1L()
             && Trig1L_obj2::is1L()
             && Trig1L_obj1::object() != Trig1L_obj2::object())
{

    if (trigs1.size() == 1 && trigs2.size() == 1) {
        return globalEfficiency(leptons, runNumber, *trigs1.cbegin(), *trigs2.cbegin(), globalEfficiencies);
    }
    if (trigs1.empty()) {
        return globalEfficiency(leptons, runNumber, trigs2, globalEfficiencies);
    }
    if (trigs2.empty()) {
        return globalEfficiency(leptons, runNumber, trigs1, globalEfficiencies);
    }
    *globalEfficiencies = Efficiencies(1.);
    bool success = true;
    for (const auto &lepton : leptons) {
        size_t loosestLeg{};
        if (Trig1L_obj1::relevantFor(lepton.first)) {
            loosestLeg = getLoosestLegAboveThreshold(lepton, trigs1);
        } else if (Trig1L_obj2::relevantFor(lepton.first)) {
            loosestLeg = getLoosestLegAboveThreshold(lepton, trigs2);
        } else {
            continue;
        }
        if (loosestLeg != 0 && success) {
            const auto efficiencies = getCachedTriggerLegEfficiencies(lepton, runNumber, loosestLeg, &success);
            *globalEfficiencies *= ~efficiencies;
        }
    }
    *globalEfficiencies = ~(*globalEfficiencies);
    return success;
}

///
/// One mixed-flavour dilepton trigger
///
template <typename Trig2Lmix>
bool Calculator::globalEfficiency(const LeptonList &leptons, uint32_t runNumber, const Trig2Lmix trig, Efficiencies *globalEfficiencies)
    requires(Trig2Lmix::is2Lmix())
{

    std::array<Efficiencies, 2> efficiencies;
    const bool success = globalEfficiency(leptons, runNumber, trig.side1(), efficiencies.data())
                         && globalEfficiency(leptons, runNumber, trig.side2(), &efficiencies[1]);
    if (success) {
        *globalEfficiencies = efficiencies[0] * efficiencies[1];
    } else {
        *globalEfficiencies = Efficiencies(0.);
    }
    return success;
}

///
/// One symmetric dilepton trigger
///
template <typename Trig2Lsym>
bool Calculator::globalEfficiency(const LeptonList &leptons, uint32_t runNumber, const Trig2Lsym trig, Efficiencies *globalEfficiencies)
    requires(Trig2Lsym::is2Lsym())
{

    *globalEfficiencies = Efficiencies(0.);
    if (!trig) {
        return true;
    }
    Efficiencies singleInefficiencies(1.);
    bool success = true;
    for (const auto &lepton : leptons) {
        if (trig.irrelevantFor(lepton.first) || !aboveThreshold(lepton, trig())) {
            continue;
        }
        const auto efficiencies = getCachedTriggerLegEfficiencies(lepton, runNumber, trig(), &success);
        *globalEfficiencies = ~efficiencies * (*globalEfficiencies) + efficiencies * ~singleInefficiencies;
        singleInefficiencies *= ~efficiencies;
    }
    return success;
}

///
/// One asymmetric dilepton trigger
///
template <typename Trig2Lasym>
bool Calculator::globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2Lasym trig, Efficiencies *globalEfficiencies)
    requires(Trig2Lasym::is2Lasym())
{

    if (trig.symmetric()) {
        return globalEfficiency(leptons, runNumber, trig.to_symmetric(), globalEfficiencies);
    }
    *globalEfficiencies = Efficiencies(0.);
    if (!trig) {
        return true;
    }
    std::array<Efficiencies, 2> singleInefficiencies = {Efficiencies(1.), Efficiencies(1.)};
    Efficiencies twoSingleInefficiencies(1.);
    bool success = true;
    for (const auto &lepton : leptons) {
        if (trig.irrelevantFor(lepton.first)) {
            continue;
        }
        std::array<Efficiencies, 2> efficiencies = {Efficiencies(0.), Efficiencies(0.)};
        int loosest = 0;
        if (aboveThreshold(lepton, trig(0))) {
            efficiencies[0] = getCachedTriggerLegEfficiencies(lepton, runNumber, trig(0), &success);
            if (aboveThreshold(lepton, trig(1))) {
                efficiencies[1] = getCachedTriggerLegEfficiencies(lepton, runNumber, trig(1), &success);
                loosest = m_tool->getLoosestLeg(lepton, trig(0), trig(1)) == trig(1);
            }
        } else if (aboveThreshold(lepton, trig(1))) {
            efficiencies[1] = getCachedTriggerLegEfficiencies(lepton, runNumber, trig(1), &success);
            loosest = 1;
        } else {
            continue;
        }
        const int tightest = 1 - loosest;
        *globalEfficiencies = ~gsl::at(efficiencies, loosest) * (*globalEfficiencies)
                              + (gsl::at(efficiencies, loosest) - gsl::at(efficiencies, tightest)) * ~gsl::at(singleInefficiencies, tightest)
                              + gsl::at(efficiencies, tightest) * ~twoSingleInefficiencies;
        twoSingleInefficiencies *= ~gsl::at(efficiencies, loosest);
        for (int i = 0; i < 2; ++i) {
            gsl::at(singleInefficiencies, i) *= ~gsl::at(efficiencies, i);
        }
    }
    return success;
}

///
/// One mixed-flavour dilepton trigger + single-lepton triggers
///
template <typename Trig2Lmix, typename Trig1L_obj1, typename Trig1L_obj2>
bool Calculator::globalEfficiency(const LeptonList &leptons,
                                  uint32_t runNumber,
                                  Trig2Lmix trig2Lmix,
                                  const std::set<Trig1L_obj1> &trigs1L1,
                                  const std::set<Trig1L_obj2> &trigs1L2,
                                  Efficiencies *globalEfficiencies)
    requires(Trig2Lmix::is2Lmix()
             && Trig1L_obj1::is1L() && Trig2Lmix::object1() == Trig1L_obj1::object()
             && Trig1L_obj2::is1L() && Trig2Lmix::object2() == Trig1L_obj2::object())
{

    if (!(trigs1L1.size() + trigs1L2.size())) {
        return globalEfficiency(leptons, runNumber, trig2Lmix, globalEfficiencies);
    }
    if (trig2Lmix.hiddenBy(trigs1L1) || trig2Lmix.hiddenBy(trigs1L2)) {
        return globalEfficiency(leptons, runNumber, trigs1L1, trigs1L2, globalEfficiencies);
    }
    std::array<Efficiencies, 4> efficiencies;
    const bool success = globalEfficiency(leptons, runNumber, trigs1L1, efficiencies.data())
                         && globalEfficiency(leptons, runNumber, trigs1L2, &efficiencies[1])
                         && globalEfficiency(leptons, runNumber, trig2Lmix.addTo(trigs1L1), &efficiencies[2])
                         && globalEfficiency(leptons, runNumber, trig2Lmix.addTo(trigs1L2), &efficiencies[3]);
    if (success) {
        *globalEfficiencies = Efficiencies(1.) - ~efficiencies[0] * ~efficiencies[1]
                              + (efficiencies[2] - efficiencies[0]) * (efficiencies[3] - efficiencies[1]);
    } else {
        *globalEfficiencies = Efficiencies(0.);
    }
    return success;
}

///
/// One dilepton trigger + one single-lepton trigger
///
template <typename Trig2L, typename Trig1L>
inline bool Calculator::globalEfficiency(const LeptonList &leptons,
                                         uint32_t runNumber,
                                         Trig2L trig2L,
                                         Trig1L trig1L,
                                         Efficiencies *globalEfficiencies)
    requires(Trig2L::is2Lnomix()
             && Trig1L::is1L()
             && Trig2L::object() == Trig1L::object())
{

    return globalEfficiency(leptons, runNumber, trig2L, std::set<Trig1L>{trig1L}, globalEfficiencies);
}

///
/// One symmetric dilepton trigger + several single-lepton triggers
///
template <typename Trig2Lsym, typename Trig1L>
bool Calculator::globalEfficiency(const LeptonList &leptons,
                                  uint32_t runNumber,
                                  Trig2Lsym trig2L,
                                  const std::set<Trig1L> &trigs1L,
                                  Efficiencies *globalEfficiencies)
    requires(Trig2Lsym::is2Lsym()
             && Trig1L::is1L()
             && Trig1L::object() == Trig2Lsym::object())
{

    if (trigs1L.empty()) {
        return globalEfficiency(leptons, runNumber, trig2L, globalEfficiencies);
    }
    if (!trig2L || trig2L.hiddenBy(trigs1L)) {
        return globalEfficiency(leptons, runNumber, trigs1L, globalEfficiencies);
    }
    *globalEfficiencies = Efficiencies(0.);
    Efficiencies twoSingleInefficiencies(1.);
    bool success = true;
    for (const auto &lepton : leptons) {
        if (trig2L.irrelevantFor(lepton.first)) {
            continue;
        }
        Efficiencies efficiencies1L(0.);
        Efficiencies efficiencies2L(0.);
        const Efficiencies *loosestLegEfficiency{};
        const size_t loosest1lepLeg = getLoosestLegAboveThreshold(lepton, trigs1L);
        if (loosest1lepLeg) {
            efficiencies1L = getCachedTriggerLegEfficiencies(lepton, runNumber, loosest1lepLeg, &success);
            if (aboveThreshold(lepton, trig2L())) {
                efficiencies2L = getCachedTriggerLegEfficiencies(lepton, runNumber, trig2L(), &success);
                loosestLegEfficiency = (m_tool->getLoosestLeg(lepton, trig2L(), loosest1lepLeg) == trig2L()) ? &efficiencies2L : &efficiencies1L;
            } else {
                loosestLegEfficiency = &efficiencies1L;
            }
        } else if (aboveThreshold(lepton, trig2L())) {
            efficiencies2L = getCachedTriggerLegEfficiencies(lepton, runNumber, trig2L(), &success);
            loosestLegEfficiency = &efficiencies2L;
        } else {
            continue;
        }
        *globalEfficiencies = ~(*loosestLegEfficiency) * (*globalEfficiencies) + efficiencies1L;
        if (loosestLegEfficiency == &efficiencies2L) {
            *globalEfficiencies += ~twoSingleInefficiencies * (efficiencies2L - efficiencies1L);
        }
        twoSingleInefficiencies *= ~(*loosestLegEfficiency);
    }
    return success;
}

///
/// One asymmetric dilepton trigger + several single-lepton triggers
///
template <typename Trig2Lasym, typename Trig1L>
bool Calculator::globalEfficiency(const LeptonList &leptons,
                                  uint32_t runNumber,
                                  Trig2Lasym trig2L,
                                  const std::set<Trig1L> &trigs1L,
                                  Efficiencies *globalEfficiencies)
    requires(Trig2Lasym::is2Lasym()
             && Trig1L::is1L()
             && Trig1L::object() == Trig2Lasym::object())
{

    if (trig2L.symmetric()) {
        return globalEfficiency(leptons, runNumber, trig2L.to_symmetric(), trigs1L, globalEfficiencies);
    }
    if (trigs1L.empty()) {
        return globalEfficiency(leptons, runNumber, trig2L, globalEfficiencies);
    }
    if (!trig2L || trig2L.hiddenBy(trigs1L)) {
        return globalEfficiency(leptons, runNumber, trigs1L, globalEfficiencies);
    }
    *globalEfficiencies = Efficiencies(0.);
    std::array<Efficiencies, 2> twoSingleInefficiencies = {Efficiencies(1.), Efficiencies(1.)};
    Efficiencies threeSingleInefficiencies(1.);
    bool success = true;
    for (const auto &lepton : leptons) {
        if (trig2L.irrelevantFor(lepton.first)) {
            continue;
        }
        std::set<size_t> validLegs;
        for (const size_t leg : trig2L.legs) {
            if (aboveThreshold(lepton, leg)) {
                validLegs.insert(leg);
            }
        }
        Efficiencies efficiencies1L(0.);
        const size_t loosest1lepLeg = getLoosestLegAboveThreshold(lepton, trigs1L);
        if (loosest1lepLeg) {
            efficiencies1L = getCachedTriggerLegEfficiencies(lepton, runNumber, loosest1lepLeg, &success);
            validLegs.insert(loosest1lepLeg);
        }
        if (validLegs.empty()) {
            continue;
        }
        const auto looseLegs = m_tool->getTwoLoosestLegs(lepton, validLegs);
        const auto efficienciesLoose = (looseLegs.first == loosest1lepLeg) ? efficiencies1L : getCachedTriggerLegEfficiencies(lepton, runNumber, looseLegs.first, &success);
        Efficiencies efficienciesMedium(0.);
        if (validLegs.size() >= 2) {
            efficienciesMedium = (looseLegs.second == loosest1lepLeg) ? efficiencies1L : getCachedTriggerLegEfficiencies(lepton, runNumber, looseLegs.second, &success);
        }
        *globalEfficiencies = ~efficienciesLoose * (*globalEfficiencies) + efficiencies1L;
        if (loosest1lepLeg != looseLegs.first) {
            *globalEfficiencies += (efficienciesLoose - efficienciesMedium) * ~gsl::at(twoSingleInefficiencies, looseLegs.first == trig2L.legs[0]);
            if (loosest1lepLeg != looseLegs.second) {
                *globalEfficiencies += (efficienciesMedium - efficiencies1L) * ~threeSingleInefficiencies;
            }
        }
        threeSingleInefficiencies *= ~efficienciesLoose;
        twoSingleInefficiencies[0] *= (looseLegs.first != trig2L.legs[1]) ? ~efficienciesLoose : ~efficienciesMedium; /// S1 v S3
        twoSingleInefficiencies[1] *= (looseLegs.first != trig2L.legs[0]) ? ~efficienciesLoose : ~efficienciesMedium; /// S2 v S3
    }
    return success;
}

///
/// Two symmetric dilepton triggers + several single-lepton triggers
///
template <typename Trig2Lsym, typename Trig1L>
bool Calculator::globalEfficiency(const LeptonList &leptons,
                                  uint32_t runNumber,
                                  Trig2Lsym trig2L1,
                                  Trig2Lsym trig2L2,
                                  const std::set<Trig1L> &trigs1L,
                                  Efficiencies *globalEfficiencies)
    requires(Trig2Lsym::is2Lsym()
             && Trig1L::is1L()
             && Trig1L::object() == Trig2Lsym::object())
{

    if (!trig2L1 || trig2L1 == trig2L2 || trig2L1.hiddenBy(trigs1L)) {
        return globalEfficiency(leptons, runNumber, trig2L2, trigs1L, globalEfficiencies);
    }
    if (!trig2L2 || trig2L2.hiddenBy(trigs1L)) {
        return globalEfficiency(leptons, runNumber, trig2L1, trigs1L, globalEfficiencies);
    }
    *globalEfficiencies = Efficiencies(0.);
    Efficiencies singleInefficiencies(1.);
    std::array<Efficiencies, 2> efficiencies2Lsym = {Efficiencies(0.), Efficiencies(0.)};

    bool success = true;
    for (const auto &lepton : leptons) {
        if (trig2L1.irrelevantFor(lepton.first)) {
            continue;
        }
        std::set<size_t> validLegs;
        std::map<size_t, Efficiencies> efficiencies{{0, Efficiencies(0.)}};
        const size_t loosest1lepLeg = getLoosestLegAboveThreshold(lepton, trigs1L);
        for (const size_t leg : {loosest1lepLeg, trig2L1(), trig2L2()}) {
            if (leg && aboveThreshold(lepton, leg)) {
                validLegs.insert(leg);
                efficiencies.emplace(leg, getCachedTriggerLegEfficiencies(lepton, runNumber, leg, &success));
            } else {
                efficiencies.emplace(leg, Efficiencies(0.));
            }
        }
        if (validLegs.empty()) {
            continue;
        }
        const auto looseLegs = m_tool->getTwoLoosestLegs(lepton, validLegs);
        const size_t lambda13 = (looseLegs.first != trig2L2()) ? looseLegs.first : looseLegs.second;
        const size_t lambda23 = (looseLegs.first != trig2L1()) ? looseLegs.first : looseLegs.second;
        *globalEfficiencies = *globalEfficiencies * ~efficiencies.at(looseLegs.first) + efficiencies[loosest1lepLeg];
        if (looseLegs.first == trig2L1()) {
            *globalEfficiencies += efficiencies2Lsym[1] * (efficiencies.at(trig2L1()) - efficiencies.at(looseLegs.second));
        }
        if (looseLegs.first == trig2L2()) {
            *globalEfficiencies += efficiencies2Lsym[0] * (efficiencies.at(trig2L2()) - efficiencies.at(looseLegs.second));
        }
        if (looseLegs.first != loosest1lepLeg) {
            *globalEfficiencies += ~singleInefficiencies * (efficiencies.at(looseLegs.second) - efficiencies[loosest1lepLeg]);
        }
        efficiencies2Lsym[0] = ~efficiencies.at(looseLegs.first) * efficiencies2Lsym[0] + efficiencies.at(lambda23);
        efficiencies2Lsym[1] = ~efficiencies.at(looseLegs.first) * efficiencies2Lsym[1] + efficiencies.at(lambda13);
        if (looseLegs.first == trig2L1()) {
            efficiencies2Lsym[0] += (efficiencies.at(trig2L1()) - efficiencies.at(lambda23)) * ~singleInefficiencies;
        }
        if (looseLegs.first == trig2L2()) {
            efficiencies2Lsym[1] += (efficiencies.at(trig2L2()) - efficiencies.at(lambda13)) * ~singleInefficiencies;
        }
        singleInefficiencies *= ~efficiencies.at(looseLegs.first);
    }
    return success;
}

///
/// Two dilepton triggers (one asym., one sym.) + several single-lepton triggers
///
template <typename Trig2Lasym, typename Trig2Lsym, typename Trig1L>
bool Calculator::globalEfficiency(const LeptonList &leptons,
                                  uint32_t runNumber,
                                  Trig2Lasym trig2Lasym,
                                  Trig2Lsym trig2Lsym,
                                  const std::set<Trig1L> &trigs1L,
                                  Efficiencies *globalEfficiencies)
    requires(Trig2Lasym::is2Lasym()
             && Trig2Lsym::is2Lsym() && Trig2Lsym::object() == Trig2Lasym::object()
             && Trig1L::is1L() && Trig1L::object() == Trig2Lasym::object())
{

    if (!trig2Lasym || trig2Lasym.hiddenBy(trigs1L)) {
        return globalEfficiency(leptons, runNumber, trig2Lsym, trigs1L, globalEfficiencies);
    }
    if (!trig2Lsym || trig2Lsym.hiddenBy(trigs1L)) {
        return globalEfficiency(leptons, runNumber, trig2Lasym, trigs1L, globalEfficiencies);
    }
    if (trig2Lasym(0) == trig2Lsym() || trig2Lasym(1) == trig2Lsym()) {
        throw RuntimeError("Two 2L triggers", InternalError::NotImplemented);
    }
    if (trig2Lasym.symmetric()) {
        return globalEfficiency(leptons, runNumber, trig2Lasym.to_symmetric(), trig2Lsym, trigs1L, globalEfficiencies);
    }
    *globalEfficiencies = Efficiencies(0.);
    std::array<Efficiencies, 3> singleInefficiencies = {Efficiencies(1.), Efficiencies(1.), Efficiencies(1.)};
    Efficiencies efficiencies2Lasym{0.};
    std::array<Efficiencies, 3> efficiencies2Lsym = {Efficiencies(0.), Efficiencies(0.), Efficiencies(0.)};

    bool success = true;
    for (const auto &lepton : leptons) {
        if (trig2Lasym.irrelevantFor(lepton.first)) {
            continue;
        }
        std::set<size_t> validLegs;
        std::map<size_t, Efficiencies> efficiencies{{0, Efficiencies(0.)}};
        const size_t loosest1lepLeg = getLoosestLegAboveThreshold(lepton, trigs1L);
        for (const size_t leg : {trig2Lasym(0), trig2Lasym(1), trig2Lsym(), loosest1lepLeg}) {
            if (leg && aboveThreshold(lepton, leg)) {
                validLegs.insert(leg);
                efficiencies.emplace(leg, getCachedTriggerLegEfficiencies(lepton, runNumber, leg, &success));
            } else {
                efficiencies.emplace(leg, Efficiencies(0.));
            }
        }
        if (validLegs.empty()) {
            continue;
        }

        const auto sortedLegs = m_tool->getSortedLegs(lepton, validLegs);
        if (!success) {
            return false;
        }
        const size_t loosestLeg = sortedLegs[0];
        const size_t secondLoosestLeg = validLegs.size() >= 2 ? sortedLegs[1] : 0;
        const size_t secondTightestLeg = validLegs.size() >= 3 ? sortedLegs[2] : 0;
        const size_t tightestLeg = validLegs.size() >= 4 ? sortedLegs[3] : 0;
        const size_t lambda124 = (loosestLeg != trig2Lasym(1)) ? loosestLeg : secondLoosestLeg;
        const size_t lambda134 = (loosestLeg != trig2Lasym(0)) ? loosestLeg : secondLoosestLeg;
        const size_t lambda234 = (loosestLeg != trig2Lsym()) ? loosestLeg : secondLoosestLeg;
        // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
        const size_t lambda14 = (lambda124 != trig2Lasym(0)) ? lambda124 : (lambda134 != trig2Lasym(1)) ? lambda134
                                                                                                        : secondTightestLeg;
        // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
        const size_t lambda24 = (lambda124 != trig2Lsym()) ? lambda124 : (lambda234 != trig2Lasym(1)) ? lambda234
                                                                                                      : secondTightestLeg;
        // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
        const size_t lambda34 = (lambda134 != trig2Lsym()) ? lambda134 : (lambda234 != trig2Lasym(0)) ? lambda234
                                                                                                      : secondTightestLeg;
        size_t tau13 = 0;
        size_t tau12 = 0;
        size_t tau23 = 0;
        if (loosestLeg == trig2Lsym() || loosestLeg == trig2Lasym(0)) {
            tau12 = (loosestLeg == trig2Lsym()) ? trig2Lasym(0) : trig2Lsym();
        } else if (secondLoosestLeg == trig2Lsym() || secondLoosestLeg == trig2Lasym(0)) {
            tau12 = (secondLoosestLeg == trig2Lsym()) ? trig2Lasym(0) : trig2Lsym();
        } else if (secondTightestLeg == trig2Lsym() || secondTightestLeg == trig2Lasym(0)) {
            tau12 = (secondTightestLeg == trig2Lsym()) ? trig2Lasym(0) : trig2Lsym();
        } else if (tightestLeg == trig2Lsym() || tightestLeg == trig2Lasym(0)) {
            tau12 = (tightestLeg == trig2Lsym()) ? trig2Lasym(0) : trig2Lsym();
        }
        if (loosestLeg == trig2Lsym() || loosestLeg == trig2Lasym(1)) {
            tau13 = (loosestLeg == trig2Lsym()) ? trig2Lasym(1) : trig2Lsym();
        } else if (secondLoosestLeg == trig2Lsym() || secondLoosestLeg == trig2Lasym(1)) {
            tau13 = (secondLoosestLeg == trig2Lsym()) ? trig2Lasym(1) : trig2Lsym();
        } else if (secondTightestLeg == trig2Lsym() || secondTightestLeg == trig2Lasym(1)) {
            tau13 = (secondTightestLeg == trig2Lsym()) ? trig2Lasym(1) : trig2Lsym();
        } else if (tightestLeg == trig2Lsym() || tightestLeg == trig2Lasym(1)) {
            tau13 = (tightestLeg == trig2Lsym()) ? trig2Lasym(1) : trig2Lsym();
        }
        if (loosestLeg == trig2Lasym(0) || loosestLeg == trig2Lasym(1)) {
            tau23 = (loosestLeg == trig2Lasym(0)) ? trig2Lasym(1) : trig2Lasym(0);
        } else if (secondLoosestLeg == trig2Lasym(0) || secondLoosestLeg == trig2Lasym(1)) {
            tau23 = (secondLoosestLeg == trig2Lasym(0)) ? trig2Lasym(1) : trig2Lasym(0);
        } else if (secondTightestLeg == trig2Lasym(0) || secondTightestLeg == trig2Lasym(1)) {
            tau23 = (secondTightestLeg == trig2Lasym(0)) ? trig2Lasym(1) : trig2Lasym(0);
        } else if (tightestLeg == trig2Lasym(0) || tightestLeg == trig2Lasym(1)) {
            tau23 = (tightestLeg == trig2Lasym(0)) ? trig2Lasym(1) : trig2Lasym(0);
        }

        /// can't use tightestLeg==trig2Lsym because it might also be 0
        *globalEfficiencies = *globalEfficiencies * ~efficiencies.at(loosestLeg) + efficiencies[loosest1lepLeg]
                              + (efficiencies.at(tau13) - efficiencies.at(secondTightestLeg)) * ~singleInefficiencies[0]
                              + (efficiencies.at(tau12) - efficiencies.at(secondTightestLeg)) * ~singleInefficiencies[1]
                              + (efficiencies.at(tau23) - efficiencies.at(secondTightestLeg)) * efficiencies2Lsym[2];
        if (loosestLeg == trig2Lsym()) {
            *globalEfficiencies += (efficiencies.at(trig2Lsym()) - efficiencies.at(secondLoosestLeg)) * efficiencies2Lasym;
        } else if (loosestLeg == trig2Lasym(1)) {
            *globalEfficiencies += (efficiencies[trig2Lasym(1)] - efficiencies.at(secondLoosestLeg)) * efficiencies2Lsym[0];
        } else if (loosestLeg == trig2Lasym(0)) {
            *globalEfficiencies += (efficiencies[trig2Lasym(0)] - efficiencies.at(secondLoosestLeg)) * efficiencies2Lsym[1];
        }
        if (secondTightestLeg && tightestLeg == loosest1lepLeg) { /// this works because loosest1lepLeg is 0 if not on plateau...
            *globalEfficiencies += (efficiencies.at(secondTightestLeg) - efficiencies.at(tightestLeg)) * ~singleInefficiencies[2];
        }

        efficiencies2Lasym = ~efficiencies.at(loosestLeg) * efficiencies2Lasym + efficiencies.at(lambda14);
        if (loosestLeg == trig2Lasym(0) || loosestLeg == trig2Lasym(1)) {
            /// note: secondLoosestLeg is valid because the loosest leg is either trig2Lasym(0) or trig2Lasym(1)
            efficiencies2Lasym += (efficiencies.at(loosestLeg) - efficiencies.at(secondLoosestLeg)) * ~gsl::at(singleInefficiencies, loosestLeg == trig2Lasym(0))
                                  + (efficiencies.at(secondLoosestLeg) - efficiencies.at(lambda14)) * ~singleInefficiencies[2];
        }
        efficiencies2Lsym[0] = ~efficiencies.at(lambda124) * efficiencies2Lsym[0] + efficiencies.at(lambda24);
        efficiencies2Lsym[1] = ~efficiencies.at(lambda134) * efficiencies2Lsym[1] + efficiencies.at(lambda34);
        efficiencies2Lsym[2] = ~efficiencies.at(loosestLeg) * efficiencies2Lsym[2] + efficiencies.at(lambda234);
        if (lambda124 == trig2Lsym()) {
            efficiencies2Lsym[0] += (efficiencies.at(trig2Lsym()) - efficiencies.at(lambda24)) * ~singleInefficiencies[0];
        }
        if (lambda134 == trig2Lsym()) {
            efficiencies2Lsym[1] += (efficiencies.at(trig2Lsym()) - efficiencies.at(lambda34)) * ~singleInefficiencies[1];
        }
        if (loosestLeg == trig2Lsym()) {
            efficiencies2Lsym[2] += (efficiencies.at(trig2Lsym()) - efficiencies.at(lambda234)) * ~singleInefficiencies[2];
        }
        singleInefficiencies[0] *= ~efficiencies.at(lambda124);
        singleInefficiencies[1] *= ~efficiencies.at(lambda134);
        singleInefficiencies[2] *= ~efficiencies.at(loosestLeg);
    }
    return success;
}

///
/// One symmetric trilepton trigger
///
template <typename Trig3Lsym>
bool Calculator::globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig3Lsym trig, Efficiencies *globalEfficiencies)
    requires(Trig3Lsym::is3Lsym())
{

    *globalEfficiencies = Efficiencies(0.);
    Efficiencies singleInefficiencies(1.);
    Efficiencies efficiencies2L(0.);
    bool success = true;
    for (const auto &lepton : leptons) {
        if (trig.irrelevantFor(lepton.first) || !aboveThreshold(lepton, trig())) {
            continue;
        }
        const auto efficiencies = getCachedTriggerLegEfficiencies(lepton, runNumber, trig(), &success);
        *globalEfficiencies = ~efficiencies * (*globalEfficiencies) + efficiencies * efficiencies2L;
        efficiencies2L = ~efficiencies * efficiencies2L + efficiencies * ~singleInefficiencies;
        singleInefficiencies *= ~efficiencies;
    }
    return success;
}

///
/// One half-symmetric trilepton trigger
///
template <typename Trig3Lhalfsym>
bool Calculator::globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig3Lhalfsym trig, Efficiencies *globalEfficiencies)
    requires(Trig3Lhalfsym::is3Lhalfsym())
{

    if (trig.symmetric()) {
        return globalEfficiency(leptons, runNumber, trig.to_symmetric(), globalEfficiencies);
    }
    *globalEfficiencies = Efficiencies(0.);
    std::array<Efficiencies, 2> singleInefficiencies = {Efficiencies(1.), Efficiencies(1.)};
    Efficiencies twoSingleInefficiencies{1.};
    Efficiencies efficiencies2Lsym{0.};
    Efficiencies efficiencies2Lasym{0.};
    Efficiencies efficiencies2L2L{0.};
    bool success = true;
    for (const auto &lepton : leptons) {
        if (trig.irrelevantFor(lepton.first)) {
            continue;
        }
        std::array<Efficiencies, 2> efficiencies = {Efficiencies(0.), Efficiencies(0.)};
        const size_t asym = 0;
        const size_t sym = 1;
        size_t loosestLeg{};
        if (aboveThreshold(lepton, trig.asymLeg())) {
            gsl::at(efficiencies, asym) = getCachedTriggerLegEfficiencies(lepton, runNumber, trig.asymLeg(), &success);
            if (aboveThreshold(lepton, trig.symLeg())) {
                gsl::at(efficiencies, sym) = getCachedTriggerLegEfficiencies(lepton, runNumber, trig.symLeg(), &success);
                loosestLeg = m_tool->getLoosestLeg(lepton, trig.asymLeg(), trig.symLeg()) == trig.asymLeg() ? asym : sym;
            } else {
                loosestLeg = asym;
            }
        } else if (aboveThreshold(lepton, trig.symLeg())) {
            gsl::at(efficiencies, sym) = getCachedTriggerLegEfficiencies(lepton, runNumber, trig.symLeg(), &success);
            loosestLeg = sym;
        } else {
            continue;
        }
        const Efficiencies delta = gsl::at(efficiencies, asym) - gsl::at(efficiencies, sym);
        if (loosestLeg == asym) {
            *globalEfficiencies = ~gsl::at(efficiencies, asym) * (*globalEfficiencies) + gsl::at(efficiencies, sym) * efficiencies2L2L + delta * efficiencies2Lsym;
            efficiencies2L2L = ~gsl::at(efficiencies, asym) * efficiencies2L2L + gsl::at(efficiencies, sym) * ~twoSingleInefficiencies + delta * ~gsl::at(singleInefficiencies, sym);
            efficiencies2Lasym = ~gsl::at(efficiencies, asym) * efficiencies2Lasym + gsl::at(efficiencies, sym) * ~twoSingleInefficiencies + delta * ~gsl::at(singleInefficiencies, sym);
        } else {
            *globalEfficiencies = ~gsl::at(efficiencies, sym) * (*globalEfficiencies) + gsl::at(efficiencies, asym) * efficiencies2L2L - delta * efficiencies2Lasym;
            efficiencies2L2L = ~gsl::at(efficiencies, sym) * efficiencies2L2L + gsl::at(efficiencies, sym) * ~twoSingleInefficiencies;
            efficiencies2Lasym = ~gsl::at(efficiencies, sym) * efficiencies2Lasym + gsl::at(efficiencies, asym) * ~twoSingleInefficiencies - delta * ~gsl::at(singleInefficiencies, asym);
        }
        efficiencies2Lsym = ~gsl::at(efficiencies, sym) * efficiencies2Lsym + gsl::at(efficiencies, sym) * ~gsl::at(singleInefficiencies, sym);
        twoSingleInefficiencies *= ~gsl::at(efficiencies, loosestLeg); // NOLINT(bugprone-narrowing-conversions,cppcoreguidelines-narrowing-conversions)
        gsl::at(singleInefficiencies, sym) *= ~gsl::at(efficiencies, sym);
        gsl::at(singleInefficiencies, asym) *= ~gsl::at(efficiencies, asym);
    }
    return success;
}

///
/// One dilepton trigger + one mixed-flavour dilepton trigger
///
template <typename Trig2L, typename Trig2Lmix>
bool Calculator::globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2L trig2L, Trig2Lmix trig2Lmix, Efficiencies *globalEfficiencies)
    requires(Trig2L::is2Lnomix()
             && Trig2Lmix::is2Lmix()
             && (Trig2Lmix::object1() == Trig2L::object() || Trig2Lmix::object2() == Trig2L::object()))
{

    Efficiencies efficiencies1L;
    Efficiencies efficiencies2L;
    Efficiencies efficiencies2Lor1L;
    bool success = globalEfficiency(leptons, runNumber, trig2Lmix.template antiside<Trig2L>(), &efficiencies1L);
    success = success && globalEfficiency(leptons, runNumber, trig2L, &efficiencies2L);
    success = success && globalEfficiency(leptons, runNumber, trig2L, trig2Lmix.template side<Trig2L>(), &efficiencies2Lor1L);
    *globalEfficiencies = efficiencies2L * ~efficiencies1L + efficiencies1L * efficiencies2Lor1L;
    return success;
}

///
/// Combinaisons with 3 dilepton triggers including one mixed-flavour, and one sym./asym. dilepton for each flavour
///
template <typename Trig2L_obj1, typename Trig2L_obj2, typename Trig2Lmix>
bool Calculator::globalEfficiency(const LeptonList &leptons,
                                  uint32_t runNumber,
                                  Trig2L_obj1 trig2L_obj1,
                                  Trig2L_obj2 trig2L_obj2,
                                  Trig2Lmix trig2Lmix,
                                  Efficiencies *globalEfficiencies)
    requires(Trig2Lmix::is2Lmix()
             && Trig2L_obj1::is2Lnomix() && Trig2L_obj1::object() == Trig2Lmix::object1()
             && Trig2L_obj2::is2Lnomix() && Trig2L_obj2::object() == Trig2Lmix::object2())
{
    std::array<Efficiencies, 2> efficiencies2L = {Efficiencies(0.), Efficiencies(0.)};
    std::array<Efficiencies, 2> efficiencies2Lor1L = {Efficiencies(0.), Efficiencies(0.)};
    bool success = true;
    if (trig2L_obj1) {
        success = success && globalEfficiency(leptons, runNumber, trig2L_obj1, efficiencies2L.data());
        if (trig2Lmix) {
            success = success && globalEfficiency(leptons, runNumber, trig2L_obj1, trig2Lmix.template side<Trig2L_obj1>(), efficiencies2Lor1L.data());
        } else {
            efficiencies2Lor1L[0] = efficiencies2L[0];
        }
    } else if (trig2Lmix) {
        success = success && globalEfficiency(leptons, runNumber, trig2Lmix.template side<Trig2L_obj1>(), efficiencies2Lor1L.data());
    }
    if (trig2L_obj2) {
        success = success && globalEfficiency(leptons, runNumber, trig2L_obj2, &efficiencies2L[1]);
        if (trig2Lmix) {
            success = success && globalEfficiency(leptons, runNumber, trig2L_obj2, trig2Lmix.template side<Trig2L_obj2>(), &efficiencies2Lor1L[1]);
        } else {
            efficiencies2Lor1L[1] = efficiencies2L[1];
        }
    } else if (trig2Lmix) {
        success = success && globalEfficiency(leptons, runNumber, trig2Lmix.template side<Trig2L_obj2>(), &efficiencies2Lor1L[1]);
    }
    *globalEfficiencies = efficiencies2L[0] * ~efficiencies2Lor1L[1] + efficiencies2L[1] * ~efficiencies2Lor1L[0] + efficiencies2Lor1L[0] * efficiencies2Lor1L[1];
    return success;
}

///
/// Same combinaisons with 3 dilepton triggers, + single-lepton triggers
///
template <typename Trig2L_obj1, typename Trig2L_obj2, typename Trig2Lmix, typename Trig1L_obj1, typename Trig1L_obj2>
bool Calculator::globalEfficiency(const LeptonList &leptons,
                                  uint32_t runNumber,
                                  Trig2L_obj1 trig2L_obj1,
                                  Trig2L_obj2 trig2L_obj2,
                                  Trig2Lmix trig2Lmix,
                                  const std::set<Trig1L_obj1> &trigs1L_obj1,
                                  const std::set<Trig1L_obj2> &trigs1L_obj2,
                                  Efficiencies *globalEfficiencies)
    requires(Trig2Lmix::is2Lmix()
             && Trig2L_obj1::is2Lnomix() && Trig2L_obj1::object() == Trig2Lmix::object1()
             && Trig2L_obj2::is2Lnomix() && Trig2L_obj2::object() == Trig2Lmix::object2()
             && Trig1L_obj1::is1L() && Trig1L_obj1::object() == Trig2Lmix::object1()
             && Trig1L_obj2::is1L() && Trig1L_obj2::object() == Trig2Lmix::object2())
{
    std::array<Efficiencies, 4> efficiencies;
    bool success = true;
    if (trig2L_obj1) {
        success = success && globalEfficiency(leptons, runNumber, trig2L_obj1, trigs1L_obj1, efficiencies.data());
    } else {
        success = success && globalEfficiency(leptons, runNumber, trigs1L_obj1, efficiencies.data());
    }
    if (trig2L_obj2) {
        success = success && globalEfficiency(leptons, runNumber, trig2L_obj2, trigs1L_obj2, &efficiencies[1]);
    } else {
        success = success && globalEfficiency(leptons, runNumber, trigs1L_obj2, &efficiencies[1]);
    }
    if (trig2Lmix && !trig2Lmix.hiddenBy(trigs1L_obj1)) {
        const auto t = trig2Lmix.addTo(trigs1L_obj1);
        if (trig2L_obj1) {
            success = success && globalEfficiency(leptons, runNumber, trig2L_obj1, t, &efficiencies[2]);
        } else {
            success = success && globalEfficiency(leptons, runNumber, t, &efficiencies[2]);
        }
    } else {
        efficiencies[2] = efficiencies[0];
    }
    if (trig2Lmix && !trig2Lmix.hiddenBy(trigs1L_obj2)) {
        const auto t = trig2Lmix.addTo(trigs1L_obj2);
        if (trig2L_obj2) {
            success = success && globalEfficiency(leptons, runNumber, trig2L_obj2, t, &efficiencies[3]);
        } else {
            success = success && globalEfficiency(leptons, runNumber, t, &efficiencies[3]);
        }
    } else {
        efficiencies[3] = efficiencies[1];
    }
    *globalEfficiencies = Efficiencies(1.) - ~efficiencies[0] * ~efficiencies[1] + (efficiencies[2] - efficiencies[0]) * (efficiencies[3] - efficiencies[1]);
    return success;
}

///
/// Six dilepton triggers (two mixed-flavour, two sym., two asym./sym.) for two object types
///
template <typename Trig2L_obj1,
          typename Trig2Lsym_obj1,
          typename Trig2L_obj2,
          typename Trig2Lsym_obj2,
          typename Trig2Lmix,
          typename Trig1L_obj1,
          typename Trig1L_obj2>
bool Calculator::globalEfficiency(const LeptonList &leptons,
                                  uint32_t runNumber,
                                  Trig2L_obj1 trig2L_obj1,
                                  Trig2Lsym_obj1 trig2Lsym_obj1,
                                  Trig2L_obj2 trig2L_obj2,
                                  Trig2Lsym_obj2 trig2Lsym_obj2,
                                  Trig2Lmix trig2Lmix1,
                                  Trig2Lmix trig2Lmix2,
                                  const std::set<Trig1L_obj1> &trigs1L_obj1,
                                  const std::set<Trig1L_obj2> &trigs1L_obj2,
                                  Efficiencies *globalEfficiencies)
    requires(Trig2Lmix::is2Lmix()
             && Trig2L_obj1::is2Lnomix() && Trig2L_obj1::object() == Trig2Lmix::object1()
             && Trig2L_obj2::is2Lnomix() && Trig2L_obj2::object() == Trig2Lmix::object2()
             && Trig2Lsym_obj1::is2Lsym() && Trig2Lsym_obj1::object() == Trig2Lmix::object1()
             && Trig2Lsym_obj2::is2Lsym() && Trig2Lsym_obj2::object() == Trig2Lmix::object2()
             && Trig1L_obj1::is1L() && Trig1L_obj1::object() == Trig2Lmix::object1()
             && Trig1L_obj2::is1L() && Trig1L_obj2::object() == Trig2Lmix::object2())
{
    const auto singleObjectFactor = [this, leptons, runNumber, trig2Lmix1, trig2Lmix2](auto trig2L, auto trig2Lsym, auto &trigs1L, std::array<Efficiencies, 4>(&efficiencies)) -> bool {
        const auto eval_for = [this, leptons, runNumber, trig2L, trig2Lsym](const auto &trigs1L_extended, Efficiencies *eff) -> bool {
            if (trig2L && trig2Lsym) {
                return this->globalEfficiency(leptons, runNumber, trig2L, trig2Lsym, trigs1L_extended, eff);
            }
            if (trig2L) {
                return this->globalEfficiency(leptons, runNumber, trig2L, trigs1L_extended, eff);
            }
            if (trig2Lsym) {
                return this->globalEfficiency(leptons, runNumber, trig2Lsym, trigs1L_extended, eff);
            }
            return this->globalEfficiency(leptons, runNumber, trigs1L_extended, eff);
        };

        bool success = eval_for(trigs1L, efficiencies.data());
        if (trig2Lmix1) {
            success = success && eval_for(trig2Lmix1.addTo(trigs1L), &efficiencies[1]);
        } else {
            efficiencies[1] = efficiencies[0];
        }
        if (trig2Lmix2) {
            const auto t = trig2Lmix2.addTo(trigs1L);
            success = success && eval_for(t, &efficiencies[2]);
            if (trig2Lmix1) {
                success &&eval_for(trig2Lmix1.addTo(t), &efficiencies[3]);
            } else {
                efficiencies[3] = efficiencies[2];
            }
        } else {
            efficiencies[2] = efficiencies[0];
            efficiencies[3] = efficiencies[1];
        }
        return success;
    };

    std::array<Efficiencies, 4> efficiencies1;
    std::array<Efficiencies, 4> efficiencies2;
    const bool success = singleObjectFactor(trig2L_obj1, trig2Lsym_obj1, trigs1L_obj1, efficiencies1)
                         && singleObjectFactor(trig2L_obj2, trig2Lsym_obj2, trigs1L_obj2, efficiencies2);
    *globalEfficiencies = Efficiencies(1.) - ~efficiencies1[0] * ~efficiencies2[0] + (efficiencies1[1] - efficiencies1[0]) * (efficiencies2[1] - efficiencies2[0])
                          + (efficiencies1[2] - efficiencies1[0]) * (efficiencies2[2] - efficiencies2[0])
                          - (efficiencies1[0] - efficiencies1[1] - efficiencies1[2] + efficiencies1[3]) * (efficiencies2[0] - efficiencies2[1] - efficiencies2[2] + efficiencies2[3]);
    return success;
}

///
/// One mixed-flavour trilepton trigger
///
template <typename Trig3Lmix>
bool Calculator::globalEfficiency(const LeptonList &leptons, uint32_t runNumber, const Trig3Lmix trig, Efficiencies *globalEfficiencies)
    requires(Trig3Lmix::is3Lmix())
{
    std::array<Efficiencies, 2> efficiencies = {Efficiencies(0.), Efficiencies(0.)};
    const bool success = globalEfficiency(leptons, runNumber, trig.template side<Trig3Lmix::object1()>(), efficiencies.data())
                         && globalEfficiency(leptons, runNumber, trig.template side<Trig3Lmix::object2()>(), &efficiencies[1]);
    *globalEfficiencies = efficiencies[0] * efficiencies[1];
    return success;
}

///
/// Two complementary mixed-flavour trilepton triggers
///
template <typename Trig3Lmix1, typename Trig3Lmix2>
bool Calculator::globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig3Lmix1 trig1, Trig3Lmix2 trig2, Efficiencies *globalEfficiencies)
    requires(Trig3Lmix1::is3Lmix()
             && Trig3Lmix2::is3Lmix()
             && Trig3Lmix1::object1() == Trig3Lmix2::object2()
             && Trig3Lmix1::object2() == Trig3Lmix2::object1())
{
    std::array<Efficiencies, M_6> efficiencies = {Efficiencies(0.), Efficiencies(0.), Efficiencies(0.), Efficiencies(0.), Efficiencies(0.), Efficiencies(0.)};
    const auto trig2La = trig1.template side<Trig3Lmix1::object1()>();
    const auto trig1La = trig2.template side<Trig3Lmix2::object2()>();
    bool success = globalEfficiency(leptons, runNumber, trig1La, efficiencies.data())
                   && globalEfficiency(leptons, runNumber, trig2La, &efficiencies[1]);
    if (!trig2La.hiddenBy(trig1La)) {
        success = success && globalEfficiency(leptons, runNumber, trig2La, trig1La, &efficiencies[2]);
    } else {
        efficiencies[2] = efficiencies[0];
    }
    const auto trig2Lb = trig2.template side<Trig3Lmix2::object1()>();
    const auto trig1Lb = trig1.template side<Trig3Lmix1::object2()>();
    success = success && globalEfficiency(leptons, runNumber, trig1Lb, &efficiencies[3])
              && globalEfficiency(leptons, runNumber, trig2Lb, &efficiencies[4]);
    if (!trig2Lb.hiddenBy(trig1Lb)) {
        success = success && globalEfficiency(leptons, runNumber, trig2Lb, trig1Lb, &efficiencies[M_5]);
    } else {
        efficiencies[M_5] = efficiencies[3];
    }
    *globalEfficiencies = efficiencies[0] * efficiencies[4] + efficiencies[3] * efficiencies[1]
                          + (efficiencies[2] - efficiencies[0] - efficiencies[1]) * (efficiencies[3] + efficiencies[4] - efficiencies[M_5]);
    return success;
}

bool Calculator::globalEfficiency_Factorized2(const LeptonList &leptons, uint32_t runNumber, const GlobEffFunc &func1, const GlobEffFunc &func2, Efficiencies *globalEfficiencies)
{
    std::array<Efficiencies, 2> efficiencies;
    if (!func1(this, leptons, runNumber, efficiencies.data())) {
        return false;
    }
    if (!func2(this, leptons, runNumber, &efficiencies[1])) {
        return false;
    }
    *globalEfficiencies = ~(~efficiencies[0] * ~efficiencies[1]);
    return true;
}

bool Calculator::globalEfficiency_Factorized3(const LeptonList &leptons, uint32_t runNumber, const GlobEffFunc &func1, const GlobEffFunc &func2, const GlobEffFunc &func3, Efficiencies *globalEfficiencies)
{
    std::array<Efficiencies, 3> efficiencies;
    if (!func1(this, leptons, runNumber, efficiencies.data())) {
        return false;
    }
    if (!func2(this, leptons, runNumber, &efficiencies[1])) {
        return false;
    }
    if (!func3(this, leptons, runNumber, &efficiencies[2])) {
        return false;
    }
    *globalEfficiencies = ~(~efficiencies[0] * ~efficiencies[1] * ~efficiencies[2]);
    return true;
}

bool Calculator::fillListOfLegsFor(const Lepton &lepton, const std::vector<TrigDef> &triggers, std::set<size_t> *validLegs) const
{
    validLegs->clear();
    for (const auto &trig : triggers) {
        const TriggerProperties tp(trig);
        if (!tp.valid()) {
            std::cerr << "Unrecognized trigger type " << std::to_string(trig.type) << '\n';
            throw RuntimeError("Trigger type: " + std::to_string(trig.type), TriggerError::UnknownTypeError);
        }

        const auto *itr = tp.cbegin(lepton.first);
        const auto *end = tp.cend(lepton.first);
        while (itr != end) {
            if (aboveThreshold(lepton, *itr)) {
                validLegs->emplace(*itr);
            }
            itr = std::next(itr);
        }
    }
    return true;
}

bool Calculator::canTriggerBeFired(const TrigDef &trig, const std::vector<std::set<size_t>> &firedLegs)
{
    static_assert(std::tuple_size<decltype(trig.leg)>::value == 3, "extend Calculator::canTriggerBeFired() implementation to support triggers with >= 4 legs");
    int n0 = 0;
    int n1 = 0;
    const int n0min = 1 + (static_cast<int>(trig.leg[1] != 0) * (trig.leg[0] != trig.leg[1] ? -M_5 : 1)) + (static_cast<int>(trig.leg[2] != 0) * (trig.leg[0] != trig.leg[2] ? -M_9 : 1));
    if (n0min > 0 || trig.leg[2] == 0) {
        for (const auto &legs : firedLegs) {
            const bool fire0 = legs.contains(trig.leg[0]);
            if (n0min <= 0) /// Asymmetric dilepton triggers
            {
                if (n1 != 0 && fire0) {
                    return true;
                }
                if (legs.contains(trig.leg[1])) {
                    if (n0 != 0) {
                        return true;
                    }
                    ++n1;
                }
                if (fire0) {
                    ++n0;
                }
            } else if (fire0 && ++n0 >= n0min) {
                return true; /// Single-lepton and symmetric di/trilepton triggers
            }
        }
    } else /// Trilepton triggers (except fully-symmetric ones that are addressed above)
    {
        auto end = firedLegs.end();
        for (auto legs0 = firedLegs.begin(); legs0 != end; ++legs0) {
            for (int i = 0; i < 3; ++i) {
                if (!legs0->contains(gsl::at(trig.leg, i))) {
                    continue;
                }
                for (auto legs1 = legs0 + 1; legs1 != end; ++legs1) {
                    for (int j = 1; j < 3; ++j) {
                        if (!legs1->contains(gsl::at(trig.leg, (i + j) % 3))) {
                            continue;
                        }
                        for (auto legs2 = legs1 + 1; legs2 != end; ++legs2) {
                            if (legs2->contains(gsl::at(trig.leg, (i + 3 - j) % 3))) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

Calculator::Helper::Helper(std::vector<TrigDef> defs)
    : m_formula(nullptr), m_defs(std::move(defs))
{
}

bool Calculator::Helper::duplicates() const
{
    for (auto itr1 = m_defs.cbegin(); itr1 != m_defs.cend(); ++itr1) {
        for (auto itr2 = itr1 + 1; itr2 != m_defs.cend(); ++itr2) {
            if (itr1->type == itr2->type && itr1->leg == itr2->leg) {
                return true;
            }
        }
    }
    return false;
}

template <typename T>
struct Calculator::Helper::BindPackedParam {
    using TrigType = T;
    using ArgType = std::add_const_t<T>;
    static constexpr bool multiple() { return false; }
    static constexpr bool optional() { return false; }
    static void add(T &arg, const TrigDef &def) { arg.setDefinition(def); }
    static constexpr bool valid(const T &arg) { return static_cast<bool>(arg); }
};

template <typename T>
struct Calculator::Helper::BindPackedParam<std::set<T>> {
    using TrigType = T;
    using ArgType = const std::set<T> &;
    static constexpr bool multiple() { return true; }
    static constexpr bool optional() { return false; }
    static void add(std::set<T> &arg, const TrigDef &def)
    {
        T tmp;
        tmp.setDefinition(def);
        arg.insert(tmp);
    }
    static constexpr bool valid(const std::set<T> &arg) { return !arg.empty(); }
};

template <typename T>
struct Calculator::Helper::BindPackedParam<Calculator::Helper::Optional<T>> {
    using TrigType = typename BindPackedParam<T>::TrigType;
    using ArgType = typename BindPackedParam<T>::ArgType;
    static constexpr bool multiple() { return BindPackedParam<T>::multiple(); }
    static constexpr bool optional() { return true; }
    static void add(std::remove_cv_t<std::remove_reference_t<ArgType>> &arg, TrigDef def) { BindPackedParam<T>::add(arg, def); }
    static constexpr bool valid(ArgType &arg) { return BindPackedParam<T>::valid(arg); }
};

template <typename Param>
auto Calculator::Helper::extract()
{
    std::remove_cv_t<std::remove_reference_t<typename Param::ArgType>> trigs;
    for (auto &def : m_defs) {
        if (def.used || def.type != Param::TrigType::type()) {
            continue;
        }
        def.used = true;
        Param::add(trigs, def);
        if (!Param::multiple()) {
            break;
        }
    }
    if (!Param::optional() && !Param::valid(trigs)) {
        throw NoSuchTrigger();
    }
    return trigs;
}

template <typename... Trigs>
bool Calculator::Helper::bindFunction()
{
    for (auto &def : m_defs) {
        def.used = false;
    }
    using fnptr = bool (Calculator::*)(const LeptonList &, uint32_t, typename BindPackedParam<Trigs>::ArgType..., Efficiencies *);
    try {
        m_formula = std::bind<fnptr>(&Calculator::globalEfficiency, ::_1, ::_2, ::_3, extract<BindPackedParam<Trigs>>()..., ::_4);
        if (std::all_of(m_defs.cbegin(), m_defs.cend(), [](auto &def) { return def.used; })) {
            return true;
        }
    } catch (NoSuchTrigger) { // NOLINT(bugprone-empty-catch)
    }
    m_formula = nullptr;
    return false;
}

template <TriggerType object_flag>
bool Calculator::Helper::findAndBindFunction() /// for combinations with a single flavour present
{
    using A = TriggerClass<object_flag>; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    using A1L = std::set<typename A::T_1>;
    using A_2sym = typename A::T_2sym;
    using A_2asym = typename A::T_2asym;
    if (!m_n2L && !m_n3L) {
        return bindFunction<typename A::T_1>() || bindFunction<A1L>();
    }
    if (m_n2L == 1 && !m_n3L) {
        return bindFunction<A_2sym>() || bindFunction<A_2asym>()
               || bindFunction<A_2sym, A1L>() || bindFunction<A_2asym, A1L>();
    }
    if (m_n2L == 2 && !m_n3L) {
        return bindFunction<A_2sym, A_2sym, Optional<A1L>>() || bindFunction<A_2asym, A_2sym, Optional<A1L>>();
    }
    if (m_n3L == 1 && !m_n1L && !m_n2L) {
        return bindFunction<typename A::T_3sym>() || bindFunction<typename A::T_3halfsym>();
    }
    return false;
}

template <TriggerType object_flag1, TriggerType object_flag2>
bool Calculator::Helper::findAndBindFunction() /// for combinations with two flavours present
{
    /// this only deals with the presence of mixed triggers
    using A = TriggerClass<object_flag1>;                // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    using B = TriggerClass<object_flag2>;                // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    using AB = TriggerClass<object_flag1, object_flag2>; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    using A_1 = typename A::T_1;
    using B_1 = typename B::T_1;
    using OA1L = Optional<std::set<A_1>>;
    using OB1L = Optional<std::set<B_1>>;
    using A_2sym = typename A::T_2sym;
    using B_2sym = typename B::T_2sym;
    using A_2asym = typename A::T_2asym;
    using B_2asym = typename B::T_2asym;
    using AB_1_1 = typename AB::T_1_1;

    /// checked if triggers can be factorized = no mixed trigger in the combination.
    if (m_n1L > 0 && !m_n2L && !m_n3L) {
        return bindFunction<A_1, B_1>() || bindFunction<std::set<A_1>, std::set<B_1>>();
    }

    if (m_n2L == 1 && !m_n3L) { /// one dilepton trigger (+ single-lepton triggers)
        return bindFunction<AB_1_1>() || bindFunction<AB_1_1, std::set<A_1>, std::set<B_1>>();
    }

    if (m_n2L >= 2 && m_n2L <= M_6 && !m_n3L) { /// several dilepton triggers (+ single-lepton triggers)
        return
            /// 2 dilepton triggers
            bindFunction<A_2sym, AB_1_1>() || bindFunction<A_2asym, AB_1_1>()
            || bindFunction<B_2sym, AB_1_1>() || bindFunction<B_2asym, AB_1_1>()
            /// 3 dilepton triggers
            || bindFunction<Optional<A_2sym>, Optional<B_2sym>, Optional<AB_1_1>, OA1L, OB1L>()
            || bindFunction<Optional<A_2asym>, Optional<B_2sym>, Optional<AB_1_1>, OA1L, OB1L>()
            || bindFunction<Optional<A_2sym>, Optional<B_2asym>, Optional<AB_1_1>, OA1L, OB1L>()
            || bindFunction<Optional<A_2asym>, Optional<B_2asym>, Optional<AB_1_1>, OA1L, OB1L>()
            /// 6 dilepton triggers
            || bindFunction<Optional<A_2sym>, Optional<A_2sym>, Optional<B_2sym>, Optional<B_2sym>, Optional<AB_1_1>, Optional<AB_1_1>, OA1L, OB1L>()
            || bindFunction<Optional<A_2asym>, Optional<A_2sym>, Optional<B_2sym>, Optional<B_2sym>, Optional<AB_1_1>, Optional<AB_1_1>, OA1L, OB1L>()
            || bindFunction<Optional<A_2sym>, Optional<A_2sym>, Optional<B_2asym>, Optional<B_2sym>, Optional<AB_1_1>, Optional<AB_1_1>, OA1L, OB1L>()
            || bindFunction<Optional<A_2asym>, Optional<A_2sym>, Optional<B_2asym>, Optional<B_2sym>, Optional<AB_1_1>, Optional<AB_1_1>, OA1L, OB1L>();
    }

    if (m_n3L == 1 && !m_n2L && !m_n1L) { /// one mixed trilepton trigger
        return bindFunction<typename AB::T_2sym_1>() || bindFunction<typename AB::T_1_2sym>()
               || bindFunction<typename AB::T_2asym_1>() || bindFunction<typename AB::T_1_2asym>();
    }

    if (m_n3L == 2 && !m_n2L && !m_n1L) { /// two mixed trilepton triggers
        return bindFunction<typename AB::T_2sym_1, typename AB::T_1_2sym>()
               || bindFunction<typename AB::T_2asym_1, typename AB::T_1_2sym>()
               || bindFunction<typename AB::T_2sym_1, typename AB::T_1_2asym>()
               || bindFunction<typename AB::T_2asym_1, typename AB::T_1_2asym>();
    }

    return false;
}

bool Calculator::Helper::findAndBindFunction() /// top-level function
{
    const auto countTriggers = [&](auto nlep_flag) { return std::count_if(
                                                         m_defs.cbegin(), m_defs.cend(), [=](auto &def) { return def.type & nlep_flag; }); };
    m_n1L = countTriggers(TT_SINGLELEPTON_FLAG);
    m_n2L = countTriggers(TT_DILEPTON_FLAG);
    m_n3L = countTriggers(TT_TRILEPTON_FLAG);
    const auto exclusively = [&](auto obj_flags) { return std::none_of(
                                                       m_defs.cbegin(), m_defs.cend(), [=](auto &def) { return def.type & TT_MASK_FLAVOUR & ~obj_flags; }); };

    /// First check if the trigger combination refers to a single object type
    if (exclusively(TT_ELECTRON_FLAG)) {
        return findAndBindFunction<TT_ELECTRON_FLAG>();
    }
    if (exclusively(TT_MUON_FLAG)) {
        return findAndBindFunction<TT_MUON_FLAG>();
    }
    if (exclusively(TT_PHOTON_FLAG)) {
        return findAndBindFunction<TT_PHOTON_FLAG>();
    }

    /// Then try to rely on available formulas for combinations with two object types
    bool success = false;
    if (exclusively(TT_ELECTRON_FLAG | TT_MUON_FLAG)) {
        success = findAndBindFunction<TT_ELECTRON_FLAG, TT_MUON_FLAG>();
    } else if (exclusively(TT_ELECTRON_FLAG | TT_PHOTON_FLAG)) {
        success = findAndBindFunction<TT_ELECTRON_FLAG, TT_PHOTON_FLAG>();
    } else if (exclusively(TT_MUON_FLAG | TT_PHOTON_FLAG)) {
        success = findAndBindFunction<TT_MUON_FLAG, TT_PHOTON_FLAG>();
    }
    if (success) {
        return true;
    }

    /// As a last resort, maybe factorizing helps
    std::vector<Helper> helpers;
    for (auto obj_flag : {TT_ELECTRON_FLAG, TT_MUON_FLAG, TT_PHOTON_FLAG}) {
        if (std::ranges::any_of(m_defs, /// check there's no mixed-flavour trigger involving 'obj_flag'
                                [&](auto &def) { return (def.type & obj_flag) && TriggerProperties(def.type).mixed(); })) {
            continue;
        }
        std::vector<TrigDef> trigs1;
        std::vector<TrigDef> trigs2;
        std::ranges::partition_copy(m_defs, std::back_inserter(trigs1), std::back_inserter(trigs2), [&](auto &def) { return (def.type & obj_flag); });
        m_defs.swap(trigs2);
        if (trigs1.empty()) {
            continue;
        }
        helpers.emplace_back(trigs1);
        if (!helpers.back().findAndBindFunction()) {
            return false;
        }
    }
    if (!helpers.empty()) {
        if (!m_defs.empty()) {
            if (!findAndBindFunction()) {
                return false;
            }
            if (helpers.size() == 1) {
                m_formula = std::bind(&Calculator::globalEfficiency_Factorized2, ::_1, ::_2, ::_3, std::move(m_formula), std::move(helpers[0].m_formula), ::_4);
            } else if (helpers.size() == 2) {
                m_formula = std::bind(&Calculator::globalEfficiency_Factorized3, ::_1, ::_2, ::_3, std::move(m_formula), std::move(helpers[0].m_formula), std::move(helpers[1].m_formula), ::_4);
            } else {
                m_formula = nullptr;
                return false;
            }
        } else {
            if (helpers.size() == 2) {
                m_formula = std::bind(&Calculator::globalEfficiency_Factorized2, ::_1, ::_2, ::_3, std::move(helpers[0].m_formula), std::move(helpers[1].m_formula), ::_4);
            } else if (helpers.size() == 3) {
                m_formula = std::bind(&Calculator::globalEfficiency_Factorized3, ::_1, ::_2, ::_3, std::move(helpers[0].m_formula), std::move(helpers[1].m_formula), std::move(helpers[2].m_formula), ::_4);
            } else {
                return false;
            }
        }
        return true;
    }

    return false;
}

} // namespace TNAnalysis::Trigger
