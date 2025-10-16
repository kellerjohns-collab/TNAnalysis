#include "config/JobConfig.h"

#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/QuantityRange.h"
#include "common/Sample.h"
#include "common/Triggers.h"
#include "common/enums/Colors.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "common/enums/Plotting.h"
#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"
#include "common/histograms/Container.h"
#include "common/histograms/H1D.h"
#include "common/histograms/H2D.h"
#include "common/histograms/H3D.h"
#include "common/histograms/Source.h"
#include "fill/SampleInfoManager.h"

#include <TColor.h>

#include <libs/json.hpp>
using json = nlohmann::json;

#include <algorithm>
#include <cfloat>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <memory>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

namespace TNAnalysis
{

JobConfig::JobConfig(const std::string &file,
                     Config::Mode mode)
{
    // Read a the JSON config file
    std::ifstream i(file);
    json j;
    i >> j;

    // global defaults
    json global = j["global"];
    if (!global.is_object()) {
        throw RuntimeError("global", ConfigError::ConfigurationLoadError);
    }

    // job config
    job = j["job"];
    if (!job.is_object()) {
        throw RuntimeError("job", ConfigError::ConfigurationLoadError);
    }

    auto truthMode = static_cast<Truth::Mode>(job["truthMode"].get<int>());

    _label = job["label"].get<std::string>();
    _exportId = job["exportId"].get<std::string>();
    _exportGroup = job["exportGroup"].get<std::string>();

    if (job["eventsPerJob"].get<uint64_t>() != 0) {
        _eventsPerJob = job["eventsPerJob"].get<uint64_t>();
    } else {
        _eventsPerJob = global["eventsPerJob"].get<uint64_t>();
    }

    _fillMode = static_cast<Fill::Mode>(job["fillMode"].get<int>());
    _chflipMode = static_cast<ChargeFlip::Mode>(job["chargeFlipMode"].get<int>());
    if (_fillMode == Fill::SingleLepton || _fillMode == Fill::SingleLeptonPreselection || _fillMode == Fill::SingleLeptonPreselectionML || _fillMode == Fill::HadronicWPreselectionML) {
        _chflipMode = ChargeFlip::Disabled;
    }
    _fakesMode = static_cast<FakeEstimation::Mode>(job["fakeEstimationMode"].get<int>());
    _hadronicWEstimationMode = static_cast<HadronicWEstimation::Mode>(job["hadronicWEstimationMode"].get<int>());
    _hadronicTopEstimationMode = static_cast<HadronicTopEstimation::Mode>(job["hadronicTopEstimationMode"].get<int>());
    _higgsEstimationMode = static_cast<HiggsEstimation::Mode>(job["higgsEstimationMode"].get<int>());
    _ttbarReweightingMode = static_cast<TTbarReweighting::Mode>(job["ttbarReweightingMode"].get<int>());
    if (job.contains("ttbarHFForce")) {
        _ttbarHFForce = job["ttbarHFForce"].get<bool>();
    }
    _triggerType = static_cast<Trigger::Type>(job["triggerType"].get<int>());
    _signalMC = job["signalMC"].get<bool>();
    _blinded = job["blinded"].get<bool>();
    _normalized = job["normalized"].get<bool>();
    _divideByBinWidth = job["divideByBinWidth"].get<bool>();
    _minJets = job["minJets"].get<int16_t>();
    _maxJets = job["maxJets"].get<int16_t>();
    _tagLeptonPtMin = job["tagLeptonPtMin"].get<double>();

    _fakesMaxError = job["fakesMaxError"].get<double>();
    _fakesMaxErrorHighPt = job["fakesMaxErrorHighPt"].get<double>();

    _ratioMin = job["ratioMin"].get<float>();
    _ratioMax = job["ratioMax"].get<float>();
    _ratioDivisions = job["ratioDivisions"].get<int>();
    _ratioLabel = job["ratioLabel"].get<std::string>();
    _sysMax = job["sysMax"].get<float>();
    if (job.contains("sysMaxTheory")) {
        _sysMaxTheory = job["sysMaxTheory"].get<float>();
    }
    _disableOverflow = job["disableOverflow"].get<bool>();

    for (const json &v : job["channels"]) {
        _channels.emplace_back(static_cast<LeptonChannel::Type>(v.get<int>()));
    }

    std::vector<LeptonChannel::Type> fittedChannels;
    for (const json &v : job["fittedChannels"]) {
        fittedChannels.emplace_back(static_cast<LeptonChannel::Type>(v.get<int>()));
    }

    for (const json &v : job["variations"]) {
        for (const LeptonChannel::Type channel : _channels) {
            bool excluded = v["excluded"].get<bool>();
            if (!fittedChannels.empty() && !contains(fittedChannels, channel)) {
                excluded = true;
            }

            _variations.emplace_back(
                !v["id"].is_null() ? v["id"].get<std::string>() : "",
                static_cast<LeptonSign::Type>(v["sign"].get<int>()),
                channel,
                !v["label"].is_null() ? v["label"].get<std::string>() : "",
                false,
                excluded,
                !v["reco_only"].is_null() ? v["reco_only"].get<bool>() : false,
                !v["mc_only"].is_null() ? v["mc_only"].get<bool>() : false);

            if (v.contains("disable_unfolding") && v["disable_unfolding"].get<bool>()) {
                _variations.back().disableUnfolding = true;
            }

            for (const json &r : v["ranges"]) {
                double min{-DBL_MAX};
                double max{DBL_MAX};
                if (r["min"].is_string() && r["min"].get<std::string>() == "-inf") {
                    min = -DBL_MAX;
                } else {
                    min = r["min"].get<double>();
                }
                if (r["max"].is_string() && r["max"].get<std::string>() == "inf") {
                    max = DBL_MAX;
                } else {
                    max = r["max"].get<double>();
                }

                _variations.back().ranges.emplace_back(static_cast<Quantity::Type>(r["quantity"].get<int>()),
                                                       min,
                                                       max,
                                                       r["inversed"].get<bool>(),
                                                       r["optional"].get<bool>(),
                                                       static_cast<Quantity::Type>(r["scale"].get<int>()),
                                                       static_cast<Quantity::Type>(r["constant"].get<double>()));
                std::vector<LeptonChannel::Type> &currentRangeChannels = _variations.back().ranges.back().channels;
                for (const int c : r["channels"].get<std::vector<int>>()) {
                    currentRangeChannels.emplace_back(static_cast<LeptonChannel::Type>(c));
                }
            }

            for (const json &r : v["cutout"]) {
                double min{-DBL_MAX};
                double max{DBL_MAX};
                if (r["min"].is_string() && r["min"].get<std::string>() == "-inf") {
                    min = -DBL_MAX;
                } else {
                    min = r["min"].get<double>();
                }
                if (r["max"].is_string() && r["max"].get<std::string>() == "inf") {
                    max = DBL_MAX;
                } else {
                    max = r["max"].get<double>();
                }

                _variations.back().cutout.emplace_back(static_cast<Quantity::Type>(r["quantity"].get<int>()),
                                                       min,
                                                       max,
                                                       r["inversed"].get<bool>(),
                                                       r["optional"].get<bool>(),
                                                       static_cast<Quantity::Type>(r["scale"].get<int>()),
                                                       static_cast<Quantity::Type>(r["constant"].get<double>()));
                _variations.back().cutout.back().cutout = true;
                std::vector<LeptonChannel::Type> &currentRangeChannels = _variations.back().cutout.back().channels;
                for (const int c : r["channels"].get<std::vector<int>>()) {
                    currentRangeChannels.emplace_back(static_cast<LeptonChannel::Type>(c));
                }
            }

            if (!v["truth_match"].is_null() && v["truth_match"].get<bool>()) {
                std::vector<Quantity::Range> mainRanges = _variations.back().ranges;
                std::vector<Quantity::Range> mainCutout = _variations.back().cutout;
                _variations.emplace_back(
                    !v["id"].is_null() ? v["id"].get<std::string>() : "",
                    static_cast<LeptonSign::Type>(v["sign"].get<int>()),
                    channel,
                    !v["label"].is_null() ? v["label"].get<std::string>() : "",
                    true,
                    excluded,
                    !v["reco_only"].is_null() ? v["reco_only"].get<bool>() : false,
                    !v["mc_only"].is_null() ? v["mc_only"].get<bool>() : false);
                _variations.back().ranges = std::move(mainRanges);
                _variations.back().cutout = std::move(mainCutout);

                if (v.contains("disable_unfolding") && v["disable_unfolding"].get<bool>()) {
                    _variations.back().disableUnfolding = true;
                }
            }
        }
    }

    if (truthMode == Truth::FakeOnly) {
        _histograms1D.emplace_back(Quantity::LeptonClassification, linearScale(IFF::count_size, 0, IFF::count_size));
        _histograms1D.back().ratio = Ratio::Disabled;
        _histograms1D.back().systematics = true;
        _histograms1D.emplace_back(Quantity::LeptonClassification, linearScale(IFF::count_size, 0, IFF::count_size), false, true, "log");
        _histograms1D.back().ratio = Ratio::Disabled;
        _histograms1D.back().systematics = true;
        _histograms1D.emplace_back(Quantity::ElectronClassification, linearScale(IFF::type_size, 0, IFF::type_size));
        _histograms1D.back().ratio = Ratio::Disabled;
        _histograms1D.back().systematics = true;
        _histograms1D.emplace_back(Quantity::ElectronClassification, linearScale(IFF::type_size, 0, IFF::type_size), false, true, "log");
        _histograms1D.back().ratio = Ratio::Disabled;
        _histograms1D.back().systematics = true;
        _histograms1D.emplace_back(Quantity::MuonClassification, linearScale(IFF::type_size, 0, IFF::type_size));
        _histograms1D.back().ratio = Ratio::Disabled;
        _histograms1D.back().systematics = true;
        _histograms1D.emplace_back(Quantity::MuonClassification, linearScale(IFF::type_size, 0, IFF::type_size), false, true, "log");
        _histograms1D.back().ratio = Ratio::Disabled;
        _histograms1D.back().systematics = true;
    }

    for (const json &h : job["histograms"]) {
        if (mode == Config::Default && (h["plot_only"].get<bool>() || h["fit"].get<bool>())) {
            continue;
        }

        if (truthMode != Truth::FakeOnly && contains({Quantity::LeptonClassification, Quantity::ElectronClassification, Quantity::MuonClassification}, static_cast<Quantity::Type>(h["quantity"].get<int>()))) {
            continue;
        }

        auto binEdges = h["binEdges"].get<std::vector<double>>();
        if (mode == Config::Fit && h["binEdgesExport"].is_array()) {
            auto binEdgesExport = h["binEdgesExport"].get<std::vector<double>>();
            if (!binEdgesExport.empty()) {
                binEdges = binEdgesExport;
            } else if (h["binEdgesPlot"].is_array()) {
                auto binEdgesPlot = h["binEdgesPlot"].get<std::vector<double>>();
                if (!binEdgesPlot.empty()) {
                    binEdges = binEdgesPlot;
                }
            }
        } else if (mode == Config::Plot && h["binEdgesPlot"].is_array()) {
            auto binEdgesPlot = h["binEdgesPlot"].get<std::vector<double>>();
            if (!binEdgesPlot.empty()) {
                binEdges = binEdgesPlot;
            }
        }

        _histograms1D.emplace_back(static_cast<Quantity::Type>(h["quantity"].get<int>()),
                                   binEdges,
                                   h["logx"].get<bool>(),
                                   h["logy"].get<bool>(),
                                   h["suffix"].get<std::string>());

        _histograms1D.back().logyAuto = h["logyAuto"].get<bool>();
        _histograms1D.back().ymin = h["ymin"].get<float>();
        _histograms1D.back().ymax = h["ymax"].get<float>();
        _histograms1D.back().yminUnfolded = h["yminUnfolded"].get<float>();
        _histograms1D.back().ymaxUnfolded = h["ymaxUnfolded"].get<float>();
        _histograms1D.back().ratioMin = h["ratioMin"].get<float>();
        _histograms1D.back().ratioMax = h["ratioMax"].get<float>();
        _histograms1D.back().ratioDivisions = h["ratioDivisions"].get<int>();
        _histograms1D.back().ratio = static_cast<Ratio::Type>(h["ratio"].get<int>());
        _histograms1D.back().sysMax = h["sysMax"].get<float>();
        if (h.contains("sysMaxTheory")) {
            _histograms1D.back().sysMaxTheory = h["sysMaxTheory"].get<float>();
        }

        if (h["fit"].get<bool>()) {
            _histograms1D.back().fit = true;
        }

        if (h["systematics"].get<bool>()) {
            _histograms1D.back().systematics = true;
        }

        if (h["exported"].get<bool>()) {
            _histograms1D.back().exported = true;
        }

        if (h.contains("keepOverflowBin")) {
            _histograms1D.back().keepOverflowBin = h["keepOverflowBin"].get<bool>();
        }

        if (h["reverseSignificance"].get<bool>()) {
            _histograms1D.back().reverseSignificance = true;
        }

        if (h["legendColumns"].get<uint8_t>() != _histograms1D.back().legendColumns) {
            _histograms1D.back().legendColumns = h["legendColumns"].get<uint8_t>();
        }

        if (h["legendSignalLeft"].get<bool>()) {
            _histograms1D.back().legendSignalLeft = true;
        }

        if (h["labelsBottom"].get<bool>()) {
            _histograms1D.back().labelsBottom = true;
        }

        if (mode == Config::Fit) {
            _histograms1D.back().legendColumns = 1;
        }

        if (mode == Config::Plot && h["binEdgesExport"].is_array()) {
            auto binEdgesExport = h["binEdgesExport"].get<std::vector<double>>();
            if (!binEdgesExport.empty()) {
                _histograms1D.emplace_back(static_cast<Quantity::Type>(h["quantity"].get<int>()),
                                           binEdgesExport,
                                           h["logx"].get<bool>(),
                                           h["logy"].get<bool>(),
                                           h["suffix"].get<std::string>() + "fit");
                _histograms1D.back().logyAuto = h["logyAuto"].get<bool>();
            }
        }

        if (h["variations"].is_array()) {
            _histograms1D.back().variations = h["variations"].get<std::vector<std::string>>();
        }
    }

    for (const json &h : job["histograms2D"]) {
        auto binEdgesX = h["binEdgesX"].get<std::vector<double>>();
        auto binEdgesY = h["binEdgesY"].get<std::vector<double>>();

        if (mode == Config::Fit && h["binEdgesXExport"].is_array()) {
            auto binEdgesXExport = h["binEdgesXExport"].get<std::vector<double>>();
            if (!binEdgesXExport.empty()) {
                binEdgesX = binEdgesXExport;
            } else if (h["binEdgesXPlot"].is_array()) {
                auto binEdgesXPlot = h["binEdgesXPlot"].get<std::vector<double>>();
                if (!binEdgesXPlot.empty()) {
                    binEdgesX = binEdgesXPlot;
                }
            }
        } else if (mode == Config::Plot && h["binEdgesXPlot"].is_array()) {
            auto binEdgesXPlot = h["binEdgesXPlot"].get<std::vector<double>>();
            if (!binEdgesXPlot.empty()) {
                binEdgesX = binEdgesXPlot;
            } else if (h["binEdgesXExport"].is_array()) {
                auto binEdgesXExport = h["binEdgesXExport"].get<std::vector<double>>();
                if (!binEdgesXExport.empty()) {
                    binEdgesX = binEdgesXExport;
                }
            }
        }

        if (mode == Config::Fit && h["binEdgesYExport"].is_array()) {
            auto binEdgesYExport = h["binEdgesYExport"].get<std::vector<double>>();
            if (!binEdgesYExport.empty()) {
                binEdgesY = binEdgesYExport;
            } else if (h["binEdgesYPlot"].is_array()) {
                auto binEdgesYPlot = h["binEdgesYPlot"].get<std::vector<double>>();
                if (!binEdgesYPlot.empty()) {
                    binEdgesY = binEdgesYPlot;
                }
            }
        } else if (mode == Config::Plot && h["binEdgesYPlot"].is_array()) {
            auto binEdgesYPlot = h["binEdgesYPlot"].get<std::vector<double>>();
            if (!binEdgesYPlot.empty()) {
                binEdgesY = binEdgesYPlot;
            } else if (h["binEdgesYExport"].is_array()) {
                auto binEdgesYExport = h["binEdgesYExport"].get<std::vector<double>>();
                if (!binEdgesYExport.empty()) {
                    binEdgesY = binEdgesYExport;
                }
            }
        }

        _histograms2D.emplace_back(static_cast<Quantity::Type>(h["quantityX"].get<int>()),
                                   binEdgesX,
                                   static_cast<Quantity::Type>(h["quantityY"].get<int>()),
                                   binEdgesY,
                                   h["logx"].get<bool>(),
                                   h["logy"].get<bool>(),
                                   h["suffix"].get<std::string>());

        if (h.contains("sysMax")) {
            _histograms2D.back().sysMax = h["sysMax"].get<float>();
        }

        if (h.contains("sysMaxTheory")) {
            _histograms2D.back().sysMaxTheory = h["sysMaxTheory"].get<float>();
        }

        if (h.contains("keepOverflowBin")) {
            _histograms2D.back().keepOverflowBin = h["keepOverflowBin"].get<bool>();
        }

        if (h["systematics"].get<bool>()) {
            _histograms2D.back().systematics = true;
        }

        if (h["unfolded"].get<bool>()) {
            _histograms2D.back().unfolded = true;
        }

        if (h["variations"].is_array()) {
            _histograms2D.back().variations = h["variations"].get<std::vector<std::string>>();
        }
    }

    for (const json &h : job["histograms3D"]) {
        auto binEdgesX = h["binEdgesX"].get<std::vector<double>>();
        auto binEdgesY = h["binEdgesY"].get<std::vector<double>>();
        auto binEdgesZ = h["binEdgesZ"].get<std::vector<double>>();

        _histograms3D.emplace_back(static_cast<Quantity::Type>(h["quantityX"].get<int>()),
                                   binEdgesX,
                                   static_cast<Quantity::Type>(h["quantityY"].get<int>()),
                                   binEdgesY,
                                   static_cast<Quantity::Type>(h["quantityZ"].get<int>()),
                                   binEdgesZ,
                                   h["suffix"].get<std::string>());

        if (mode == Config::Plot && h["binEdgesXPlot"].is_array()) {
            auto binEdgesXPlot = h["binEdgesXPlot"].get<std::vector<double>>();
            if (!binEdgesXPlot.empty()) {
                _histograms3D.back().binEdgesX = binEdgesXPlot;
            }
        }
    }

    auto quantitiesML = job["quantitiesML"].get<std::vector<int>>();
    for (const int quantity : quantitiesML) {
        _quantitiesML.push_back(static_cast<Quantity::Type>(quantity));
    }

    _finalSignals = job["finalSignals"].get<std::vector<std::string>>();
    _systematicsFlavourSplit = job["systematicsFlavourSplit"].get<std::vector<std::string>>();

    if (job.contains("samplesCrossSectionSys")) {
        json &dict = job["samplesCrossSectionSys"];
        if (dict.is_object() && !dict.empty()) {
            for (const auto &[sample, sys] : dict.items()) {
                const bool anticorrelate = sys.contains("anticorrelate") ? sys["anticorrelate"].get<bool>() : false;
                _samplesCrossSectionSys.emplace(sample, std::make_tuple(sys["up"].get<double>(), sys["down"].get<double>(), anticorrelate));
            }
        }
    }

    const char *modelsDirPtr = std::getenv("ANALYSIS_MODELS_DIR");
    std::string modelsDir;
    if (modelsDirPtr == nullptr) {
        modelsDir = ".";
    } else {
        modelsDir = std::string(modelsDirPtr);
    }

    if (!job["binaryClassifierModel"].is_null()) {
        _binaryClassifierModelConfig = std::make_unique<ModelConfig>();
        _binaryClassifierModelConfig->onnxName = job["binaryClassifierModel"].get<std::string>();
        _binaryClassifierModelConfig->modelPath = modelsDir;
        _binaryClassifierModelConfig->modelPath.append("/").append(_binaryClassifierModelConfig->onnxName).append(".onnx");
        _binaryClassifierModelConfig->metadataPath = modelsDir;
        _binaryClassifierModelConfig->metadataPath.append("/").append(_binaryClassifierModelConfig->onnxName).append("_metadata.json");
        _useML = true;
    }

    if (!job["electronFakesModel"].is_null()) {
        _electronFakesModelConfig = std::make_unique<std::vector<ModelConfig>>();
        auto models = job["electronFakesModel"].get<std::vector<std::string>>();
        for (const auto &model : models) {
            ModelConfig modelConfig;
            modelConfig.onnxName = model;
            modelConfig.modelPath = modelsDir;
            modelConfig.modelPath.append("/").append(model).append(".onnx");
            modelConfig.metadataPath = modelsDir;
            modelConfig.metadataPath.append("/").append(model).append("_metadata.json");
            _electronFakesModelConfig->emplace_back(modelConfig);
        }
        _useML = true;
    }
}

const std::vector<Histograms::H1D> &JobConfig::histograms1D(const std::set<std::string> &suffixes,
                                                            bool onlyProvidedSuffixes,
                                                            bool onlySystematics,
                                                            bool preventDoubleRatio)
{
    if (_histograms1D.empty()) {
        return _histograms1D;
    }

    if (_histograms1DProcessed.empty()) {
        _histograms1DProcessed = Histograms::setup(_histograms1D, _variations, suffixes, onlyProvidedSuffixes, onlySystematics);
    }

    if (preventDoubleRatio) {
        for (Histograms::H1D &hist : _histograms1DProcessed) {
            if (hist.ratio == Ratio::Double) {
                hist.ratio = Ratio::Normal;
            }
        }
    }

    return _histograms1DProcessed;
}

const std::vector<Histograms::H2D> &JobConfig::histograms2D(const std::set<std::string> &suffixes,
                                                            bool onlyProvidedSuffixes,
                                                            bool onlySystematics)
{
    if (_histograms2D.empty()) {
        return _histograms2D;
    }

    if (_histograms2DProcessed.empty()) {
        _histograms2DProcessed = Histograms::setup(_histograms2D, _variations, suffixes, onlyProvidedSuffixes, onlySystematics);
    }

    return _histograms2DProcessed;
}

const std::vector<Histograms::H3D> &JobConfig::histograms3D()
{
    if (_histograms3D.empty()) {
        return _histograms3D;
    }

    if (_histograms3DProcessed.empty()) {
        _histograms3DProcessed = Histograms::setup(_histograms3D, _variations);
    }

    return _histograms3DProcessed;
}

void JobConfig::parseSamplesRename()
{
    if (_samplesRenameMap.empty() && _samplesRestoreMap.empty()) {
        auto samplesRename = job["samplesRename"].get<std::unordered_map<std::string, std::string>>();
        auto samplesChannelSplit = job["samplesChannelSplit"].get<std::vector<std::string>>();
        for (const auto &[orig, renamed] : samplesRename) {
            if (contains(samplesChannelSplit, orig)) {
                const auto removed = std::ranges::remove(samplesChannelSplit, orig);
                samplesChannelSplit.erase(removed.begin(), removed.end());
                _samplesRenameMap.emplace(orig, renamed + "_CH");
                _samplesRestoreMap.emplace(renamed + "_CH", orig);
            } else {
                _samplesRenameMap.emplace(orig, renamed);
                _samplesRestoreMap.emplace(renamed, orig);
            }
        }
        for (const std::string &orig : samplesChannelSplit) {
            _samplesRenameMap.emplace(orig, orig + "_CH");
            _samplesRestoreMap.emplace(orig + "_CH", orig);
        }
    }
}

void JobConfig::parseSamplesScale()
{
    if (_samplesScaleMap.empty()) {
        auto samplesScale = job["samplesScale"].get<std::unordered_map<std::string, double>>();
        for (const auto &[s, v] : samplesScale) {
            _samplesScaleMap.emplace(s, v);
        }
    }
}

std::vector<Histograms::Source> JobConfig::parseSamples(const json &list,
                                                        bool primary)
{
    auto truthMode = static_cast<Truth::Mode>(job["truthMode"].get<int>());
    auto fit = job["fit"].get<std::string>();

    parseSamplesRename();
    parseSamplesScale();

    std::vector<Histograms::Source> unfoldingSamples;
    std::vector<Histograms::Source> samplesWithoutTheorySys;
    std::vector<Histograms::Source> samplesWithNormalizedSys;
    if (primary) {
        if (job.find("unfoldingSamples") != job.end()) {
            unfoldingSamples = parseSamples(job["unfoldingSamples"]);
        }
        if (job.find("samplesWithoutTheorySys") != job.end()) {
            samplesWithoutTheorySys = parseSamples(job["samplesWithoutTheorySys"]);
        }
        if (job.find("samplesWithNormalizedSys") != job.end()) {
            samplesWithNormalizedSys = parseSamples(job["samplesWithNormalizedSys"]);
        }
    }

    std::vector<Histograms::Source> samples;
    for (const json &s : list) {
        if (primary && s["theory_only"].get<bool>()) {
            continue;
        }
        if (truthMode != Truth::Nominal && s["id"].get<std::string>() == "fakes") {
            continue;
        }
        if (truthMode == Truth::Nominal && s["fake_composition_only"].get<bool>()) {
            continue;
        }
        if (truthMode != Truth::Nominal && s["nominal_composition_only"].get<bool>()) {
            continue;
        }

        samples.emplace_back(
            std::make_unique<Sample>(s["id"].get<std::string>(),
                                     s["label"].get<std::string>(),
                                     s["fill"].get<int16_t>(),
                                     s["line"].get<int16_t>(),
                                     s["line_style"].get<int16_t>(),
                                     s["line_width"].get<int16_t>(),
                                     s["scale"].get<double>()));

        if (s["in_public_results"].get<bool>()) {
            samples.back().inPublicResults = true;
        }

        if (!s["is_alternative_to"].get<std::string>().empty()) {
            samples.back().sample->setAsAltenativeTo(s["is_alternative_to"].get<std::string>(), s["alternative_suffix"].get<std::string>());
            for (const Histograms::Source &source : samples) {
                if (source.sample->id == s["is_alternative_to"].get<std::string>()) {
                    source.sample->alternative = true;
                    break;
                }
            }
        } else if (!s["alternative_suffix"].get<std::string>().empty()) {
            samples.back().sample->alternativeSuffix = s["alternative_suffix"].get<std::string>();
        }

        if (!fit.empty()) {
            for (Histograms::Source &s : samples) {
                if (s.sample->id == fit) {
                    s.fit = true;
                    break;
                }
            }
        }

        for (const Histograms::Source &s : unfoldingSamples) {
            if (samples.back().sample->id == s.sample->id) {
                samples.back().sample->unfoldingSignal = true;
                break;
            }
        }

        for (const Histograms::Source &s : samplesWithoutTheorySys) {
            if (samples.back().sample->id == s.sample->id) {
                samples.back().sample->hasTheorySys = false;
                break;
            }
        }

        for (const Histograms::Source &s : samplesWithNormalizedSys) {
            if (samples.back().sample->id == s.sample->id) {
                samples.back().sample->hasNormalizedSys = true;
                break;
            }
        }
    }

    return samples;
}

std::vector<Histograms::Source> JobConfig::samples()
{
    return parseSamples(job["samples"], true);
}

std::vector<Histograms::Source> JobConfig::signals(bool publicOnly)
{
    if (static_cast<Truth::Mode>(job["truthMode"].get<int>()) != Truth::FakeOnly) {
        std::vector<Histograms::Source> signals;
        for (const json &s : job["signals"]) {
            signals.emplace_back(
                std::make_unique<Sample>(s["id"].get<std::string>(),
                                         s["label"].get<std::string>(),
                                         s["fill"].get<int16_t>(),
                                         s["line"].get<int16_t>(),
                                         s["line_style"].get<int16_t>(),
                                         s["line_width"].get<int16_t>(),
                                         s["scale"].get<double>()));
            signals.back().sample->long_label = s["long_label"].get<std::string>();
            if (s["in_public_results"].get<bool>()) {
                signals.back().inPublicResults = true;
                if (publicOnly && !signals.back().sample->long_label.empty()) {
                    signals.back().sample->label = signals.back().sample->long_label;
                }
            } else if (publicOnly) {
                signals.pop_back();
            }
        }
        return signals;
    }

    return {};
}

std::vector<Histograms::Source> JobConfig::recast()
{
    if (_samplesRenameMap.empty() && _samplesRestoreMap.empty()) {
        _samplesRenameMap.emplace("recast100", "sig100");
    }

    std::vector<Histograms::Source> signals;
    signals.emplace_back(std::make_unique<Sample>("recast100", "Recast"));
    return signals;
}

std::vector<std::pair<std::string, std::vector<PredictionSet>>> JobConfig::predictionSets()
{
    const json &root = job["predictionSets"];
    if (!root.is_array()) {
        return {};
    }

    std::vector<std::pair<std::string, std::vector<PredictionSet>>> setGroups;
    for (const json &group : root) {
        if (!group.is_object()) {
            continue;
        }

        const std::string id = group["id"].get<std::string>();
        std::vector<PredictionSet> sets;
        for (const json &s : group["sets"]) {
            if (!s.is_object()) {
                continue;
            }

            PredictionSet set;
            set.label = s["label"].get<std::string>();
            set.samples = parseSamples(s["samples"]);
            if (s.contains("colorFill")) {
                set.colorFill = s["colorFill"].get<int16_t>();
            }
            if (s.contains("colorLine")) {
                set.colorLine = s["colorLine"].get<int16_t>();
            }
            if (set.colorLine != BaseColor::White && set.colorLine == set.colorFill) {
                set.colorLine = static_cast<int16_t>(TColor::GetColorDark(set.colorFill));
            }
            if (s.contains("widthLine")) {
                set.widthLine = s["widthLine"].get<int16_t>();
            }
            sets.push_back(std::move(set));
        }
        setGroups.emplace_back(id, std::move(sets));
    }
    return setGroups;
}

Histograms::Source JobConfig::data()
{
    return Histograms::Source(std::make_unique<Sample>("data", "Data", 1, 1));
}

void JobConfig::filterVariations(const SampleInfoManager *sampleInfo)
{
    for (auto it = _variations.begin(); it != _variations.end();) {
        if (it->ignored(sampleInfo->isTruth(), sampleInfo->isMC())) {
            it = _variations.erase(it);
        } else {
            it++;
        }
    }
}

std::string JobConfig::getSampleCustomName(const std::string &sample,
                                           LeptonChannel::Type channel) const
{
    auto it = _samplesRenameMap.find(sample);
    if (it != _samplesRenameMap.end()) {
        if (channel != LeptonChannel::Unknown && it->second.find("_CH") != std::string::npos) {
            return replaceAll(it->second, "CH", LeptonChannel::id(channel));
        }

        return it->second;
    }

    return sample;
}

double JobConfig::getSampleScale(const std::string &sample) const
{
    auto it = _samplesScaleMap.find(sample);
    if (it != _samplesScaleMap.end()) {
        return it->second;
    }

    return 1;
}

} // namespace TNAnalysis
