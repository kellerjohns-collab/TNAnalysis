/*
  Copyright (C) 2002-2019 CERN for the benefit of the ATLAS collaboration
*/

#ifndef TRIGGER_SCALEFACTORTOOL_H_
#define TRIGGER_SCALEFACTORTOOL_H_

#include "fill/trigger/Efficiencies.h"
#include "fill/trigger/HelperTypes.h"

#include "common/Triggers.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis
{

class ElectronReader;
class MuonReader;
class TriggerReader;

namespace Trigger
{

class Calculator;
class ImportData;

class ScaleFactorTool
{
public:
    ScaleFactorTool(Type type,
                    TriggerReader *trigger,
                    ElectronReader *electrons,
                    MuonReader *muons);
    ScaleFactorTool(const ScaleFactorTool &) = delete;
    ScaleFactorTool &operator=(const ScaleFactorTool &) = delete;
    ~ScaleFactorTool();

    bool initialize();

    double getEfficiencyScaleFactor(uint32_t runNumber);
    bool getEfficiencies(uint32_t runNumber,
                         double *efficiencyData,
                         double *efficiencyMc);

private:
    bool m_debug{false};

    TriggerReader *m_trigger{};
    ElectronReader *m_electrons{};
    MuonReader *m_muons{};

    bool m_initialized{false};

    std::map<std::string, std::string> m_triggerCb;

    std::map<size_t, std::string> m_triggers;
    std::map<size_t, float> m_thresholds;

    std::unique_ptr<Calculator> m_calculator;

    bool loadTriggerCombination(ImportData *data);

public:
    bool getTriggerLegEfficiencies(Lepton particle,
                                   size_t leg,
                                   Efficiencies *efficiencies);

    // Dummy methods for now
    [[nodiscard]] bool aboveThreshold(const Lepton &lepton, size_t leg) const;
    size_t getLoosestLegAboveThreshold(const Lepton &lepton, const std::set<size_t> &legs);
    size_t getLoosestLeg(const Lepton &lepton, size_t leg1, size_t leg2);
    std::pair<size_t, size_t> getTwoLoosestLegs(const Lepton &lepton, const std::set<size_t> &legs);
    std::vector<size_t> getSortedLegs(const Lepton &lepton, const std::set<size_t> &legs);
};

} // namespace Trigger
} // namespace TNAnalysis

#endif
