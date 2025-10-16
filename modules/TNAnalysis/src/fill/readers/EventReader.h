#ifndef TN_EVENTREADER_
#define TN_EVENTREADER_

#include "common/Constants.h"
#include "common/LorentzChargeVector.h"
#include "fill/readers/BaseReader.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

class TBranch;
class TChain;
class TTree;

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

class EventReader final : public BaseReader
{
public:
    EventReader(ConfigManager *config,
                SampleInfoManager *sampleInfo,
                SystematicsManager *systematics);
    EventReader(const EventReader &reader) = delete;
    EventReader &operator=(const EventReader &q) = delete;
    ~EventReader() final = default;

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    [[nodiscard]] uint32_t runNumber() const;
    [[nodiscard]] uint64_t eventNumber() const { return t_eventNumber; }
    double luminosityWeight();
    double truthWeight();
    [[nodiscard]] double MCEventWeight(const std::string &systematics = "");
    [[nodiscard]] uint32_t MCChannelNumber() const { return t_mcChannelNumber; }
    [[nodiscard]] uint32_t MCRunNumber() const { return t_runNumber; }
    [[nodiscard]] float genFiltHT() const { return t_GenFiltHT; }
    [[nodiscard]] float genFiltMET() const { return t_GenFiltMET; }
    [[nodiscard]] char WWClassification() const { return t_WWClasssification; }

    [[nodiscard]] bool acceptEvent() const;
    [[nodiscard]] bool crackVetoCleaning() const { return t_crackVetoCleaning; }

    void setCorrectionWeight(double weight);

    [[nodiscard]] double correctedMu() const
    {
        return runNumber() > RunNumber2017 ? t_actualMuScaled : t_averageMuScaled;
    }

private:
    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;

    // TTree branches (prefixed with t_)
    uint32_t t_runNumber{}, t_randomRunNumber{},
        t_mcChannelNumber{};
    unsigned long long t_eventNumber{}; // NOLINT(google-runtime-int)
    int t_hfClassification{};
    float t_pileupWeight{}, t_generatorWeight{}, t_beamspotWeight{},
        t_averageMuScaled{}, t_actualMuScaled{},
        t_GenFiltHT{-1}, t_GenFiltMET{-1};
    bool t_crackVetoCleaning{};
    char t_WWClasssification{}, t_higgsClassification{};
    // Preselection
    double t_luminosityWeight{}, t_correctionWeight{};
    std::unordered_map<std::string, float> *t_generatorWeightMap{};
    std::unordered_map<std::string, float> t_generatorWeightMapOut;
};

} // namespace TNAnalysis

#endif // TN_EVENTREADER_
