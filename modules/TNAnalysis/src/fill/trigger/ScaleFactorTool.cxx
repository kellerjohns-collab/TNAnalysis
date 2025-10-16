/*
  Copyright (C) 2002-2019 CERN for the benefit of the ATLAS collaboration
*/

#include "fill/trigger/ScaleFactorTool.h"

#include "fill/trigger/Calculator.h"
#include "fill/trigger/Efficiencies.h"
#include "fill/trigger/HelperTypes.h"
#include "fill/trigger/ImportData.h"

#include "common/Triggers.h"
#include "common/Units.h"
#include "common/enums/Particles.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "common/errors/TriggerError.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/MuonReader.h"
#include "fill/readers/TriggerReader.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis::Trigger
{

ScaleFactorTool::ScaleFactorTool(Type type,
                                 TriggerReader *trigger,
                                 ElectronReader *electrons,
                                 MuonReader *muons)
    : m_trigger(trigger),
      m_electrons(electrons),
      m_muons(muons)
{
    std::map<std::string, std::string> triggers;
    switch (type) {
        // Nominal triggers
    case SingleLepton:
        triggers["2015"] = "mu20_iloose_L1MU15_OR_mu50"
                           "|| e24_lhmedium_L1EM20VH_OR_e60_lhmedium_OR_e120_lhloose";
        triggers["296939-364292"] = "mu26_ivarmedium_OR_mu50"
                                    "|| e26_lhtight_nod0_ivarloose_OR_e60_lhmedium_nod0_OR_e140_lhloose_nod0"; // 2016-2018
        break;

    case DiLepton:
        triggers["2015"] = "mu18_mu8noL1"
                           "|| 2e12_lhloose_L12EM10VH"
                           "|| e17_lhloose_mu14";
        triggers["2016"] = "mu22_mu8noL1"
                           "|| 2e17_lhvloose_nod0"
                           "|| e17_lhloose_nod0_mu14";
        triggers["324320-326695"] = "mu22_mu8noL1"
                                    "|| 2e17_lhvloose_nod0_L12EM15VHI"
                                    "|| 2e24_lhvloose_nod0"
                                    "|| e17_lhloose_nod0_mu14"; // 2017 before accidental prescale of L12EM15VHI
        triggers["326834-328393"] = "mu22_mu8noL1"
                                    "|| 2e24_lhvloose_nod0"
                                    "|| e17_lhloose_nod0_mu14"; // 2017 during accidental prescale
        triggers["329385-364292"] = "mu22_mu8noL1"
                                    "|| 2e17_lhvloose_nod0_L12EM15VHI"
                                    "|| 2e24_lhvloose_nod0"
                                    "|| e17_lhloose_nod0_mu14"; // 2017 after accidental prescale + 2018
        break;

    // Specific triggers
    case SingleMuon:
        triggers["2015"] = "mu20_iloose_L1MU15_OR_mu50";
        triggers["296939-364292"] = "mu26_ivarmedium_OR_mu50"; // 2016-2018
        break;

    case SingleElectron:
        triggers["2015"] = "e24_lhmedium_L1EM20VH_OR_e60_lhmedium_OR_e120_lhloose";
        triggers["296939-364292"] = "e26_lhtight_nod0_ivarloose_OR_e60_lhmedium_nod0_OR_e140_lhloose_nod0"; // 2016-2018
        break;

    case DiMuon:
        triggers["2015"] = "mu18_mu8noL1";
        triggers["296939-364292"] = "mu22_mu8noL1"; // 2016-2018
        break;

    case DiElectron:
        triggers["2015"] = "2e12_lhloose_L12EM10VH";
        triggers["2016"] = "2e17_lhvloose_nod0";
        triggers["324320-326695"] = "2e24_lhvloose_nod0 || 2e17_lhvloose_nod0_L12EM15VHI"; // 2017 before accidental prescale of L12EM15VHI
        triggers["326834-328393"] = "2e24_lhvloose_nod0";                                  // 2017 during accidental prescale
        triggers["329385-364292"] = "2e24_lhvloose_nod0 || 2e17_lhvloose_nod0_L12EM15VHI"; // 2017 after accidental prescale + 2018
        break;

    case DiLeptonElectronMuon:
        triggers["2015"] = "e17_lhloose_mu14";
        triggers["296939-364292"] = "e17_lhloose_nod0_mu14"; // 2016-2018
        break;

    case SingleElectronFakes:
    case SingleMuonFakes:
    case DiTau:
    case Multijet:
    case JetAll:
    case JetLooseOnly:
    case BJetAll:
    case Disabled:
        break;

    case Unknown:
        throw RuntimeError("", InternalError::UndefinedBehaviour);
    }

    m_triggerCb = triggers;
}

ScaleFactorTool::~ScaleFactorTool() = default;

bool ScaleFactorTool::initialize()
{
    if (m_initialized) {
        return true;
    }

    ImportData data;
    if (!data.importAll()) {
        throw RuntimeError("", TriggerError::DataImportError);
    }

    m_triggers = data.getDictionary();
    m_thresholds = data.getTriggerThresholds();

    if (!loadTriggerCombination(&data)) {
        throw RuntimeError("initialisation", TriggerError::CombinationError);
    }

    m_initialized = true;
    return true;
}

bool ScaleFactorTool::loadTriggerCombination(ImportData *data)
{
    bool success = true;

    m_calculator = std::make_unique<Calculator>(this, m_triggerCb.size());
    for (auto &kv : m_triggerCb) {
        std::pair<uint32_t, uint32_t> boundaries;
        if (!data->getPeriodBoundaries(kv.first, &boundaries)) {
            success = false;
            continue;
        }
        if (!m_calculator->addPeriod(data, boundaries, kv.second)) {
            success = false;
            continue;
        }
    }
    if (!success) {
        return false;
    }

    return success;
}

bool ScaleFactorTool::getTriggerLegEfficiencies(Lepton particle, size_t leg, Efficiencies *efficiencies)
{
    const std::string &name = m_triggers.find(leg)->second;

    m_trigger->getEfficiencyMC(name, particle.first, particle.second, &efficiencies->mc());
    m_trigger->getEfficiencyData(name, particle.first, particle.second, &efficiencies->data());

    if (m_debug && (efficiencies->mc() <= 0 || efficiencies->data() <= 0)) {
        std::cout << "Warning: Trigger efficiencies are not valid.\n";
    }

    return true;
}

double ScaleFactorTool::getEfficiencyScaleFactor(uint32_t runNumber)
{
    Efficiencies efficiencies;
    const bool status = getEfficiencies(runNumber, &efficiencies.data(), &efficiencies.mc());
    if (status) {
        if (efficiencies.data() > 0. && efficiencies.mc() > 0.) {
            return efficiencies.data() / efficiencies.mc();
        }

        return -1;
    }

    return -1;
}

bool ScaleFactorTool::getEfficiencies(uint32_t runNumber, double *efficiencyData, double *efficiencyMc)
{
    *efficiencyData = 0.;
    *efficiencyMc = 0.;

    LeptonList leptons;
    for (const size_t e : m_electrons->loose()) {
        leptons.emplace_back(Particle::Electron, e);
    }
    for (const size_t m : m_muons->loose()) {
        leptons.emplace_back(Particle::Muon, m);
    }

    Efficiencies efficiencies;
    if (m_calculator->compute(leptons, runNumber, &efficiencies)) {
        *efficiencyData = efficiencies.data();
        *efficiencyMc = efficiencies.mc();
        return true;
    }
    return false;
}

bool ScaleFactorTool::aboveThreshold(const Lepton &lepton, size_t leg) const
{
    double pt{};
    if (lepton.first == Particle::Electron) {
        pt = m_electrons->pt(lepton.second);
    } else if (lepton.first == Particle::Muon) {
        pt = m_muons->pt(lepton.second);
    } else {
        throw RuntimeError("Particle type: " + std::to_string(lepton.first), InternalError::NotSupported);
    }

    const double &threshold = m_thresholds.at(leg) * Units::GeV;
    const bool ok = pt >= threshold;

    if (m_debug && !ok) {
        std::cout << "Lepton with pt = " << pt << " is below threshold of pt = " << threshold << " for leg " << m_triggers.find(leg)->second << '\n';
    }

    return ok;
}

size_t ScaleFactorTool::getLoosestLeg(const Lepton &lepton, size_t leg1, size_t leg2)
{
    const std::string &name1 = m_triggers.find(leg1)->second;
    const std::string &name2 = m_triggers.find(leg2)->second;

    if (lepton.first == Particle::Muon) {
        if (name2 == "mu8noL1") {
            return leg2;
        }
        if (name2 == "mu4noL1") {
            return leg2;
        }
    } else if (lepton.first == Particle::Electron) {
        if (name1 == "e24_lhvloose_nod0_L1EM20VH" && name2 == "e17_lhloose_nod0") {
            return leg2;
        }
        if (name1 == "e17_lhvloose_nod0" && name2 == "e17_lhloose_nod0") {
            return leg1;
        }
        if (name1 == "e12_lhloose_L1EM10VH" && name2 == "e17_lhloose") {
            return leg1;
        }
        if (name1 == "e17_lhloose_nod0" && name2 == "e9_lhloose_nod0") {
            return leg2;
        }
        if (name1 == "e17_lhloose" && name2 == "e9_lhloose") {
            return leg2;
        }
    }

    throw RuntimeError("getLoosestLeg: " + name1 + " " + name2, InternalError::NotSupported);
}

std::pair<size_t, size_t> ScaleFactorTool::getTwoLoosestLegs(const Lepton & /* lepton */, const std::set<size_t> &legs)
{
    std::vector<size_t> legsIds;
    std::vector<std::string> legsNames;
    for (const size_t leg : legs) {
        legsIds.emplace_back(leg);
        legsNames.emplace_back(m_triggers.find(leg)->second);
    }

    if (legs.size() == 3) {
        if (legsNames[0] == "mu22" && legsNames[1] == "mu8noL1" && legsNames[2] == "mu14") {
            return {legsIds[1], legsIds[2]};
        }
        if (legsNames[0] == "mu18" && legsNames[1] == "mu8noL1" && legsNames[2] == "mu14") {
            return {legsIds[1], legsIds[2]};
        }
        if (legsNames[0] == "e17_lhloose_nod0" && legsNames[1] == "e17_lhvloose_nod0_L1EM15VHI" && legsNames[2] == "e24_lhvloose_nod0_L1EM20VH") {
            return {legsIds[0], legsIds[1]};
        }
    } else if (legs.size() == 2) {
        if (legsNames[0] == "mu8noL1" && legsNames[1] == "mu14") {
            return {legsIds[0], legsIds[1]};
        }
        if (legsNames[0] == "e17_lhvloose_nod0_L1EM15VHI" && legsNames[1] == "e24_lhvloose_nod0_L1EM20VH") {
            return {legsIds[0], legsIds[1]};
        }
        if (legsNames[0] == "e17_lhloose_nod0" && legsNames[1] == "e17_lhvloose_nod0_L1EM15VHI") {
            return {legsIds[1], legsIds[0]};
        }
    } else if (legs.size() == 1) {
        return {legsIds[0], 0};
    }

    std::string legsString;
    for (const size_t leg : legs) {
        legsString.append(" ");
        legsString.append(m_triggers.find(leg)->second);
    }

    throw RuntimeError("getTwoLoosestLegs:" + legsString, InternalError::NotSupported);
}

size_t ScaleFactorTool::getLoosestLegAboveThreshold(const Lepton &lepton, const std::set<size_t> &legs)
{
    std::set<size_t> validLegs;
    for (const size_t leg : legs) {
        if (aboveThreshold(lepton, leg)) {
            validLegs.insert(leg);
        }
    }

    if (validLegs.empty()) {
        return 0;
    }

    if (validLegs.size() == 1) {
        return *validLegs.begin();
    }

    std::string legsString;
    for (const size_t leg : legs) {
        legsString.append(" ");
        legsString.append(m_triggers.find(leg)->second);
    }

    throw RuntimeError("getLoosestLegAboveThreshold:" + legsString, InternalError::NotSupported);
}

std::vector<size_t> ScaleFactorTool::getSortedLegs(const Lepton & /* lepton */, const std::set<size_t> &legs)
{
    std::string legsString;
    for (const size_t leg : legs) {
        legsString.append(" ");
        legsString.append(m_triggers.find(leg)->second);
    }

    throw RuntimeError("getSortedLegs:" + legsString, InternalError::NotSupported);
}

} // namespace TNAnalysis::Trigger
