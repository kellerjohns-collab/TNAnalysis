#ifndef TN_MULTILEPTONPRESELECTION_
#define TN_MULTILEPTONPRESELECTION_

#include "fill/FillAlgorithm.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class MultiLeptonPreselection : public FillAlgorithm
{
public:
    MultiLeptonPreselection(ConfigManager *config,
                            SampleInfoManager *sampleInfo,
                            SystematicsManager *systematics,
                            std::unique_ptr<TChain> chain);

protected:
    void processTrueEvent(LeptonChannel::Type channel,
                          double baseWeight,
                          double correctionWeight);
    void processFakeEvent(LeptonChannel::Type channel,
                          double baseWeight,
                          double correctionWeight);
};

} // namespace TNAnalysis

#endif // TN_MULTILEPTONPRESELECTION_
