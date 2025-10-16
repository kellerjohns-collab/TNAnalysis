#ifndef TN_FOURLEPTONPRESELECTION_
#define TN_FOURLEPTONPRESELECTION_

#include "fill/preselection/MultiLeptonPreselection.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class FourLeptonPreselection : public MultiLeptonPreselection
{
public:
    FourLeptonPreselection(ConfigManager *config,
                           SampleInfoManager *sampleInfo,
                           SystematicsManager *systematics,
                           std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_FOURLEPTONPRESELECTION_
