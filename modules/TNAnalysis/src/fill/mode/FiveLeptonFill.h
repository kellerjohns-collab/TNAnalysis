#ifndef TN_FIVELEPTONFILL_
#define TN_FIVELEPTONFILL_

#include "fill/mode/MultiLeptonFill.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class FiveLeptonFill : public MultiLeptonFill
{
public:
    FiveLeptonFill(ConfigManager *config,
                   SampleInfoManager *sampleInfo,
                   SystematicsManager *systematics,
                   std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_FIVELEPTONFILL_
