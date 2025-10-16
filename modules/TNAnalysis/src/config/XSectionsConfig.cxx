#include "config/XSectionsConfig.h"

#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"

#include <libs/json.hpp>
using json = nlohmann::json;

#include <cstdint>
#include <fstream>
#include <map>
#include <string>

namespace TNAnalysis
{

XSectionsConfig::XSectionsConfig(const std::string &file,
                                 bool mandatory)
    : _mandatory(mandatory)
{
    if (file.empty()) {
        return;
    }

    // Read a the JSON config file
    std::ifstream i(file);
    json j;
    i >> j;

    if (!j.is_object()) {
        throw RuntimeError("x-sections", ConfigError::ConfigurationLoadError);
    }

    auto source = j.get<std::map<std::string, double>>();
    for (const auto &[dsid, value] : source) {
        _map.emplace(std::stoi(dsid), value);
    }
}

double XSectionsConfig::get(uint32_t dsid) const
{
    auto it = _map.find(dsid);
    if (it != _map.end()) {
        return it->second;
    }

    if (_mandatory) {
        throw LogicError(std::to_string(dsid), ConfigError::XSectionMissing);
    }

    return -1;
}

} // namespace TNAnalysis
