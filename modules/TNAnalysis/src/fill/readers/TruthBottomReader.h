#ifndef TN_TRUTHBOTTOMREADER_
#define TN_TRUTHBOTTOMREADER_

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

class TruthBottomReader final : public BaseReader
{
public:
    TruthBottomReader(ConfigManager *config,
                      SampleInfoManager *sampleInfo,
                      SystematicsManager *systematics)
        : BaseReader(config, sampleInfo, systematics) {}
    TruthBottomReader(const TruthBottomReader &reader) = delete;
    TruthBottomReader &operator=(const TruthBottomReader &q) = delete;
    ~TruthBottomReader() final = default;

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    bool process();

    [[nodiscard]] const std::vector<LorentzChargeVector> &vectorsBottoms() const { return _vectors; }

private:
    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;

    // TTree branches (prefixed with t_)
    std::vector<float> *t_truthBottom_m{}, *t_truthBottom_pt{}, *t_truthBottom_eta{}, *t_truthBottom_phi{}, *t_truthBottom_charge{};

    std::vector<LorentzChargeVector> _vectors;
    std::vector<size_t> _bottoms;
    std::vector<size_t> _bottoms_bar;
};

} // namespace TNAnalysis

#endif // TN_TRUTHBOTTOMREADER_
