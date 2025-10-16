#ifndef TN_FAKEELECTRONCLOSUREFILL_
#define TN_FAKEELECTRONCLOSUREFILL_

#include "fill/FillAlgorithm.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class FakeElectronClosureFill : public FillAlgorithm
{
public:
    FakeElectronClosureFill(ConfigManager *config,
                            SampleInfoManager *sampleInfo,
                            SystematicsManager *systematics,
                            std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_FAKEELECTRONCLOSUREFILL_
