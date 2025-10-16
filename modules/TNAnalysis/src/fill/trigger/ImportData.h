/*
  Copyright (C) 2002-2019 CERN for the benefit of the ATLAS collaboration
*/

#ifndef TRIGGER_IMPORTDATA_H_
#define TRIGGER_IMPORTDATA_H_

#include "fill/trigger/HelperTypes.h"

#include "common/enums/Particles.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis::Trigger
{

class ImportData
{
public:
    ImportData();

    bool importHierarchies();
    bool importTriggers();
    bool importThresholds(const std::map<std::string, std::string> &overridenThresholds = {});
    bool importPeriods();
    bool importAll(const std::map<std::string, std::string> &overridenThresholds = {});

    bool getPeriodBoundaries(const std::string &period,
                             std::pair<uint32_t, uint32_t> *boundaries);

    [[nodiscard]] const std::map<size_t, TrigDef> &getTriggerDefs() const { return m_triggerDefs; }
    [[nodiscard]] const std::map<size_t, float> &getTriggerThresholds() const { return m_triggerThresholds; }
    [[nodiscard]] const std::map<std::string, std::pair<uint32_t, uint32_t>> &getDataPeriods() const { return m_dataPeriods; }
    [[nodiscard]] std::vector<Hierarchy> getHierarchyMeta() const { return m_hierarchyMeta; }
    [[nodiscard]] std::vector<size_t> getHierarchyData() const { return m_hierarchyData; }
    [[nodiscard]] const std::map<size_t, std::string> &getDictionary() const { return *m_dictionary; }
    Particle::Type associatedLeptonFlavour(size_t leg, bool *success);
    static Particle::Type associatedLeptonFlavour(const std::string &leg, bool *success);
    std::vector<TrigDef> parseTriggerString(const std::string &triggerString, bool *success);
    bool adaptTriggerListForTriggerMatching(std::vector<TrigDef> *triggers);

private:
    static bool readDataFile(const char *filename, std::vector<std::string> *contents);
    static void setNonMixed3LType(TrigDef *def, TriggerType flavourFlag);

    std::unique_ptr<std::map<size_t, std::string>> m_dictionary;
    std::unique_ptr<std::hash<std::string>> m_hasher;

    std::map<size_t, TrigDef> m_triggerDefs;
    std::map<size_t, float> m_triggerThresholds;
    std::map<std::string, std::pair<uint32_t, uint32_t>> m_dataPeriods;
    std::vector<Hierarchy> m_hierarchyMeta;
    std::vector<size_t> m_hierarchyData;
};

inline std::string removeWhitespaces(const std::string &s)
{
    std::string t(s);
    const auto r = std::ranges::remove_if(t, [](char c) { return std::isspace(c); });
    t.erase(r.begin(), r.end());
    return t;
}

} // namespace TNAnalysis::Trigger

#endif
