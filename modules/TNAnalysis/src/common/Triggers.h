#ifndef TN_TRIGGERS_
#define TN_TRIGGERS_

#include <cfloat>
#include <climits>
#include <cstdint>
#include <string>
#include <vector>

namespace TNAnalysis::Trigger
{

enum Type : uint8_t {
    SingleLepton,
    DiLepton,
    SingleElectron,
    SingleElectronFakes,
    DiElectron,
    SingleMuon,
    SingleMuonFakes,
    DiMuon,
    DiLeptonElectronMuon,
    DiTau,
    Multijet,
    JetLooseOnly,
    JetAll,
    BJetAll,
    Disabled,
    Unknown
};

struct RunInfo {
    explicit RunInfo(std::vector<std::string> triggers_,
                     uint32_t min_run_ = 0,
                     uint32_t max_run_ = UINT_MAX,
                     double min_pt_ = DBL_MIN,
                     double max_pt_ = DBL_MAX,
                     double prescale_ = -1.0);

    std::vector<std::string> triggers;
    uint32_t min_run;
    uint32_t max_run;
    double min_pt;
    double max_pt;
    double prescale;
};

std::vector<RunInfo> get(Type type, bool legacy = true);
Type type(const std::string &trigger);
const RunInfo *find(const std::vector<RunInfo> &vector,
                    const std::string &trigger,
                    uint32_t runNumber);

} // namespace TNAnalysis::Trigger

#endif // TN_TRIGGERS_
