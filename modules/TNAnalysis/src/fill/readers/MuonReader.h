#ifndef TN_MUONREADER_
#define TN_MUONREADER_

#include "common/LorentzChargeVector.h"
#include "common/Units.h"
#include "common/enums/Particles.h"
#include "fill/readers/LeptonReader.h"

#include <gsl/pointers>

#include <cstddef>
#include <string>
#include <vector>

class TBranch;
class TChain;
class TTree;

namespace TNAnalysis
{

class ConfigManager;
class METReader;
class SampleInfoManager;
class SystematicsManager;

class MuonReader final : public LeptonReader
{
public:
    MuonReader(METReader *metReader,
               ConfigManager *config,
               SampleInfoManager *sampleInfo,
               SystematicsManager *systematics);
    MuonReader(const MuonReader &reader) = delete;
    MuonReader &operator=(const MuonReader &q) = delete;
    ~MuonReader() final;

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    size_t groupAndCount(bool onlyTrueLeptons) final;
    double process(Selection::Type selection) final;

    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;

    [[nodiscard]] double pt(size_t index) const { return t_mu_pt->at(index) * Units::GeV; }
    [[nodiscard]] double momentumResolution(size_t index) const { return t_mu_momentum_resolution != nullptr ? t_mu_momentum_resolution->at(index) : 0; }
    [[nodiscard]] bool isBadMuon(size_t index) const;
    [[nodiscard]] bool isHighPt(size_t index) const;
    [[nodiscard]] bool fromBSM(size_t index) const { return t_mu_truthFromBSM != nullptr ? t_mu_truthFromBSM->at(index) == 1 : false; }
    [[nodiscard]] bool fromHadron(size_t index) const { return t_mu_truthFromHadron != nullptr ? t_mu_truthFromHadron->at(index) == 1 : false; }
    [[nodiscard]] bool fromTau(size_t index) const { return t_mu_truthFromTau != nullptr ? t_mu_truthFromTau->at(index) == 1 : false; }

    [[nodiscard]] bool applyBadMuonVeto() const;

private:
    [[nodiscard]] IFF::Type particleType(size_t index) const final;
    [[nodiscard]] bool isPrompt(size_t index) const final;

    [[nodiscard]] std::string selectionSuffix();

    METReader *_metReader;

    // TTree branches (prefixed with t_)
    std::vector<bool> *t_mu_selected{}, *t_mu_isHighPt{},
        *t_mu_isBadMuon{}, *t_mu_isBadMuon_HighPt{};
    std::vector<float> *t_mu_charge{},
        *t_mu_momentum_resolution{},
        *t_mu_pt{}, *t_mu_eta{}, *t_mu_phi{};
    std::vector<int> *t_mu_isIsolated{},
        *t_mu_truthClassification{},
        *t_mu_truthIsPrompt{},
        *t_mu_truthSignal{},
        *t_mu_truthFromBSM{},
        *t_mu_truthFromHadron{},
        *t_mu_truthFromTau{};
    std::vector<float> *t_mu_effSF_Isol{},
        *t_mu_effSF_Reco{}, *t_mu_effSF_Reco_HighPt{},
        *t_mu_effSF_TTVA{},
        *t_mu_effSF_BadMuonVeto_HighPt{};
    // Preselection
    gsl::owner<std::vector<int> *> t_mu_type{};
};

} // namespace TNAnalysis

#endif // TN_MUONREADER_
