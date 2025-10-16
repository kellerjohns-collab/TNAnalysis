#ifndef TN_TRUTHMETREADER_
#define TN_TRUTHMETREADER_

#include "common/LorentzChargeVector.h"
#include "fill/readers/BaseReader.h"

#include <cstddef>
#include <vector>

class TBranch;
class TChain;
class TTree;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class TruthMETReader final : public BaseReader
{
public:
    TruthMETReader(ConfigManager *config,
                   SampleInfoManager *sampleInfo,
                   SystematicsManager *systematics)
        : BaseReader(config, sampleInfo, systematics) {}
    TruthMETReader(const TruthMETReader &reader) = delete;
    TruthMETReader &operator=(const TruthMETReader &q) = delete;
    ~TruthMETReader() final = default;

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    bool process();

    [[nodiscard]] const LorentzChargeVector &vector() const { return _vector; }
    [[nodiscard]] const LorentzChargeVector *vectorPtr() const { return &_vector; }

    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;
    [[nodiscard]] size_t size() const { return t_met->size(); }

private:
    LorentzChargeVector _vector{0, 0, 0, 0, 0};

    // TTree branches (prefixed with t_)
    std::vector<double> *t_met{},
        *t_metPhi{};
};

} // namespace TNAnalysis

#endif // TN_TRUTHMETREADER_
