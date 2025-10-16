#ifndef TN_SAMPLEINFOMANAGER_
#define TN_SAMPLEINFOMANAGER_

#include "common/enums/Particles.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>

class TFile;

namespace TNAnalysis
{

class XSectionsConfig;

class SampleInfoManager
{
public:
    SampleInfoManager(XSectionsConfig *config,
                      TFile *file,
                      bool isMC,
                      const std::string &id);

    [[nodiscard]] bool isTruth() const { return _isTruth; }
    void setTruth(bool truth) { _isTruth = truth; }
    [[nodiscard]] bool isTruthDerivation() const { return _isTruthDerivation; }
    [[nodiscard]] bool isLite() const { return _isLite; }
    void setLite(bool lite) { _isLite = lite; }
    [[nodiscard]] bool isMC() const { return _isMC; }
    [[nodiscard]] bool isFastSim() const { return _isFastSim; }
    [[nodiscard]] bool isSignal() const { return _isSignal; }
    [[nodiscard]] bool isSherpaMC() const { return _isSherpa; }
    [[nodiscard]] bool isTTbar() const { return _isTTbar; }
    [[nodiscard]] bool isTTH() const { return _isTTH; }

    [[nodiscard]] HiggsClassification::Type ttHType() const { return _ttHType; }
    [[nodiscard]] HFClassification::Type hfType() const { return _hfType; }

    [[nodiscard]] const std::vector<float> &signalMasses() const { return _signalMasses; }

    [[nodiscard]] const std::vector<uint32_t> &dsids() const { return _dsids; }

    [[nodiscard]] double totalInitialSumOfWeights() const;
    [[nodiscard]] double totalInitialSumOfSquaredWeights() const;
    [[nodiscard]] double luminosityWeight(uint32_t runNumber,
                                          uint32_t dsid) const;
    [[nodiscard]] double initialSumOfWeightsForSys(uint32_t runNumber,
                                                   uint32_t dsid,
                                                   const std::string &sys) const;

private:
    void loadLuminosityData(TFile *file);
    [[nodiscard]] bool brokenMetadata(uint32_t dsid) const;

    const XSectionsConfig *_config{};
    bool _verbose{};

    bool _isTruth{false};
    bool _isTruthDerivation{false};
    bool _isLite{false};
    bool _isMC{false};
    bool _isFastSim{false};
    bool _isSignal{false};
    bool _isSherpa{false};
    bool _isTTbar{false};
    bool _isTTH{false};
    bool _isBroken{false};

    HiggsClassification::Type _ttHType{HiggsClassification::Unknown};
    HFClassification::Type _hfType{HFClassification::Unknown};

    std::vector<float> _signalMasses;

    std::vector<uint32_t> _dsids;

    std::map<uint32_t, std::map<uint32_t, double>> _luminosityWeightMap;
    std::map<uint32_t, std::map<std::string, double>> _initialSumOfWeightsMap;
    std::map<uint32_t, std::map<std::string, double>> _initialSumOfSquaredWeightsMap;
};

} // namespace TNAnalysis

#endif // TN_SAMPLEINFOMANAGER_
