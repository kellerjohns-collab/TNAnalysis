#ifndef TN_LEPTONREADER_
#define TN_LEPTONREADER_

#include "common/LorentzChargeVector.h"
#include "common/enums/Particles.h"
#include "fill/readers/BaseReader.h"
#include "fill/readers/LeptonReaderBase.h"

#include <cstddef>
#include <vector>

class TBranch;
class TChain;
class TTree;

namespace TNAnalysis
{

class ConfigManager;
class FakesManager;
class SampleInfoManager;
class SystematicsManager;

class LeptonReader : public BaseReader, protected LeptonReaderBase
{
public:
    LeptonReader(ConfigManager *config,
                 SampleInfoManager *sampleInfo,
                 SystematicsManager *systematics)
        : BaseReader(config, sampleInfo, systematics) {}

    void setFakesManager(const FakesManager *manager) { _fakesManager = manager; }
    [[nodiscard]] const FakesManager *fakesManager() const { return _fakesManager; }

    virtual size_t groupAndCount(bool onlyTrueLeptons) = 0;
    virtual double process(Selection::Type selection) = 0;

    [[nodiscard]] const std::vector<LorentzChargeVector> &vectorsTight() const { return _tight_v; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &vectorsStrictlyLoose() const { return _strictlyLoose_v; }

    [[nodiscard]] const std::vector<size_t> &tight() const { return _tight; }
    [[nodiscard]] const std::vector<size_t> &loose() const { return _loose; }
    [[nodiscard]] const std::vector<size_t> &strictlyLoose() const { return _strictlyLoose; }

    [[nodiscard]] const std::vector<IFF::Type> &tightFakes() const { return _tight_fakes; }
    [[nodiscard]] const std::vector<IFF::Type> &looseFakes() const { return _loose_fakes; }

private:
    [[nodiscard]] virtual IFF::Type particleType(size_t index) const = 0;
    [[nodiscard]] virtual bool isPrompt(size_t index) const = 0;

    const FakesManager *_fakesManager{};
};

} // namespace TNAnalysis

#endif // TN_LEPTONREADER_
