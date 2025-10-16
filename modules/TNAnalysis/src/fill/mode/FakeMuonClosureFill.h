#ifndef TN_FAKEMUONCLOSUREFILL_
#define TN_FAKEMUONCLOSUREFILL_

#include "fill/FillAlgorithm.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class FakeMuonClosureFill : public FillAlgorithm
{
public:
    FakeMuonClosureFill(ConfigManager *config,
                        SampleInfoManager *sampleInfo,
                        SystematicsManager *systematics,
                        std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_FAKEMUONCLOSUREFILL_
