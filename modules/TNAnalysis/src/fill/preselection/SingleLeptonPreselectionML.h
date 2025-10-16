#ifndef TN_SINGLELEPTONPRESELECTIONML_
#define TN_SINGLELEPTONPRESELECTIONML_

#include "fill/preselection/MultiLeptonPreselection.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class SingleLeptonPreselectionML : public MultiLeptonPreselection
{
public:
    SingleLeptonPreselectionML(ConfigManager *config,
                               SampleInfoManager *sampleInfo,
                               SystematicsManager *systematics,
                               std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_SINGLELEPTONPRESELECTIONML_
