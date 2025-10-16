#ifndef TN_TRIGGERREADER_
#define TN_TRIGGERREADER_

#include "common/LorentzChargeVector.h"
#include "common/Triggers.h"
#include "common/enums/Particles.h"
#include "fill/readers/BaseReader.h"
#include "fill/trigger/ScaleFactorTool.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class TBranch;
class TChain;
class TTree;

namespace TNAnalysis
{

class ConfigManager;
class ElectronReader;
class MuonReader;
class TauReader;
class SampleInfoManager;
class SystematicsManager;

class TriggerReader final : public BaseReader
{
public:
    TriggerReader(ElectronReader *electronReader,
                  MuonReader *muonReader,
                  TauReader *tauReader,
                  ConfigManager *config,
                  SampleInfoManager *sampleInfo,
                  SystematicsManager *systematics);
    TriggerReader(const TriggerReader &reader) = delete;
    TriggerReader &operator=(const TriggerReader &q) = delete;
    ~TriggerReader() final = default;

    [[nodiscard]] Trigger::ScaleFactorTool *scaleFactorTool() { return _sfTool.get(); }

    void setBranches(TChain *chain,
                     std::vector<TBranch *> *branches) final;
    void setPreselectionBranches(TTree *tree) final;

    void setRunNumber(uint32_t runNumber);

    void getEfficiencyMC(const std::string &trigger,
                         Particle::Type particle,
                         size_t index,
                         double *efficiency) const;
    void getEfficiencyData(const std::string &trigger,
                           Particle::Type particle,
                           size_t index,
                           double *efficiency) const;

    void configure(Trigger::Type type);
    bool validate();
    bool match(const std::vector<size_t> &electrons,
               const std::vector<size_t> &muons,
               const std::vector<size_t> &taus,
               double *weight = nullptr,
               bool dataUnprescale = false) const;

private:
    [[nodiscard]] LorentzChargeVector createVector(size_t index) const final;

    Trigger::Type _currentType{Trigger::Unknown};
    std::vector<Trigger::RunInfo> _currentTriggers;

    uint32_t _runNumber{};

    ElectronReader *_electronReader;
    MuonReader *_muonReader;
    // TauReader *_tauReader;

    std::unique_ptr<Trigger::ScaleFactorTool> _sfTool;

    // TTree branches (prefixed with t_)
    std::unordered_map<std::string, bool> t_trigPassedMap;
    std::unordered_map<std::string, float> t_triggerPrescalesLumiMap;
    std::unordered_map<std::string, std::vector<bool> *> t_el_trigMatchMap;
    std::unordered_map<std::string, std::vector<bool> *> t_mu_trigMatchMap;
    std::unordered_map<std::string, std::vector<std::pair<uint8_t, uint8_t>> *> t_trigMatchMapDilep;
    std::unordered_map<std::string, char> t_GRLPassedMap;

    // Scale factors
    std::vector<float> *t_el_effSF_Trig_SINGLE_E{},
        *t_el_effMC_Trig_SINGLE_E{},
        *t_el_effSF_Trig_DI_E{},
        *t_el_effMC_Trig_DI_E{},
        *t_el_effSF_Trig_DI_E_LOW{},
        *t_el_effMC_Trig_DI_E_LOW{},
        *t_el_effSF_Trig_MULTI_E_e17{},
        *t_el_effMC_Trig_MULTI_E_e17{},
        *t_mu_effData_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40{},
        *t_mu_effData_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40_HighPt{},
        *t_mu_effMC_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40{},
        *t_mu_effMC_Trig_HLT_mu20_iloose_L1MU15_OR_HLT_mu40_HighPt{},
        *t_mu_effData_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50{},
        *t_mu_effData_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50_HighPt{},
        *t_mu_effMC_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50{},
        *t_mu_effMC_Trig_HLT_mu26_ivarmedium_OR_HLT_mu50_HighPt{},
        *t_mu_effData_Trig_HLT_mu14{},
        *t_mu_effData_Trig_HLT_mu14_HighPt{},
        *t_mu_effMC_Trig_HLT_mu14{},
        *t_mu_effMC_Trig_HLT_mu14_HighPt{},
        *t_mu_effData_Trig_HLT_mu18{},
        *t_mu_effData_Trig_HLT_mu18_HighPt{},
        *t_mu_effMC_Trig_HLT_mu18{},
        *t_mu_effMC_Trig_HLT_mu18_HighPt{},
        *t_mu_effData_Trig_HLT_mu22{},
        *t_mu_effData_Trig_HLT_mu22_HighPt{},
        *t_mu_effMC_Trig_HLT_mu22{},
        *t_mu_effMC_Trig_HLT_mu22_HighPt{},
        *t_mu_effData_Trig_HLT_mu8noL1{},
        *t_mu_effData_Trig_HLT_mu8noL1_HighPt{},
        *t_mu_effMC_Trig_HLT_mu8noL1{},
        *t_mu_effMC_Trig_HLT_mu8noL1_HighPt{};
};

} // namespace TNAnalysis

#endif // TN_TRIGGERREADER_
