#ifndef TN_PHOTONREADER_
#define TN_PHOTONREADER_

#include "common/LorentzChargeVector.h"
#include "common/Units.h"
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

class PhotonReader final : public BaseReader
{
public:
    PhotonReader(ConfigManager *config,
                 SampleInfoManager *sampleInfo,
                 SystematicsManager *systematics);
    PhotonReader(const PhotonReader &reader) = delete;
    PhotonReader &operator=(const PhotonReader &q) = delete;
    ~PhotonReader() final = default;

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;
    [[nodiscard]] std::vector<LorentzChargeVector> vectors() const;
    [[nodiscard]] double pt(size_t index) const { return t_ph_pt->at(index) * Units::GeV; }

private:
    // TTree branches (prefixed with t_)
    std::vector<bool> *t_ph_selected{};
    std::vector<float> *t_ph_pt{}, *t_ph_eta{}, *t_ph_phi{};
    std::vector<int> *t_ph_isIsolated{};
};

} // namespace TNAnalysis

#endif // TN_PHOTONREADER_
