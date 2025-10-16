#include "fill/ml/BaseMLManager.h"
#include "fill/ml/FeatureScalers.h"
#include "fill/ml/Features.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"

#include <onnxruntime_c_api.h>
#include <onnxruntime_cxx_api.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace TNAnalysis
{

namespace onnxruntime
{
std::string version()
{
    const std::string version = Ort::GetVersionString();
    return version;
}

std::unique_ptr<Ort::Env> createEnvironment()
{
    std::unique_ptr<Ort::Env> env;
    env = std::make_unique<Ort::Env>(ORT_LOGGING_LEVEL_WARNING, "TNAnalysis");
    return env;
}

} // namespace onnxruntime

MLMetadata::MLMetadata(const std::string &metadataPath)
{
    if (!std::filesystem::exists(metadataPath)) {
        throw std::runtime_error("Metadata file does not exist: " + metadataPath);
    }

    std::ifstream ifs(metadataPath);
    json j;
    ifs >> j;

    columnNames = j["column_names"].get<std::vector<std::string>>();
    numericalIdx = j["numer_column_idx"].get<std::vector<int>>();
    categoricalIdx = j["categ_column_idx"].get<std::vector<int>>();

    numericalScalerConfig = j["numer_scaler"];
    categoricalScalerConfig = j["categ_scaler"];
}

BaseMLManager::BaseMLManager(const std::string &modelName,
                             const std::string &modelPath,
                             const std::string &metadataPath,
                             Ort::Env *environment)
    : _modelName(modelName), _metadata(metadataPath)
{
    if (!std::filesystem::exists(modelPath)) {
        throw std::runtime_error("Model file does not exist: " + modelPath);
    }

    _columnNames = _metadata.columnNames;

    // scalers setup
    if (!_metadata.numericalScalerConfig.is_null()) {
        if (_metadata.numericalScalerConfig["scaler_type"].get<std::string>() == "standard") {
            _numericalScaler = std::make_unique<StandardScaler>(_metadata.numericalScalerConfig, _metadata.numericalIdx);
        } else {
            throw std::runtime_error("Numerical scaler type not supported!");
        }
    }

    if (!_metadata.categoricalScalerConfig.is_null()) {
        if (_metadata.categoricalScalerConfig["scaler_type"].get<std::string>() == "categorical") {
            _categoricalScaler = std::make_unique<LabelEncoder>(_metadata.categoricalScalerConfig, _metadata.categoricalIdx);
        } else {
            throw std::runtime_error("Categorical scaler type not supported!");
        }
    }

    // onnxruntime setup
    Ort::SessionOptions session_options;
    session_options.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_DISABLE_ALL);
    session_options.SetIntraOpNumThreads(1);
    _session = std::make_unique<Ort::Session>(*environment, modelPath.c_str(), session_options);

    const Ort::AllocatorWithDefaultOptions allocator;

    // get number of input nodes
    _inputCount = _session->GetInputCount();
    // get input nodes info
    for (std::size_t i = 0; i < _inputCount; i++) {
        // get input node names as string
        _inputNamesString.emplace_back(_session->GetInputNameAllocated(i, allocator).get());
        // get input node as char
        std::vector<const char *> inputNamesChar(_inputNamesString.size(), nullptr);
        std::ranges::transform(_inputNamesString, std::begin(inputNamesChar), [&](const std::string &str) { return str.c_str(); });
        _inputNamesChar.emplace_back(inputNamesChar);
        // get input shape
        _inputShapes.emplace_back(_session->GetInputTypeInfo(i).GetTensorTypeAndShapeInfo().GetShape());
    }

    // handle dynamic axes
    for (auto &v : _inputShapes) {
        for (auto &dim : v) {
            if (dim < 0) {
                dim = 1;
            }
        }
    }

    // get number of output nodes
    _outputCount = _session->GetOutputCount();
    // get output nodes info
    for (std::size_t i = 0; i < _outputCount; i++) {
        // get output node names as string
        _outputNamesString.emplace_back(_session->GetOutputNameAllocated(i, allocator).get());
        // get output node as char
        std::vector<const char *> outputNamesChar(_outputNamesString.size(), nullptr);
        std::ranges::transform(_outputNamesString, std::begin(outputNamesChar), [&](const std::string &str) { return str.c_str(); });
        _outputNamesChar.emplace_back(outputNamesChar);
        // get output shape
        _outputShapes.emplace_back(_session->GetOutputTypeInfo(i).GetTensorTypeAndShapeInfo().GetShape());
    }
}

void BaseMLManager::setFeatures(ElectronReader *electrons, MuonReader *muons, METReader *met, JetReader *jets)
{
    _features = std::make_unique<Features>(electrons, muons, met, jets);
}

std::vector<float> BaseMLManager::featuresVector(const std::size_t &idx)
{
    return _features->getFeaturesVector(_columnNames, idx);
}

std::vector<float> &BaseMLManager::normalize(std::vector<float> &featuresVector) const
{
    if (_numericalScaler != nullptr) {
        _numericalScaler->transform(featuresVector);
    }

    if (_categoricalScaler != nullptr) {
        _categoricalScaler->transform(featuresVector);
    }

    return featuresVector;
}

std::string BaseMLManager::shapeString(const std::vector<std::int64_t> &v)
{
    std::stringstream ss("");
    for (std::size_t i = 0; i < v.size() - 1; i++) {
        ss << v[i] << "x";
    }
    ss << v[v.size() - 1];

    return ss.str();
}

std::string BaseMLManager::modelInfo()
{
    std::stringstream ss("");
    ss << "Model info:";

    ss << " inputs (" << _inputNamesString.size() << ");";
    for (std::size_t i = 0; i < _inputCount; i++) {
        ss << " " << _inputNamesString.at(i) << ": " << shapeString(_inputShapes[i]);
    }

    ss << " | outputs (" << _outputNamesString.size() << ");";
    for (std::size_t i = 0; i < _outputCount; i++) {
        ss << " " << _outputNamesString.at(i) << ": " << shapeString(_outputShapes[i]) << "\n";
    }

    return ss.str();
}

} // namespace TNAnalysis
