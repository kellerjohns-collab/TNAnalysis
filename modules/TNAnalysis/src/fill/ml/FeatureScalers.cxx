#include "fill/ml/FeatureScalers.h"

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

namespace TNAnalysis
{

Scaler::Scaler(const json &config, const std::vector<int> &idx)
    : _config(config), _idx(idx) {}

StandardScaler::StandardScaler(const json &config, const std::vector<int> &idx)
    : Scaler(config, idx)
{
    _mu = config["mu"].get<std::vector<float>>();
    _std = config["std"].get<std::vector<float>>();
}

std::vector<float> &StandardScaler::transform(std::vector<float> &vec)
{
    for (std::size_t i = 0; const auto &idx : indexVector()) {
        vec[idx] = (vec[idx] - _mu[i]) / _std[i];
        ++i;
    }
    return vec;
}

std::vector<float> &StandardScaler::inverseTransform(std::vector<float> &vec)
{
    for (std::size_t i = 0; const auto &idx : indexVector()) {
        vec[idx] = vec[idx] * _std[i] + _mu[i];
        ++i;
    }
    return vec;
}

LabelEncoder::LabelEncoder(const json &config, const std::vector<int> &idx)
    : Scaler(config, idx)
{
    for (const auto &column : config["categories"].get<std::vector<std::unordered_map<std::string, int>>>()) {
        std::unordered_map<float, float> map;
        for (const auto &category : column) {
            map[std::stof(category.first)] = static_cast<float>(category.second);
        }
        _categories.push_back(map);
    }

    for (const auto &column : config["inverse_categories"].get<std::vector<std::unordered_map<std::string, float>>>()) {
        std::unordered_map<float, float> map;
        for (const auto &category : column) {
            map[std::stof(category.first)] = category.second;
        }
        _inverseCategories.push_back(map);
    }
}

std::vector<float> &LabelEncoder::transform(std::vector<float> &vec)
{
    for (std::size_t i = 0; const auto &idx : indexVector()) {
        vec[idx] = _categories[i][vec[idx]];
        ++i;
    }

    return vec;
}

std::vector<float> &LabelEncoder::inverseTransform(std::vector<float> &vec)
{
    for (std::size_t i = 0; const auto &idx : indexVector()) {
        vec[idx] = _inverseCategories[i][vec[idx]];
        ++i;
    }

    return vec;
}

} // namespace TNAnalysis
