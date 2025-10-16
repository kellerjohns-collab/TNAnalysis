#ifndef TN_FEATURESCALERS_
#define TN_FEATURESCALERS_

#include <libs/json.hpp>
using json = nlohmann::json;

#include <unordered_map>
#include <vector>

namespace TNAnalysis
{

class Scaler
{
public:
    explicit Scaler(const json &config, const std::vector<int> &idx);

    Scaler(const Scaler &sc) = delete;
    Scaler &operator=(const Scaler &sc) = delete;
    virtual ~Scaler() = default;

    virtual std::vector<float> &transform(std::vector<float> &vec) = 0;
    virtual std::vector<float> &inverseTransform(std::vector<float> &vec) = 0;

    [[nodiscard]] const json &config() const { return _config; };

protected:
    [[nodiscard]] const std::vector<int> &indexVector() const { return _idx; };

private:
    const json &_config;
    const std::vector<int> &_idx;
};

class StandardScaler final : public Scaler
{
public:
    explicit StandardScaler(const json &config, const std::vector<int> &idx);

    std::vector<float> &transform(std::vector<float> &vec) final;
    std::vector<float> &inverseTransform(std::vector<float> &vec) final;

private:
    std::vector<float> _mu;
    std::vector<float> _std;
};

class LabelEncoder final : public Scaler
{
public:
    explicit LabelEncoder(const json &config, const std::vector<int> &idx);

    std::vector<float> &transform(std::vector<float> &vec) final;
    std::vector<float> &inverseTransform(std::vector<float> &vec) final;

private:
    std::vector<std::unordered_map<float, float>> _categories;
    std::vector<std::unordered_map<float, float>> _inverseCategories;
};

}; // namespace TNAnalysis

#endif // TN_FEATURESCALERS_
