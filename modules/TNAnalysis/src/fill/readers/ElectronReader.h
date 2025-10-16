#ifndef TN_ELECTRONREADER_
#define TN_ELECTRONREADER_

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

class ElectronReader final : public LeptonReader
{
public:
    ElectronReader(METReader *metReader,
                   ConfigManager *config,
                   SampleInfoManager *sampleInfo,
                   SystematicsManager *systematics);
    ElectronReader(const ElectronReader &reader) = delete;
    ElectronReader &operator=(const ElectronReader &q) = delete;
    ~ElectronReader() final;

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    size_t groupAndCount(bool onlyTrueLeptons) final;
    double process(Selection::Type selection) final;

    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;

    [[nodiscard]] double pt(size_t index) const { return t_el_pt->at(index) * Units::GeV; }
    [[nodiscard]] double caloClusterEta(size_t index) const { return t_el_caloCluster_eta->at(index); }
    [[nodiscard]] bool fromBSM(size_t index) const { return t_el_truthFromBSM != nullptr ? t_el_truthFromBSM->at(index) == 1 : false; }
    [[nodiscard]] bool fromHadron(size_t index) const { return t_el_truthFromHadron != nullptr ? t_el_truthFromHadron->at(index) == 1 : false; }
    [[nodiscard]] bool fromTau(size_t index) const { return t_el_truthFromTau != nullptr ? t_el_truthFromTau->at(index) == 1 : false; }

private:
    [[nodiscard]] IFF::Type particleType(size_t index) const final;
    [[nodiscard]] bool isPrompt(size_t index) const final;

    [[nodiscard]] std::string selectionSuffix();

    METReader *_metReader{};

    // TTree branches (prefixed with t_)
    std::vector<bool> *t_el_selected{};
    std::vector<float> *t_el_charge{},
        *t_el_pt{}, *t_el_eta{}, *t_el_caloCluster_eta{}, *t_el_phi{};
    std::vector<int> *t_el_idTight{}, *t_el_isIsolated{},
        *t_el_passesECIDS{},
        *t_el_truthClassification{},
        *t_el_truthIsPrompt{},
        *t_el_truthSignal{},
        *t_el_truthFromBSM{},
        *t_el_truthFromHadron{},
        *t_el_truthFromTau{};
    std::vector<float> *t_el_effSF_Isol{},
        *t_el_effSF_PID{},
        *t_el_effSF_Reco{},
        *t_el_effSF_Chflip{},
        *t_el_effSF_ECIDS{};
    // Preselection
    gsl::owner<std::vector<int> *> t_el_type{};
};

} // namespace TNAnalysis

#endif // TN_ELECTRONREADER_
