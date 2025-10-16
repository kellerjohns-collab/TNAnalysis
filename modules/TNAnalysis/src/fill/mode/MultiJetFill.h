#ifndef TN_MULTIJETFILL_
#define TN_MULTIJETFILL_

#include "common/enums/Config.h"
#include "fill/FillAlgorithm.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class MultiJetFill : public FillAlgorithm
{
public:
    MultiJetFill(ConfigManager *config,
                 SampleInfoManager *sampleInfo,
                 SystematicsManager *systematics,
                 std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;

private:
    void processMultijetEvent(LeptonChannel::Type channel,
                              double baseWeight);
};

} // namespace TNAnalysis

#endif // TN_MULTIJETFILL_§
