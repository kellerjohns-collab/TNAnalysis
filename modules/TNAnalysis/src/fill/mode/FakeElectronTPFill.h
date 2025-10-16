#ifndef TN_FAKEELECTRONTPFILL_
#define TN_FAKEELECTRONTPFILL_

#include "fill/FillAlgorithm.h"

#include <memory>

class TChain;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class FakeElectronTPFill : public FillAlgorithm
{
public:
    FakeElectronTPFill(ConfigManager *config,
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

#endif // TN_FAKEELECTRONTPFILL_
