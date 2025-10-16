#ifndef TN_XSECTIONSCONFIG_
#define TN_XSECTIONSCONFIG_

#include <cstdint>
#include <map>
#include <string>

namespace TNAnalysis
{

class XSectionsConfig
{
public:
    explicit XSectionsConfig(const std::string &file,
                             bool mandatory = true);

    [[nodiscard]] double get(uint32_t dsid) const;

private:
    bool _mandatory;
    std::map<uint32_t, double> _map;
};

} // namespace TNAnalysis

#endif // TN_XSECTIONSCONFIG_
