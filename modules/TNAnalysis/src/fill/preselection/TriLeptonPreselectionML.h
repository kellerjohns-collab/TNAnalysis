#ifndef TN_TRILEPTONPRESELECTIONML_
#define TN_TRILEPTONPRESELECTIONML_

#include "fill/preselection/MultiLeptonPreselection.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class TriLeptonPreselectionML : public MultiLeptonPreselection
{
public:
    TriLeptonPreselectionML(ConfigManager *config,
                            SampleInfoManager *sampleInfo,
                            SystematicsManager *systematics,
                            std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_TRILEPTONPRESELECTIONML_
