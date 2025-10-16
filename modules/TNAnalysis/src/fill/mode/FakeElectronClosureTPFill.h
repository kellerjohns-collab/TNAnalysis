#ifndef TN_FAKEELECTRONCLOSURETPFILL_
#define TN_FAKEELECTRONCLOSURETPFILL_

#include "fill/FillAlgorithm.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class FakeElectronClosureTPFill : public FillAlgorithm
{
public:
    FakeElectronClosureTPFill(ConfigManager *config,
                              SampleInfoManager *sampleInfo,
                              SystematicsManager *systematics,
                              std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_FAKEELECTRONCLOSURETPFILL_
