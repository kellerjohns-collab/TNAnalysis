#ifndef TN_MULTILEPTONFILL_
#define TN_MULTILEPTONFILL_

#include "common/enums/Config.h"
#include "fill/FillAlgorithm.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class MultiLeptonFill : public FillAlgorithm
{
public:
    MultiLeptonFill(ConfigManager *config,
                    SampleInfoManager *sampleInfo,
                    SystematicsManager *systematics,
                    std::unique_ptr<TChain> chain);

protected:
    void processTrueEvent(LeptonChannel::Type channel,
                          double baseWeight);
    void processFakeEvent(LeptonChannel::Type channel,
                          double baseWeight);
};

} // namespace TNAnalysis

#endif // TN_MULTILEPTONFILL_
