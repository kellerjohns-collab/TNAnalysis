#ifndef TN_SINGLELEPTONFILL_
#define TN_SINGLELEPTONFILL_

#include "fill/mode/MultiLeptonFill.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class SingleLeptonFill : public MultiLeptonFill
{
public:
    SingleLeptonFill(ConfigManager *config,
                     SampleInfoManager *sampleInfo,
                     SystematicsManager *systematics,
                     std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_SINGLELEPTONFILL_
