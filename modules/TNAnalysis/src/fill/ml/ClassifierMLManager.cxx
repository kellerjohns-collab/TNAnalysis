#include "fill/ml/ClassifierMLManager.h"

#include "fill/ml/BaseMLManager.h"
#include "fill/ml/vectorToTensor.h"

#include <onnxruntime_cxx_api.h>

#include <cmath>
#include <cstdlib>
#include <span>
#include <string>
#include <vector>

namespace TNAnalysis
{

BinaryClassifierMLManager::BinaryClassifierMLManager(const std::string &modelName,
                                                     const std::string &modelPath,
                                                     const std::string &metadataPath,
                                                     Ort::Env *environment)
    : BaseMLManager(modelName, modelPath, metadataPath, environment)
{
}

std::vector<float> BinaryClassifierMLManager::forward(std::vector<float> &featuresVector)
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

float BinaryClassifierMLManager::evaluate(std::vector<float> &featuresVector)
{
    const float logitScore = forward(featuresVector)[0];
    const float score = 1.0F / (1.0F + std::exp(-logitScore));

    return score;
}

} // namespace TNAnalysis
