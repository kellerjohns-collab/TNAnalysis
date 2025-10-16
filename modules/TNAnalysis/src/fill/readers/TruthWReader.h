#ifndef TN_TRUTHWREADER_
#define TN_TRUTHWREADER_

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

class TruthWReader final : public BaseReader
{
public:
    TruthWReader(ConfigManager *config,
                 SampleInfoManager *sampleInfo,
                 SystematicsManager *systematics)
        : BaseReader(config, sampleInfo, systematics) {}
    TruthWReader(const TruthWReader &reader) = delete;
    TruthWReader &operator=(const TruthWReader &q) = delete;
    ~TruthWReader() final = default;

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    bool groupAndProcess(double *weight = nullptr);

    [[nodiscard]] const std::vector<LorentzChargeVector> &vectorsHadronicW() const { return _w_hadronic_v; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &vectorsLeptonicW() const { return _w_leptonic_v; }

private:
    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;

    // TTree branches (prefixed with t_)
    std::vector<float> *t_w_m{}, *t_w_pt{}, *t_w_eta{}, *t_w_phi{}, *t_w_charge{};
    std::vector<int> *t_w_leptonicallyDecaying{};

    std::vector<size_t> _w_hadronic;
    std::vector<size_t> _w_leptonic;

    std::vector<LorentzChargeVector> _w_hadronic_v;
    std::vector<LorentzChargeVector> _w_leptonic_v;
};

} // namespace TNAnalysis

#endif // TN_TRUTHWREADER_
