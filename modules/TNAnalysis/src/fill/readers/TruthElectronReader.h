#ifndef TN_TRUTHELECTRONREADER_
#define TN_TRUTHELECTRONREADER_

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

class TruthElectronReader final : public TruthParticleReader
{
public:
    TruthElectronReader(TruthJetReader *truthJetReader,
                        ConfigManager *config,
                        SampleInfoManager *sampleInfo,
                        SystematicsManager *systematics);

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    size_t process() final;

    [[nodiscard]] bool fromBSM(size_t index) const { return t_el_truthFromBSM != nullptr ? t_el_truthFromBSM->at(index) == 1 : false; }
    [[nodiscard]] bool fromHadron(size_t index) const { return t_el_truthFromHadron != nullptr ? t_el_truthFromHadron->at(index) == 1 : false; }
    [[nodiscard]] bool fromTau(size_t index) const { return t_el_truthFromTau != nullptr ? t_el_truthFromTau->at(index) == 1 : false; }

private:
    [[nodiscard]] bool isPrompt(size_t index) const final;

    TruthJetReader *_truthJetReader{};

    // TTree branches (prefixed with t_)
    std::vector<int> *t_el_truthClassification{},
        *t_el_truthIsPrompt{},
        *t_el_truthFromBSM{},
        *t_el_truthFromHadron{},
        *t_el_truthFromTau{};
};

} // namespace TNAnalysis

#endif // TN_TRUTHELECTRONREADER_
