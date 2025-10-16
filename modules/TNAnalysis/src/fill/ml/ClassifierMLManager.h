#ifndef TN_CLASSIFIERMLMANAGER_
#define TN_CLASSIFIERMLMANAGER_

#include "fill/ml/BaseMLManager.h"

#include <string>
#include <vector>

namespace TNAnalysis
{

class BinaryClassifierMLManager final : public BaseMLManager
{
public:
    explicit BinaryClassifierMLManager(const std::string &modelName,
                                       const std::string &modelPath,
                                       const std::string &metadataPath,
                                       Ort::Env *environment);

    [[nodiscard]] std::vector<float> forward(std::vector<float> &featuresVector) final;
    [[nodiscard]] float evaluate(std::vector<float> &featuresVector);
};

}; // namespace TNAnalysis

#endif // TN_CLASSIFIERMLMANAGER_
