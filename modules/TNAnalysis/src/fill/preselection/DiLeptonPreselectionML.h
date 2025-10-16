#ifndef TN_DILEPTONPRESELECTIONML_
#define TN_DILEPTONPRESELECTIONML_

#include "fill/preselection/MultiLeptonPreselection.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class DiLeptonPreselectionML : public MultiLeptonPreselection
{
public:
    DiLeptonPreselectionML(ConfigManager *config,
                           SampleInfoManager *sampleInfo,
                           SystematicsManager *systematics,
                           std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_DILEPTONPRESELECTIONML_
