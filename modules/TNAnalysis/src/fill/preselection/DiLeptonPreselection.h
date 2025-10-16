#ifndef TN_DILEPTONPRESELECTION_
#define TN_DILEPTONPRESELECTION_

#include "fill/preselection/MultiLeptonPreselection.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class DiLeptonPreselection : public MultiLeptonPreselection
{
public:
    DiLeptonPreselection(ConfigManager *config,
                         SampleInfoManager *sampleInfo,
                         SystematicsManager *systematics,
                         std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_DILEPTONPRESELECTION_
