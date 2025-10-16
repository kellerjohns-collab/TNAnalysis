#ifndef TN_TRUTHMUONREADER_
#define TN_TRUTHMUONREADER_

#include "fill/readers/TruthParticleReader.h"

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
class TruthJetReader;

class TruthMuonReader final : public TruthParticleReader
{
public:
    TruthMuonReader(TruthJetReader *truthJetReader,
                    ConfigManager *config,
                    SampleInfoManager *sampleInfo,
                    SystematicsManager *systematics);

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    size_t process() final;

    [[nodiscard]] bool fromBSM(size_t index) const { return t_mu_truthFromBSM != nullptr ? t_mu_truthFromBSM->at(index) == 1 : false; }
    [[nodiscard]] bool fromHadron(size_t index) const { return t_mu_truthFromHadron != nullptr ? t_mu_truthFromHadron->at(index) == 1 : false; }
    [[nodiscard]] bool fromTau(size_t index) const { return t_mu_truthFromTau != nullptr ? t_mu_truthFromTau->at(index) == 1 : false; }

private:
    [[nodiscard]] bool isPrompt(size_t index) const final;

    TruthJetReader *_truthJetReader{};

    // TTree branches (prefixed with t_)
    std::vector<int> *t_mu_truthClassification{},
        *t_mu_truthIsPrompt{},
        *t_mu_truthFromBSM{},
        *t_mu_truthFromHadron{},
        *t_mu_truthFromTau{};
};

} // namespace TNAnalysis

#endif // TN_TRUTHMUONREADER_
