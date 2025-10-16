#ifndef TN_FAKEMUONCLOSURETPFILL_
#define TN_FAKEMUONCLOSURETPFILL_

#include "fill/FillAlgorithm.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class FakeMuonClosureTPFill : public FillAlgorithm
{
public:
    FakeMuonClosureTPFill(ConfigManager *config,
                          SampleInfoManager *sampleInfo,
                          SystematicsManager *systematics,
                          std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;
};

} // namespace TNAnalysis

#endif // TN_FAKEMUONCLOSURETPFILL_
