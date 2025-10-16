#ifndef TN_CONFIGMANAGER_
#define TN_CONFIGMANAGER_

#include "common/enums/Config.h"

#include <memory>
#include <string>

namespace TNAnalysis
{

class GlobalConfig;
class JobConfig;
class UnfoldingConfig;
class XSectionsConfig;

class ConfigManager
{
public:
    explicit ConfigManager(const std::string &file,
                           const std::string &xsec = "",
                           Config::Mode mode = Config::Default);
    ~ConfigManager();

    ConfigManager(const ConfigManager &other) = delete;
    ConfigManager &operator=(const ConfigManager &other) = delete;

    [[nodiscard]] bool valid() const { return _valid; }
    [[nodiscard]] const std::string &id() const { return _id; }
    [[nodiscard]] Config::Mode mode() const { return _mode; }

    [[nodiscard]] GlobalConfig *globalConfig() const { return _globalConfig.get(); }
    [[nodiscard]] JobConfig *jobConfig() const { return _jobConfig.get(); }
    [[nodiscard]] UnfoldingConfig *unfolding() const { return _unfoldingConfig.get(); }
    [[nodiscard]] XSectionsConfig *xsections() const { return _xsectionsConfig.get(); }

private:
    bool _valid{true};

    std::string _id;
    Config::Mode _mode;

    std::unique_ptr<GlobalConfig> _globalConfig;
    std::unique_ptr<JobConfig> _jobConfig;
    std::unique_ptr<UnfoldingConfig> _unfoldingConfig;
    std::unique_ptr<XSectionsConfig> _xsectionsConfig;
};

} // namespace TNAnalysis

#endif // TN_CONFIGMANAGER_
