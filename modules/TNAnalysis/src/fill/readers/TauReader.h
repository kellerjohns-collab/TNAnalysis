#ifndef TN_TAUREADER_
#define TN_TAUREADER_

#include "common/LorentzChargeVector.h"
#include "common/enums/Particles.h"
#include "fill/readers/LeptonReader.h"

#include <gsl/pointers>

#include <cstddef>
#include <string>
#include <vector>

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class TauReader final : public LeptonReader
{
public:
    TauReader(ConfigManager *config,
              SampleInfoManager *sampleInfo,
              SystematicsManager *systematics);
    TauReader(const TauReader &reader) = delete;
    TauReader &operator=(const TauReader &q) = delete;
    ~TauReader() final;

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    size_t groupAndCount(bool onlyTrueLeptons) final;
    double process(Selection::Type selection) final;

    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;

private:
    [[nodiscard]] IFF::Type particleType(size_t index) const final;
    [[nodiscard]] bool isPrompt(size_t index) const final;

    [[nodiscard]] std::string selectionSuffix();

    // TTree branches (prefixed with t_)
    std::vector<bool> *t_tau_selected{};
    std::vector<float> *t_tau_charge{},
        *t_tau_pt{},
        *t_tau_eta{},
        *t_tau_phi{};
    std::vector<int> *t_tau_idLoose{},
        *t_tau_idTight{};
    std::vector<float> *t_tau_effSF_Reco{},
        *t_tau_effSF_ID_loose{},
        *t_tau_effSF_ID_tight{};

    // Preselection
    gsl::owner<std::vector<int> *> t_tau_type{};
};

} // namespace TNAnalysis

#endif // TN_TAUREADER_
