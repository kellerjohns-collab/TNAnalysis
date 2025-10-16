#ifndef TN_TRILEPTONFILL_
#define TN_TRILEPTONFILL_

#include "fill/mode/MultiLeptonFill.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class TriLeptonFill : public MultiLeptonFill
{
public:
    TriLeptonFill(ConfigManager *config,
                  SampleInfoManager *sampleInfo,
                  SystematicsManager *systematics,
                  std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_TRILEPTONFILL_
