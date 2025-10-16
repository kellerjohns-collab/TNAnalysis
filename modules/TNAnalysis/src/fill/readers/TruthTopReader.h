#ifndef TN_TRUTHTOPREADER_
#define TN_TRUTHTOPREADER_

#include "common/LorentzChargeVector.h"
#include "common/SystematicsHelpers.h"
#include "common/enums/Systematics.h"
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
class TTbarNNLOReweighting;

class TruthTopReader final : public BaseReader
{
public:
    TruthTopReader(ConfigManager *config,
                   SampleInfoManager *sampleInfo,
                   SystematicsManager *systematics)
        : BaseReader(config, sampleInfo, systematics) {}
    TruthTopReader(const TruthTopReader &reader) = delete;
    TruthTopReader &operator=(const TruthTopReader &q) = delete;
    ~TruthTopReader() final = default;

    void setTTbarNNLOReweighting(const TTbarNNLOReweighting *ttbarNNLO) { _ttbarNNLOReweighting = ttbarNNLO; }

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    double ttbarNNLOReweighting(const Systematics::Info &sys = Systematics::Info(Systematics::Nominal, ""));

    bool process();

private:
    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;

    std::vector<LorentzChargeVector> _vectors;
    std::vector<size_t> _top;
    std::vector<size_t> _antiTop;

    const TTbarNNLOReweighting *_ttbarNNLOReweighting{};

    // TTree branches (prefixed with t_)
    std::vector<float> *t_truthTop_m{}, *t_truthTop_pt{}, *t_truthTop_eta{}, *t_truthTop_phi{}, *t_truthTop_charge{};
};

} // namespace TNAnalysis

#endif // TN_TRUTHTOPREADER_
