#ifndef TN_METREADER_
#define TN_METREADER_

#include "common/LorentzChargeVector.h"
#include "fill/readers/BaseReader.h"

#include <cstddef>
#include <string>
#include <vector>

class TBranch;
class TChain;
class TTree;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class METReader final : public BaseReader
{
public:
    METReader(ConfigManager *config,
              SampleInfoManager *sampleInfo,
              SystematicsManager *systematics)
        : BaseReader(config, sampleInfo, systematics) {}
    METReader(const METReader &reader) = delete;
    METReader &operator=(const METReader &q) = delete;
    ~METReader() final = default;

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    bool process();

    [[nodiscard]] const LorentzChargeVector &vector() const { return _vector; }
    [[nodiscard]] const LorentzChargeVector *vectorPtr() const { return &_vector; }

    [[nodiscard]] double significance() const;

    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;

    [[nodiscard]] size_t size() const;

private:
    [[nodiscard]] std::string selectionSuffix();

    LorentzChargeVector _vector{0, 0, 0, 0, 0};

    // TTree branches (prefixed with t_)
    std::vector<double> *t_legacy_met{},
        *t_legacy_metPhi{},
        *t_legacy_metSignificance{};

    float t_met{},
        t_metPhi{},
        t_metSignificance{};
};

} // namespace TNAnalysis

#endif // TN_METREADER_
