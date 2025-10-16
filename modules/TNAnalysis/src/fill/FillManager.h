#ifndef TN_FILLMANAGER_
#define TN_FILLMANAGER_

#include <memory>

class TChain;
namespace TNAnalysis
{

class ConfigManager;
class FillAlgorithm;
class SampleInfoManager;
class SystematicsManager;

class FillManager
{
public:
    FillManager(ConfigManager *config,
                SampleInfoManager *sampleInfo,
                SystematicsManager *systematics,
                std::unique_ptr<TChain> chain);
    ~FillManager();

    FillManager(const FillManager &alg) = delete;
    FillManager &operator=(const FillManager &alg) = delete;

    [[nodiscard]] const std::unique_ptr<FillAlgorithm> &algorithm() const { return _algorithm; }

private:
    std::unique_ptr<FillAlgorithm> _algorithm;
};

} // namespace TNAnalysis

#endif // TN_FILLMANAGER_
