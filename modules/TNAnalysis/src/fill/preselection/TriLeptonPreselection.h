#ifndef TN_TRILEPTONPRESELECTION_
#define TN_TRILEPTONPRESELECTION_

#include "fill/preselection/MultiLeptonPreselection.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class TriLeptonPreselection : public MultiLeptonPreselection
{
public:
    TriLeptonPreselection(ConfigManager *config,
                          SampleInfoManager *sampleInfo,
                          SystematicsManager *systematics,
                          std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_TRILEPTONPRESELECTION_
