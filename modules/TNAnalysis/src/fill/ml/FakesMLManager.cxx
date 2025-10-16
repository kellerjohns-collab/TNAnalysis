#include "fill/ml/FakesMLManager.h"
#include "config/JobConfig.h"
#include "fill/ml/BaseMLManager.h"
#include "fill/ml/Features.h"
#include "fill/ml/vectorToTensor.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"

#include <iostream>
#include <onnxruntime_cxx_api.h>

#include <fstream>
#include <memory>

#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <span>
#include <sstream>
#include <string>
#include <vector>

namespace TNAnalysis
{

ModelFakesMLManager::ModelFakesMLManager(const std::string &modelName,
                                         const std::string &modelPath,
                                         const std::string &metadataPath,
                                         Ort::Env *environment)
    : BaseMLManager(modelName, modelPath, metadataPath, environment)
{
}

std::vector<float> ModelFakesMLManager::forward(std::vector<float> &featuresVector)
{
    normalize(featuresVector);

    const Ort::Value inputTensor = vectorToTensor<float>(featuresVector, inputShapes()[0]);

    auto outputTensors = getSession()->Run(Ort::RunOptions{nullptr},
                                           inputNamesChar()[0].data(),
                                           &inputTensor,
                                           inputNamesChar()[0].size(),
                                           outputNamesChar()[0].data(),
                                           outputNamesChar()[0].size());

    auto *tensorData = outputTensors[0].GetTensorMutableData<float>();
    const std::span<float> tensorSpan(tensorData, 1);

    return {tensorSpan[0]};
}

float ModelFakesMLManager::evaluate()
{
    if (features()->electrons()->strictlyLoose().empty()) {
        return 1.0;
    }

    std::vector<float> densities;
    densities.reserve(features()->electrons()->strictlyLoose().size());

    for (const std::size_t &idx : features()->electrons()->strictlyLoose()) {
        std::vector<float> featVector = featuresVector(idx);
        densities.push_back(forward(featVector)[0]);
    }

    float weight = 1.0;
    for (const float &density : densities) {
        weight *= -std::exp(density);
    }

    return weight;
}

FakesMLManager::FakesMLManager(const std::vector<ModelConfig> &modelConfigs, Ort::Env *environment)
{
    for (const auto &modelConfig : modelConfigs) {
        _modelManagers.emplace_back(std::make_unique<ModelFakesMLManager>(modelConfig.onnxName, modelConfig.modelPath, modelConfig.metadataPath, environment));

        std::ifstream ifs(modelConfig.metadataPath);
        json j;
        ifs >> j;

        std::vector<float> ptSlice = j["pt_slice"].get<std::vector<float>>();
        _ptLowSlices.push_back(ptSlice[0]);
        _ptHighSlices.push_back(ptSlice[1]);
        _nSlices++;
    }
}

void FakesMLManager::setFeatures(ElectronReader *electrons, MuonReader *muons, METReader *met, JetReader *jets)
{
    _features = std::make_unique<Features>(electrons, muons, met, jets);
}

std::vector<float> FakesMLManager::getFeaturesVector(const std::size_t &idx)
{
    return _features->getFeaturesVector(_modelManagers[0]->featureNames(), idx);
}

float FakesMLManager::evaluate()
{
    if (_features->electrons()->strictlyLoose().empty()) {
        return 1.0;
    }

    std::vector<float> densities;
    densities.reserve(_features->electrons()->strictlyLoose().size());

    for (const std::size_t &idx : _features->electrons()->strictlyLoose()) {
        std::vector<float> featuresVector = getFeaturesVector(idx);
        const auto pt = static_cast<float>(_features->electrons()->pt(idx));

        std::size_t modelIdx = 0;

        for (std::size_t i = 0; i < _nSlices; ++i) {
            if ((i == 0 && pt < _ptHighSlices[i])
                || (pt >= _ptLowSlices[i] && pt < _ptHighSlices[i])
                || (i == _nSlices - 1 && pt >= _ptLowSlices[i])) {
                modelIdx = i;
                break;
            }
        }

        densities.push_back(_modelManagers[modelIdx]->forward(featuresVector)[0]);
    }

    float weight = 1.0;
    for (const float &density : densities) {
        weight *= -std::exp(density);
    }

    return weight;
}

std::string FakesMLManager::modelInfo()
{
    std::stringstream ss("");
    ss << "Model info:\n";

    for (std::size_t i = 0; i < _modelManagers.size(); i++) {
        ss << "Model " << i << " pt range [" << _ptLowSlices[i] << ", " << _ptHighSlices[i] << "] GeV: " << _modelManagers[i]->modelInfo();
    }

    return ss.str();
}

} // namespace TNAnalysis
