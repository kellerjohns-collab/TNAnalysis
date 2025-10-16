/*
  Copyright (C) 2002-2019 CERN for the benefit of the ATLAS collaboration
*/

#include "fill/trigger/ImportData.h"

#include "fill/trigger/HelperTypes.h"

#include "common/Units.h"
#include "common/enums/Particles.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis::Trigger
{

ImportData::ImportData()
    : m_dictionary(new std::map<size_t, std::string>),
      m_hasher(new std::hash<std::string>)
{
}

bool ImportData::importAll(const std::map<std::string, std::string> &overridenThresholds)
{
    return importPeriods()
           && importThresholds(overridenThresholds)
           && importTriggers()
           && importHierarchies();
}

bool ImportData::readDataFile(const char *filename, std::vector<std::string> *contents)
{
    contents->clear();

    std::string path;
    if (const char *env = std::getenv("TNANALYSIS")) {
        path.append(env);
        path.append("/data/");
    } else {
        std::cerr << "The environment variable TNANALYSIS is not set\n";
        return false;
    }

    const std::string name = path + filename;
    std::ifstream f(name, std::ios_base::in);
    if (f.is_open()) {
        std::string line;
        while (f.good()) {
            if (std::getline(f, line)) {
                auto i = line.find('#');
                if (i != std::string::npos) {
                    line = line.substr(0, i);
                }
                if (line.length() >= 3) {
                    contents->emplace_back(std::move(line));
                }
            }
        }
        if (!f.eof()) {
            std::cerr << "Issue encountered while reading configuration file " << filename << '\n';
            return false;
        }
        f.close();
    } else {
        std::cerr << "Unable to open configuration file " << filename << '\n';
        return false;
    }

    return true;
}

void ImportData::setNonMixed3LType(TrigDef *def, TriggerType flavourFlag)
{
    if (def->leg[0] == def->leg[1] && def->leg[1] == def->leg[2]) {
        def->type = static_cast<TriggerType>(TT_TRILEPTON_SYM | flavourFlag);
    } else if (def->leg[0] != def->leg[1] && def->leg[1] != def->leg[2] && def->leg[0] != def->leg[2]) {
        def->type = static_cast<TriggerType>(TT_TRILEPTON_ASYM | flavourFlag);
    } else { /// swap legs so that the last two are identical, for later convenience
        if (def->leg[1] != def->leg[0] && def->leg[1] != def->leg[2]) {
            std::swap(def->leg[0], def->leg[1]);
        } else if (def->leg[2] != def->leg[0] && def->leg[2] != def->leg[1]) {
            std::swap(def->leg[0], def->leg[2]);
        }
        def->type = static_cast<TriggerType>(TT_TRILEPTON_HALFSYM | flavourFlag);
    }
}

bool ImportData::importTriggers()
{
    if (m_triggerThresholds.empty() && !importThresholds()) {
        return false;
    }
    m_triggerDefs.clear();
    std::vector<std::string> config;
    if (!readDataFile("Triggers.cfg", &config)) {
        return false;
    }
    std::stringstream ss;
    std::string triggerName;
    std::string token;
    bool success = true;
    for (auto &line : config) {
        ss.clear();
        ss.str(line);
        ss >> triggerName;
        size_t h = (*m_hasher)(triggerName);
        m_dictionary->emplace(h, triggerName);
        auto &def = m_triggerDefs[h];
        def.name = h;
        for (size_t &leg : def.leg) {
            if (!(ss >> token)) {
                break;
            }
            h = (*m_hasher)(token);
            m_dictionary->emplace(h, token);
            leg = h;
            if (!m_triggerThresholds.contains(h)) {
                std::cerr << "Unknown trigger leg '" << token << "' found in Triggers.cfg\n";
                success = false;
            }
        }
        if (def.leg[0] == 0) {
            def.leg[0] = h; /// default: assume the leg's name is the same as the full trigger name
            if (!m_triggerThresholds.contains(h)) {
                std::cerr << "Unknown trigger leg '" << triggerName << "' (inferred from trigger name) found in Triggers.cfg\n";
                success = false;
            }
        }
        if (!success) {
            continue;
        }

        /// Classify trigger and re-arrange legs (if needed) so that all electron legs come before muon legs, and muon legs before photon legs
        def.type = TT_UNKNOWN;
        auto flavour0 = associatedLeptonFlavour(def.leg[0], &success);
        int ne = static_cast<int>(flavour0 == Particle::Electron);
        int nm = static_cast<int>(flavour0 == Particle::Muon);
        if (def.leg[1] != 0) {
            auto flavour1 = associatedLeptonFlavour(def.leg[1], &success);
            if (flavour1 == Particle::Electron) {
                if (ne == 0) {
                    std::swap(def.leg[0], def.leg[1]);
                }
                ++ne;
            } else if (flavour1 == Particle::Muon) {
                if (ne + nm == 0) {
                    std::swap(def.leg[0], def.leg[1]);
                }
                ++nm;
            } else if (flavour1 != Particle::Photon) {
                success = false;
            }
            if (def.leg[2] != 0) {
                auto flavour2 = associatedLeptonFlavour(def.leg[2], &success);
                if (flavour2 == Particle::Electron) {
                    if (ne == 0) {
                        std::swap(def.leg[0], def.leg[2]);
                    } else if (ne == 1) {
                        std::swap(def.leg[1], def.leg[2]);
                    }
                    ++ne;
                } else if (flavour2 == Particle::Muon) {
                    if (ne + nm == 0) {
                        std::swap(def.leg[0], def.leg[2]);
                    } else if ((ne + nm) == 1) {
                        std::swap(def.leg[1], def.leg[2]);
                    }
                    ++nm;
                } else if (flavour2 != Particle::Photon) {
                    success = false;
                }
                if (ne + nm == 0 || ne == 3 || nm == 3) /// single-flavour trilepton triggers
                {
                    // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
                    setNonMixed3LType(&def, (ne != 0 ? TT_ELECTRON_FLAG : nm != 0 ? TT_MUON_FLAG
                                                                                  : TT_PHOTON_FLAG));
                } else /// mixed-flavour trilepton triggers
                {
                    const bool sym = (def.leg[0] == def.leg[1] || def.leg[1] == def.leg[2]);
                    if (ne == 2) {
                        // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
                        def.type = nm != 0 ? (sym ? TT_2E_MU_SYM : TT_2E_MU_ASYM) : (sym ? TT_2E_G_SYM : TT_2E_G_ASYM);
                    } else if (nm == 2) {
                        // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
                        def.type = ne != 0 ? (sym ? TT_E_2MU_SYM : TT_E_2MU_ASYM) : (sym ? TT_2MU_G_SYM : TT_2MU_G_ASYM);
                    } else if (ne + nm == 1) {
                        // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
                        def.type = ne != 0 ? (sym ? TT_E_2G_SYM : TT_E_2G_ASYM) : (sym ? TT_MU_2G_SYM : TT_MU_2G_ASYM);
                    } else {
                        success = false;
                    }
                }
            } else /// dilepton triggers
            {
                if (ne == 2) {
                    def.type = (def.leg[0] == def.leg[1]) ? TT_2E_SYM : TT_2E_ASYM;
                } else if (nm == 2) {
                    def.type = (def.leg[0] == def.leg[1]) ? TT_2MU_SYM : TT_2MU_ASYM;
                } else if (ne + nm == 0) {
                    def.type = (def.leg[0] == def.leg[1]) ? TT_2G_SYM : TT_2G_ASYM;
                } else if (ne == 1 && nm == 1) {
                    def.type = TT_E_MU;
                } else if (ne == 1) {
                    def.type = TT_E_G;
                } else if (nm == 1) {
                    def.type = TT_MU_G;
                }
            }
        } else { /// single lepton triggers
                 // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
            def.type = ne != 0 ? TT_SINGLE_E : nm != 0 ? TT_SINGLE_MU
                                                       : TT_SINGLE_G;
        }
        if (!success || def.type == TT_UNKNOWN) {
            std::cerr << "Configuration issue for trigger " << triggerName << '\n';
            success = false;
        }
    }
    return success;
}

bool ImportData::importThresholds(const std::map<std::string, std::string> &overridenThresholds)
{
    m_triggerThresholds.clear();
    std::vector<std::string> config;
    if (!readDataFile("Thresholds.cfg", &config)) {
        return false;
    }
    std::stringstream ss;
    std::string leg;
    std::string unit;
    float pt{NAN};
    bool success = true;
    for (auto &line : config) {
        ss.clear();
        ss.str(line);
        if (ss >> leg >> pt >> unit) {
            const size_t h = (*m_hasher)(leg);
            m_dictionary->emplace(h, leg);
            if (unit == "GeV") {
                pt /= Units::GeV;
            } else if (unit != "MeV") {
                std::cerr << "Unable to import pT threshold for leg \"" << leg << "\" (missing unit)\n";
                success = false;
            }
            m_triggerThresholds[h] = pt;
        } else {
            std::cerr << "Unable to import pT threshold for leg \"" << leg << '"' << '\n';
            success = false;
        }
    }
    if (!success) {
        m_triggerThresholds.clear();
        return false;
    }

    /// Override thresholds if requested
    bool belowRecommended = false;
    for (const auto &kv : overridenThresholds) {
        auto itr = m_triggerThresholds.find((*m_hasher)(kv.first));
        if (itr != m_triggerThresholds.end()) {
            float pt = 0.;
            try {
                pt = std::stof(kv.second);
            } catch (...) {
                std::cerr << "Unable to convert threshold argument \"" << kv.second << "\" to floating-point value\n";
                success = false;
                continue;
            }
            if (pt < itr->second) {
                belowRecommended = true;
            }
            itr->second = pt;
        } else {
            std::cerr << "Can't override threshold for unknown trigger leg " << kv.first << '\n';
            success = false;
        }
    }
    if (belowRecommended) {
        std::cerr << "Warning: Tool configured to use trigger thresholds below those recommended!\n";
    }
    return success;
}

bool ImportData::importPeriods()
{
    m_dataPeriods.clear();
    std::vector<std::string> config;
    if (!readDataFile("DataPeriods.cfg", &config)) {
        return false;
    }
    std::stringstream ss;
    std::string key;
    std::pair<uint32_t, uint32_t> runs;
    for (auto &line : config) {
        ss.clear();
        ss.str(line);
        ss >> key >> runs.first >> runs.second;
        if (ss.fail()) {
            m_dataPeriods.clear();
            return false;
        }
        m_dataPeriods.emplace(key, runs);
    }
    return true;
}

bool ImportData::importHierarchies()
{
    if (m_triggerThresholds.empty() && !importThresholds()) {
        return false;
    }
    m_hierarchyMeta.clear();
    m_hierarchyData.clear();
    std::vector<std::string> config;
    if (!readDataFile("Hierarchies.cfg", &config)) {
        return false;
    }
    std::stringstream ss;
    std::string token;
    std::string unit;
    std::map<size_t, std::vector<size_t>> aliases;
    for (auto &line : config) {
        bool success = true;
        ss.clear();
        ss.str(line);
        if (line[0] == '[') {
            auto &meta = *m_hierarchyMeta.emplace(m_hierarchyMeta.end(), Hierarchy{.offset = m_hierarchyData.size(), .nLegs = 0, .minPt = 0., .maxPt = FLT_MAX});
            if (line[1] == '-' && line[2] == ']') {
                ss.ignore(3);
            } else {
                char sep = '-';
                if (line[1] == '>') {
                    ss.ignore(2) >> meta.minPt >> unit;
                } else if (line[1] == '<') {
                    ss.ignore(2) >> meta.maxPt >> unit;
                } else {
                    ss.ignore(1) >> meta.minPt >> sep >> meta.maxPt >> unit;
                }
                if (!ss || sep != '-' || (unit != "GeV]" && unit != "MeV]")) {
                    std::cerr << "Unable to parse pT restrictions in Hierarchies.cfg\n";
                    success = false;
                }
                if (unit == "GeV]") {
                    meta.minPt /= Units::GeV;
                    if (meta.maxPt < FLT_MAX) {
                        meta.maxPt *= Units::GeV;
                    }
                }
            }
            while (ss >> token) {
                const size_t h = (*m_hasher)(token);
                auto itr = aliases.find(h);
                if (itr == aliases.end()) {
                    if (!m_triggerThresholds.contains(h)) {
                        std::cerr << "Unknown trigger leg '" << token << "' found in Hierarchies.cfg\n";
                        success = false;
                    }
                    m_dictionary->emplace(h, token);
                    m_hierarchyData.push_back(h);
                } else {
                    m_hierarchyData.insert(m_hierarchyData.end(), itr->second.begin(), itr->second.end());
                }
                if ((ss >> token) && (token != ">")) {
                    success = false;
                }
            }
            meta.nLegs = m_hierarchyData.size() - meta.offset;
            success = success && meta.nLegs != 0;
        } else {
            ss >> token;
            auto &legs = aliases[(*m_hasher)(token)];
            if (ss >> token && token == ":=") {
                legs.clear();
                while (ss >> token) {
                    const size_t h = (*m_hasher)(token);
                    m_dictionary->emplace(h, token);
                    legs.push_back(h);
                    if (!m_triggerThresholds.contains(h)) {
                        std::cerr << "Unknown trigger leg '" << token << "' found in Hierarchies.cfg\n";
                        success = false;
                    }
                    if ((ss >> token) && (token != ">")) {
                        success = false;
                    }
                }
                success = success && !legs.empty();
            } else {
                success = false;
            }
        }
        if (!success) {
            std::cerr << "Failed parsing line from Hierarchies.cfg:\n"
                      << line << '\n';
            m_hierarchyMeta.clear();
            m_hierarchyData.clear();
            return false;
        }
    }
    return true;
}

bool ImportData::getPeriodBoundaries(const std::string &period, std::pair<uint32_t, uint32_t> *boundaries)
{
    // First possibility: a defined period keyword
    auto itr = m_dataPeriods.find(period);
    if (itr != m_dataPeriods.end()) {
        *boundaries = itr->second;
        return true;
    }
    // Otherwise it's a '-'-separated range
    auto sep = period.find_first_of('-');
    if (sep != std::string::npos) {
        const std::string kwMin = period.substr(0, sep);
        const std::string kwMax = period.substr(sep + 1);
        // Second possibility: a range of defined period keywords
        auto itrMin = m_dataPeriods.find(kwMin);
        auto itrMax = m_dataPeriods.find(kwMax);
        if (itrMin != m_dataPeriods.end() && itrMax != m_dataPeriods.end()) {
            *boundaries = std::minmax({itrMin->second.first, itrMax->second.first, itrMin->second.second, itrMax->second.second});
            return true;
        }
        // Third possibility: a range of run numbers
        try {
            *boundaries = std::minmax(std::stoi(kwMin), std::stoi(kwMax));
            return true;
        } catch (...) { // NOLINT(bugprone-empty-catch)
        }
    }
    std::cerr << "Unable to understand the period/range " << period << '\n';
    return false;
}

Particle::Type ImportData::associatedLeptonFlavour(const std::string &leg, bool *success)
{
    // note: 'success' is not set to 'true', only downgraded to 'false' if needed
    if (leg.length() >= 2 && leg[0] == 'e' && leg[1] >= '1' && leg[1] <= '9') {
        return Particle::Electron;
    }
    if (leg.length() >= 3 && leg[0] == 'm' && leg[1] == 'u' && leg[2] >= '1' && leg[2] <= '9') {
        return Particle::Muon;
    }
    if (leg.length() >= 3 && leg[0] == 'g' && leg[1] >= '1' && leg[1] <= '9') {
        return Particle::Photon;
    }
    *success = false;
    return Particle::Other;
}

Particle::Type ImportData::associatedLeptonFlavour(size_t leg, bool *success)
{
    // note: 'success' is not set to 'true', only downgraded to 'false' if needed
    auto itr = m_dictionary->find(leg);
    if (itr != m_dictionary->end()) {
        return associatedLeptonFlavour(itr->second, success);
    }
    *success = false;
    return Particle::Other;
}

std::vector<TrigDef> ImportData::parseTriggerString(const std::string &triggerString, bool *success)
{
    std::string s = removeWhitespaces(triggerString);
    if (s.find("|||") != std::string::npos) {
        std::cerr << "Invalid format for the trigger combination '" << triggerString << "'\n";
        *success = false;
        return {};
    }
    /// Replace all || by |
    while (true) {
        auto i = s.find("||");
        if (i == std::string::npos) {
            break;
        }
        s.replace(i, 1, "");
    }
    if (s.empty() || s == "|") {
        std::cerr << "Invalid format for the trigger combination '" << triggerString << "'\n";
        *success = false;
        return {};
    }
    std::vector<TrigDef> triggers;
    std::set<size_t> hashes;
    std::stringstream ss(s);
    while (std::getline(ss, s, '|')) {
        const size_t trig = (*m_hasher)(s);

        auto itr = m_triggerDefs.find(trig);
        if (itr == m_triggerDefs.end()) {
            std::cerr << "Unknown trigger '" << s << "' found while parsing trigger combination\n";
            *success = false;
            return {};
        }
        if (!hashes.insert(trig).second) {
            std::cerr << "The trigger '" << s << "' is present more than once in the combination\n";
            *success = false;
            return {};
        }
        triggers.push_back(itr->second);
    }
    *success = *success && !triggers.empty();
    return triggers;
}

bool ImportData::adaptTriggerListForTriggerMatching(std::vector<TrigDef> *triggers)
{
    /// This essentially splits _OR_ single lepton triggers into independent items
    std::set<size_t> extraItems; /// to prevent duplicates
    std::vector<TrigDef> updatedTriggers;
    for (auto &trig : *triggers) {
        auto &name = m_dictionary->at(trig.name);
        size_t pos = 0;
        size_t len = name.find("_OR_");
        if (len == std::string::npos) {
            updatedTriggers.emplace_back(trig);
            continue;
        }
        while (true) {
            const std::string item = name.substr(pos, len);
            auto h = (*m_hasher)(item);
            auto def = m_triggerDefs.find(h);
            if (def == m_triggerDefs.end()) {
                std::cerr << "while listing triggers for trigger matching; trigger \"" << item << "\" extracted from \"" << name << "\" is not recognized\n";
                return false;
            }
            if (extraItems.emplace(h).second) {
                updatedTriggers.emplace_back(def->second);
            }
            if (len == std::string::npos) {
                break;
            }
            pos += len + 4;
            len = name.find("_OR_", pos);
            if (len != std::string::npos) {
                len -= pos;
            }
        }
    }
    triggers->swap(updatedTriggers);
    return true;
}

} // namespace TNAnalysis::Trigger
