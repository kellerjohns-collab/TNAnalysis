#ifndef TN_FAKESMLMANAGER_
#define TN_FAKESMLMANAGER_

#include "config/JobConfig.h"
#include "fill/ml/BaseMLManager.h"
#include "fill/ml/Features.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"

#include <onnxruntime_c_api.h>
#include <onnxruntime_cxx_api.h>

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace TNAnalysis
{

class ModelFakesMLManager final : public BaseMLManager
{
public:
    explicit ModelFakesMLManager(const std::string &modelName,
                                 const std::string &modelPath,
                                 const std::string &metadataPath,
                                 Ort::Env *environment);

    [[nodiscard]] std::vector<float> forward(std::vector<float> &featuresVector) final;
    [[nodiscard]] float evaluate();
};

class FakesMLManager
{
public:
    explicit FakesMLManager(const std::vector<ModelConfig> &modelConfigs, Ort::Env *environment);

    std::string modelInfo();
    void setFeatures(ElectronReader *electrons, MuonReader *muons, METReader *met, JetReader *jets);
    [[nodiscard]] float evaluate();

private:
    std::vector<std::unique_ptr<ModelFakesMLManager>> _modelManagers;
    std::vector<float> _ptLowSlices;
    std::vector<float> _ptHighSlices;
    std::size_t _nSlices = 0;
    std::unique_ptr<Features> _features;
    std::vector<float> getFeaturesVector(const std::size_t &idx);
};

}; // namespace TNAnalysis

#endif // TN_FAKESMLMANAGER_
