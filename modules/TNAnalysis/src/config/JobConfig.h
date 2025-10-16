#ifndef TN_JOBCONFIG_
#define TN_JOBCONFIG_

#include "common/Quantity.h"
#include "common/Triggers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/histograms/H1D.h"
#include "common/histograms/H2D.h"
#include "common/histograms/H3D.h"
#include "common/histograms/Source.h"

#include <libs/json.hpp>
using json = nlohmann::json;

#include <cstdint>
#include <memory>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

namespace TNAnalysis
{
class SampleInfoManager;

struct PredictionSet {
    std::string label;
    std::vector<Histograms::Source> samples;
    int16_t colorFill{};
    int16_t colorLine{};
    int16_t widthLine{};
};

struct ModelConfig {
    std::string onnxName;
    std::string modelPath;
    std::string metadataPath;
};

class JobConfig
{
public:
    explicit JobConfig(const std::string &file,
                       Config::Mode mode = Config::Default);

    [[nodiscard]] uint16_t currentJobNumber() const { return _currentJobNumber; }
    void setCurrentJobNumber(uint16_t job) { _currentJobNumber = job; }
    [[nodiscard]] uint64_t eventsPerJob() const { return _eventsPerJob; }
    void setEventsPerJob(uint64_t events) { _eventsPerJob = events; }

    [[nodiscard]] const std::string &label() const { return _label; }
    [[nodiscard]] const std::string &exportId() const { return _exportId; }
    [[nodiscard]] const std::string &exportGroup() const { return _exportGroup; }
    [[nodiscard]] Fill::Mode fillMode() const { return _fillMode; }
    [[nodiscard]] Trigger::Type triggerType() const { return _triggerType; }
    [[nodiscard]] ChargeFlip::Mode chargeFlipMode() const { return _chflipMode; }
    [[nodiscard]] FakeEstimation::Mode fakeEstimationMode() const { return _fakesMode; }
    [[nodiscard]] HadronicWEstimation::Mode hadronicWEstimationMode() const { return _hadronicWEstimationMode; }
    [[nodiscard]] HadronicTopEstimation::Mode hadronicTopEstimationMode() const { return _hadronicTopEstimationMode; }
    [[nodiscard]] HiggsEstimation::Mode higgsEstimationMode() const { return _higgsEstimationMode; }
    [[nodiscard]] TTbarReweighting::Mode ttbarReweightingMode() const { return _ttbarReweightingMode; }
    void setTtbarReweightingMode(TTbarReweighting::Mode mode) { _ttbarReweightingMode = mode; }
    [[nodiscard]] bool ttbarHFForce() const { return _ttbarHFForce; }

    [[nodiscard]] bool signalMC() const { return _signalMC; }
    [[nodiscard]] bool blinded() const { return _blinded; }
    [[nodiscard]] bool normalized() const { return _normalized; }
    [[nodiscard]] bool divideByBinWidth() const { return _divideByBinWidth; }
    [[nodiscard]] int16_t minJets() const { return _minJets; }
    [[nodiscard]] int16_t maxJets() const { return _maxJets; }
    [[nodiscard]] double tagLeptonPtMin() const { return _tagLeptonPtMin; }

    [[nodiscard]] double fakesMaxError() const { return _fakesMaxError; }
    [[nodiscard]] double fakesMaxErrorHighPt() const { return _fakesMaxErrorHighPt; }

    [[nodiscard]] float ratioMin() const { return _ratioMin; }
    [[nodiscard]] float ratioMax() const { return _ratioMax; }
    [[nodiscard]] int ratioDivisions() const { return _ratioDivisions; }
    [[nodiscard]] const std::string &ratioLabel() const { return _ratioLabel; }
    [[nodiscard]] float sysMax() const { return _sysMax; }
    [[nodiscard]] float sysMaxTheory() const { return _sysMaxTheory > 0 ? _sysMaxTheory : _sysMax; }
    [[nodiscard]] bool disableOverflow() const { return _disableOverflow; }

    [[nodiscard]] const std::vector<LeptonChannel::Type> &channels() const { return _channels; }
    [[nodiscard]] const std::vector<Variation> &variations() const { return _variations; };
    [[nodiscard]] const std::vector<Quantity::Type> &quantitiesML() const { return _quantitiesML; }
    [[nodiscard]] const std::vector<std::string> &finalSignals() const { return _finalSignals; }

    [[nodiscard]] const std::vector<std::string> &systematicsFlavourSplit() const { return _systematicsFlavourSplit; }

    [[nodiscard]] const ModelConfig *getBinaryClassifierModelConfig() const { return _binaryClassifierModelConfig.get(); }
    [[nodiscard]] const std::vector<ModelConfig> *getElectronFakesModelConfig() const { return _electronFakesModelConfig.get(); }
    [[nodiscard]] bool useML() const { return _useML; }

    const std::vector<Histograms::H1D> &histograms1D(const std::set<std::string> &suffixes = {},
                                                     bool onlyProvidedSuffixes = false,
                                                     bool onlySystematics = false,
                                                     bool preventDoubleRatio = false);
    const std::vector<Histograms::H2D> &histograms2D(const std::set<std::string> &suffixes = {},
                                                     bool onlyProvidedSuffixes = false,
                                                     bool onlySystematics = false);
    const std::vector<Histograms::H3D> &histograms3D();
    std::vector<Histograms::Source> samples();
    std::vector<Histograms::Source> signals(bool publicOnly = false);
    std::vector<Histograms::Source> recast();
    std::vector<std::pair<std::string, std::vector<PredictionSet>>> predictionSets();
    static Histograms::Source data();

    void filterVariations(const SampleInfoManager *sampleInfo);

    [[nodiscard]] std::string getSampleCustomName(const std::string &sample,
                                                  LeptonChannel::Type channel = LeptonChannel::Unknown) const;
    [[nodiscard]] double getSampleScale(const std::string &sample) const;
    [[nodiscard]] const std::unordered_map<std::string, std::tuple<double, double, bool>> &crossSectionSys() const { return _samplesCrossSectionSys; };

private:
    void parseSamplesRename();
    void parseSamplesScale();
    std::vector<Histograms::Source> parseSamples(const json &list,
                                                 bool primary = false);

    uint16_t _currentJobNumber{};

    std::string _label;
    std::string _exportId;
    std::string _exportGroup;
    uint64_t _eventsPerJob;
    Fill::Mode _fillMode;
    ChargeFlip::Mode _chflipMode;
    FakeEstimation::Mode _fakesMode;
    HadronicWEstimation::Mode _hadronicWEstimationMode;
    HadronicTopEstimation::Mode _hadronicTopEstimationMode;
    HiggsEstimation::Mode _higgsEstimationMode;
    TTbarReweighting::Mode _ttbarReweightingMode;
    bool _ttbarHFForce{};
    Trigger::Type _triggerType;

    bool _signalMC;
    bool _blinded;
    bool _normalized;
    bool _divideByBinWidth;
    int16_t _minJets;
    int16_t _maxJets;
    double _tagLeptonPtMin;

    double _fakesMaxError;
    double _fakesMaxErrorHighPt;

    float _ratioMin;
    float _ratioMax;
    int _ratioDivisions;
    std::string _ratioLabel;
    float _sysMax{};
    float _sysMaxTheory{};
    bool _disableOverflow;

    std::unique_ptr<ModelConfig> _binaryClassifierModelConfig;
    std::unique_ptr<std::vector<ModelConfig>> _electronFakesModelConfig;
    bool _useML{false};

    std::vector<LeptonChannel::Type> _channels;
    std::vector<Variation> _variations;
    std::vector<Histograms::H1D> _histograms1D;
    std::vector<Histograms::H1D> _histograms1DProcessed;
    std::vector<Histograms::H2D> _histograms2D;
    std::vector<Histograms::H2D> _histograms2DProcessed;
    std::vector<Histograms::H3D> _histograms3D;
    std::vector<Histograms::H3D> _histograms3DProcessed;
    std::vector<Quantity::Type> _quantitiesML;
    std::vector<std::string> _finalSignals;

    std::unordered_map<std::string, std::string> _samplesRenameMap;
    std::unordered_map<std::string, std::string> _samplesRestoreMap;
    std::unordered_map<std::string, double> _samplesScaleMap;
    std::unordered_map<std::string, std::tuple<double, double, bool>> _samplesCrossSectionSys;

    std::vector<std::string> _systematicsFlavourSplit;

    json job;
};

} // namespace TNAnalysis

#endif // TN_JOBCONFIG_
