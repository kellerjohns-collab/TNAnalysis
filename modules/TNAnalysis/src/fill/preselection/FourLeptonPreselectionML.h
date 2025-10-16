#ifndef TN_FOURLEPTONPRESELECTIONML_
#define TN_FOURLEPTONPRESELECTIONML_

#include "fill/preselection/MultiLeptonPreselection.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class FourLeptonPreselectionML : public MultiLeptonPreselection
{
public:
    FourLeptonPreselectionML(ConfigManager *config,
                             SampleInfoManager *sampleInfo,
                             SystematicsManager *systematics,
                             std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_FOURLEPTONPRESELECTIONML_
