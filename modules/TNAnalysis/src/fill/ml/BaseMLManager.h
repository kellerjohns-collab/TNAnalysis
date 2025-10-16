#ifndef TN_MLMANAGER_
#define TN_MLMANAGER_

#include "fill/ml/FeatureScalers.h"
#include "fill/ml/Features.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"

#include <libs/json.hpp>
using json = nlohmann::json;

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace Ort
{
class Env;
class Session;

} // namespace Ort

namespace TNAnalysis
{

namespace onnxruntime
{
std::string version();
std::unique_ptr<Ort::Env> createEnvironment();

} // namespace onnxruntime

struct MLMetadata {
    explicit MLMetadata(const std::string &metadataPath);

    std::vector<std::string> columnNames;
    std::vector<int> numericalIdx;
    std::vector<int> categoricalIdx;
    json numericalScalerConfig;
    json categoricalScalerConfig;
};

class BaseMLManager
{
public:
    explicit BaseMLManager(const std::string &modelName,
                           const std::string &modelPath,
                           const std::string &metadataPath,
                           Ort::Env *environment);

    BaseMLManager(const BaseMLManager &mlmgr) = delete;
    BaseMLManager &operator=(const BaseMLManager &mlmgr) = delete;
    virtual ~BaseMLManager() = default;

    [[nodiscard]] virtual std::vector<float> forward(std::vector<float> &featuresVector) = 0;

    void setFeatures(ElectronReader *electrons, MuonReader *muons, METReader *met, JetReader *jets);

    std::string modelInfo();

    [[nodiscard]] const std::vector<std::string> &featureNames() const { return _columnNames; };

    [[nodiscard]] const std::string &modelName() const { return _modelName; };
    [[nodiscard]] Ort::Session *getSession() const { return _session.get(); }

    [[nodiscard]] const std::size_t &inputCount() const { return _inputCount; };
    [[nodiscard]] const std::size_t &outputCount() const { return _outputCount; };

    [[nodiscard]] const std::vector<std::string> &inputNamesString() const { return _inputNamesString; };
    [[nodiscard]] const std::vector<std::vector<const char *>> &inputNamesChar() const { return _inputNamesChar; };
    [[nodiscard]] const std::vector<std::vector<int64_t>> &inputShapes() const { return _inputShapes; };

    [[nodiscard]] const std::vector<std::string> &outputNamesString() const { return _outputNamesString; };
    [[nodiscard]] const std::vector<std::vector<const char *>> &outputNamesChar() const { return _outputNamesChar; };
    [[nodiscard]] const std::vector<std::vector<int64_t>> &outputShapes() const { return _outputShapes; };

    [[nodiscard]] const MLMetadata &metadata() const { return _metadata; };

    [[nodiscard]] Features *features() const { return _features.get(); };
    [[nodiscard]] Scaler *categoricalScaler() const { return _categoricalScaler.get(); };
    [[nodiscard]] Scaler *numericalScaler() const { return _numericalScaler.get(); };

protected:
    [[nodiscard]] std::vector<float> featuresVector(const std::size_t &idx);

    std::vector<float> &normalize(std::vector<float> &featuresVector) const;

    [[nodiscard]] static std::string shapeString(const std::vector<std::int64_t> &v);

private:
    const std::string &_modelName;
    std::unique_ptr<Ort::Session> _session;

    std::vector<std::string> _columnNames;

    std::size_t _inputCount;
    std::vector<std::string> _inputNamesString;
    std::vector<std::vector<const char *>> _inputNamesChar;
    std::vector<std::vector<int64_t>> _inputShapes;

    std::size_t _outputCount;
    std::vector<std::string> _outputNamesString;
    std::vector<std::vector<const char *>> _outputNamesChar;
    std::vector<std::vector<int64_t>> _outputShapes;

    MLMetadata _metadata;

    std::unique_ptr<Features> _features;
    std::unique_ptr<Scaler> _categoricalScaler;
    std::unique_ptr<Scaler> _numericalScaler;
};

}; // namespace TNAnalysis

#endif // TN_MLMANAGER_
