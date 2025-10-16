#ifndef TN_JETREADER_
#define TN_JETREADER_

#include "common/LorentzChargeVector.h"
#include "common/enums/Config.h"
#include "fill/readers/BaseReader.h"

#include <gsl/pointers>

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class TBranch;
class TChain;
class TTree;

namespace TNAnalysis
{

class ConfigManager;
class EventData;
class SampleInfoManager;
class SystematicsManager;

class JetReader final : public BaseReader
{
public:
    JetReader(ConfigManager *config,
              SampleInfoManager *sampleInfo,
              SystematicsManager *systematics);
    JetReader(const JetReader &reader) = delete;
    JetReader &operator=(const JetReader &q) = delete;
    ~JetReader() final;

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    bool groupAndProcess(double *weight = nullptr);

    [[nodiscard]] const std::vector<LorentzChargeVector> &vectorsLight() const { return _jet_v; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &vectorsB() const { return _bjet_v; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &vectorsC() const { return _cjet_v; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &vectorsHiggsJets() const { return _jet_higgs_v; }
    [[nodiscard]] const std::vector<uint8_t> &charmQuantiles() const { return *t_jet_charm_quantile; }
    [[nodiscard]] const std::vector<size_t> &selectedJets() const { return _jet_passed; }
    [[nodiscard]] const std::vector<size_t> &bJets() const { return _jet_btagged; }
    [[nodiscard]] const std::vector<size_t> &cJets() const { return _jet_ctagged; }
    [[nodiscard]] const std::vector<size_t> &lightJets() const { return _jet_light; }
    [[nodiscard]] const std::vector<size_t> &higgsJets() const { return _jet_higgs; }

    [[nodiscard]] std::vector<LorentzChargeVector> findHadronicW(HadronicWEstimation::Mode mode) const;
    [[nodiscard]] int truthLabel(size_t index) const;
    [[nodiscard]] int flavourLabel(size_t index) const;
    [[nodiscard]] std::vector<double>* tagScores(size_t index) const;
    [[nodiscard]] bool truthWCandidate(size_t i,
                                       size_t j = SIZE_MAX) const;

private:
    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;
    [[nodiscard]] uint8_t computeCharmQuantile(size_t i) const;

    [[nodiscard]] std::string selectionSuffix();

    void findHiggsJets();

    int _continuous{};

    // TTree branches (prefixed with t_)
    std::vector<bool> *t_jet_selected{}, *t_jet_isBJet{};
    std::vector<float> *t_jet_m{}, *t_jet_pt{}, *t_jet_eta{}, *t_jet_phi{}, *t_jet_e{},
        *t_jet_ftag_pb{}, *t_jet_ftag_pc{}, *t_jet_ftag_pu{}, *t_jet_ftag_ptau{};
    std::vector<int> *t_jet_PartonTruthLabelID{}, *t_jet_HadronConeExclTruthLabelID{}, *t_jet_ftag_quantile{};
    float t_JvtEff_SF{}, t_FJvtEff_SF{}, t_FTagEff_SF{};
    // Preselection
    gsl::owner<std::vector<uint8_t> *> t_jet_charm_quantile{};

    std::vector<size_t> _jet_passed;
    std::vector<size_t> _jet_light;
    std::vector<size_t> _jet_btagged;
    std::vector<size_t> _jet_ctagged;
    std::vector<size_t> _jet_higgs;
    std::vector<LorentzChargeVector> _jet_v;
    std::vector<LorentzChargeVector> _bjet_v;
    std::vector<LorentzChargeVector> _cjet_v;
    std::vector<LorentzChargeVector> _jet_higgs_v;
};

} // namespace TNAnalysis

#endif // TN_JETREADER_
