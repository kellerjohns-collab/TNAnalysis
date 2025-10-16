#ifndef TN_SINGLELEPTONPRESELECTION_
#define TN_SINGLELEPTONPRESELECTION_

#include "fill/preselection/MultiLeptonPreselection.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class SingleLeptonPreselection : public MultiLeptonPreselection
{
public:
    SingleLeptonPreselection(ConfigManager *config,
                             SampleInfoManager *sampleInfo,
                             SystematicsManager *systematics,
                             std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_SINGLELEPTONPRESELECTION_
