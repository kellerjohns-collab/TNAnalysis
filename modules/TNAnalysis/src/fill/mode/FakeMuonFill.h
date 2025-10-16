#ifndef TN_FAKEMUONFILL_
#define TN_FAKEMUONFILL_

#include "fill/FillAlgorithm.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class FakeMuonFill : public FillAlgorithm
{
public:
    FakeMuonFill(ConfigManager *config,
                 SampleInfoManager *sampleInfo,
                 SystematicsManager *systematics,
                 std::unique_ptr<TChain> chain);

    void init() final;
    void processEvent(double weight) final;

private:
    double _ptMax{};
    double _metMax{};
};

} // namespace TNAnalysis

#endif // TN_FAKEMUONFILL_
