#ifndef TN_HADRONICWPRESELECTIONML_
#define TN_HADRONICWPRESELECTIONML_

#include "fill/FillAlgorithm.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class HadronicWPreselectionML : public FillAlgorithm
{
public:
    HadronicWPreselectionML(ConfigManager *config,
                            SampleInfoManager *sampleInfo,
                            SystematicsManager *systematics,
                            std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;

private:
    void processTrueEvent(LeptonChannel::Type channel,
                          double baseWeight,
                          double correctionWeight);
    void processFakeEvent(LeptonChannel::Type channel,
                          double baseWeight,
                          double correctionWeight);
};

} // namespace TNAnalysis

#endif // TN_HADRONICWPRESELECTIONML_
