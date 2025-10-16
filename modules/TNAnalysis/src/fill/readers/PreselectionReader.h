#ifndef TN_PRESELECTIONREADER_
#define TN_PRESELECTIONREADER_

#include "common/LorentzChargeVector.h"
#include "common/Quantity.h"
#include "fill/readers/BaseReader.h"

#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

class TBranch;
class TChain;
class TTree;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class PreselectionReader final : public BaseReader
{
public:
    PreselectionReader(ConfigManager *config,
                       SampleInfoManager *sampleInfo,
                       SystematicsManager *systematics)
        : BaseReader(config, sampleInfo, systematics) {}
    PreselectionReader(const PreselectionReader &reader) = delete;
    PreselectionReader &operator=(const PreselectionReader &q) = delete;
    ~PreselectionReader() final = default;

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    bool setQuantityValue(TTree *tree,
                          Quantity::Type quantity,
                          float value);
    void setRunNumber(TTree *tree,
                      uint32_t value);
    void setEventNumber(TTree *tree,
                        uint64_t value);
    void setEventWeight(TTree *tree,
                        float value);

private:
    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;

    // TTree branches (prefixed with t_)
    std::unordered_map<TTree *, std::unordered_map<Quantity::Type, float>> t_branches;
    // special branches
    std::unordered_map<TTree *, uint32_t> t_runNumber;
    std::unordered_map<TTree *, unsigned long long> t_eventNumber; // NOLINT(google-runtime-int)
    std::unordered_map<TTree *, float> t_eventWeight;
};

} // namespace TNAnalysis

#endif // TN_PRESELECTIONREADER_
