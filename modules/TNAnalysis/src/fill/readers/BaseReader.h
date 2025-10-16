#ifndef TN_BASEREADER_
#define TN_BASEREADER_

#include "common/LorentzChargeVector.h"

#include "common/errors/Exceptions.h"
#include "common/errors/IOError.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"

#include <TBranch.h>
#include <TChain.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <type_traits>
#include <vector>

namespace TNAnalysis
{

class ConfigManager;
class SampleInfoManager;
class SystematicsManager;

template <typename T, typename U = std::remove_pointer_t<std::remove_pointer_t<T>>>
concept PairRequirement = requires {
    typename U::value_type;
    typename U::value_type::first_type;
    typename U::value_type::second_type;
};

class BaseReader
{
public:
    BaseReader(ConfigManager *config,
               SampleInfoManager *sampleInfo,
               SystematicsManager *systematics)
        : _config(config),
          _sampleInfo(sampleInfo),
          _systematics(systematics),
          _isLegacy(config->globalConfig()->isLegacy()) {}
    BaseReader(const BaseReader &reader) = delete;
    BaseReader &operator=(const BaseReader &q) = delete;
    virtual ~BaseReader() = default;

    virtual void setBranches(TChain *chain, std::vector<TBranch *> *branches) = 0;
    virtual void setPreselectionBranches(TTree *tree) = 0;

    [[nodiscard]] const bool &isLegacy() const { return _isLegacy; }

    [[nodiscard]] virtual LorentzChargeVector createVector(size_t index) const = 0;

protected:
    [[nodiscard]] bool preselection() const { return _preselection; }
    void enablePreselection() { _preselection = true; }

    [[nodiscard]] const ConfigManager *config() const { return _config; }
    [[nodiscard]] const SampleInfoManager *sampleInfo() const { return _sampleInfo; }
    double getLuminosityWeight(uint32_t runNumber,
                               uint32_t dsid);
    [[nodiscard]] SystematicsManager *sys() const { return _systematics; }

    template <typename T>
    void enableBranch(TChain *chain,
                      const std::string &name)
        requires(!PairRequirement<T>)
    {
        unsigned int found{};
        chain->SetBranchStatus(name.c_str(), true, &found);
        if (found == 0) {
            throw RuntimeError(name, IOError::InputBranchMissing);
        }
    }

    template <typename T>
    void enableBranch(TChain *chain,
                      const std::string &name)
        requires(PairRequirement<T>)
    {
        unsigned int found{};
        chain->SetBranchStatus((name).c_str(), true, &found);
        if (found == 0) {
            throw RuntimeError(name, IOError::InputBranchMissing);
        }
        chain->SetBranchStatus((name + ".*").c_str(), true, &found);
        if (found == 0) {
            throw RuntimeError(name, IOError::InputBranchMissing);
        }
    }

    template <typename T>
    bool setBranch(TChain *chain,
                   std::vector<TBranch *> *branches,
                   const std::string &name,
                   T var)
    {
        if (!chain->GetBranchStatus(name.c_str())) {
            enableBranch<T>(chain, name);
        }

        TBranch *branch{};
        const int result = chain->SetBranchAddress(name.c_str(), var, &branch);
        if (result != 0 && result != 1) {
            throw RuntimeError(name + "+" + std::to_string(result), IOError::InputBranchMissing);
        }
        branches->push_back(branch);

        return true;
    }

    template <typename T>
    void setPreselectionBranch(TTree *tree,
                               const std::string &name,
                               T var)
    {
        tree->Branch(name.c_str(), var);
    }

private:
    bool _preselection{false};

    const ConfigManager *_config{};
    SampleInfoManager *_sampleInfo{};
    SystematicsManager *_systematics{};

    bool _isLegacy;
};

} // namespace TNAnalysis

#endif // TN_BASEREADER_
