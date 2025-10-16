#include "config/ConfigManager.h"

#include "common/enums/Config.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "config/UnfoldingConfig.h"
#include "config/XSectionsConfig.h"

#include <TH1.h>
#include <TROOT.h>

#include <libs/json.hpp>
using json = nlohmann::json;

#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>

namespace TNAnalysis
{

ConfigManager::ConfigManager(const std::string &file,
                             const std::string &xsec,
                             Config::Mode mode)
    : _mode(mode)
{
    // Common global config
    gROOT->SetBatch(true);
    TH1::AddDirectory(false);

    // Read a the JSON config file
    std::ifstream i(file);
    json j;
    i >> j;

    const json id = j["id"];
    if (!id.is_string()) {
        _valid = false;
        return;
    }

    _id = id.get<std::string>();

    try {
        _globalConfig = std::make_unique<GlobalConfig>(file);
        _jobConfig = std::make_unique<JobConfig>(file, mode);
        _unfoldingConfig = std::make_unique<UnfoldingConfig>(file);
        _xsectionsConfig = std::make_unique<XSectionsConfig>(xsec);
    } catch (const std::runtime_error &) {
        _valid = false;
    }
}

ConfigManager::~ConfigManager() = default;

} // namespace TNAnalysis
