#include "fill/RandomManager.h"

#include "common/Helpers.h"

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace TNAnalysis
{

RandomManager::RandomManager(uint16_t jobNumber,
                             const std::string &file,
                             const std::vector<float> &signalMasses,
                             const std::vector<float> &signalMassRange,
                             const bool &isSignal)
    : _signalMasses(signalMasses), _isSignal(isSignal), _signalMassesSize(signalMassRange.size() / 2)
{
    const std::string fileName = std::filesystem::path(file).filename();
    const std::size_t fileHash = std::hash<std::string>{}(stringSplit(fileName, '.').front());
    const std::size_t seed = fileHash + jobNumber;
    _rndm = std::mt19937(seed);

    if (!_isSignal) {
        std::vector<float> startMassRange;
        std::vector<float> stopMassRange;

        for (std::size_t i = 0; i < signalMassRange.size(); ++i) {
            if (i % 2 == 0) {
                startMassRange.push_back(signalMassRange[i]);
            } else {
                stopMassRange.push_back(signalMassRange[i]);
            }
        }

        for (std::size_t i = 0; i < _signalMassesSize; ++i) {
            const std::uniform_real_distribution<double> dist(startMassRange[i], stopMassRange[i]);
            _dists.push_back(dist);
        }
    } else {
        if (_signalMasses.size() != _signalMassesSize) {
            throw std::runtime_error("Signal mass range must be [startMass, stopMass] for each signal mass.");
        }
    }
}

std::vector<double> RandomManager::generateRandomMass()
{
    std::vector<double> randomMasses;

    if (_isSignal) {
        for (const double mass : _signalMasses) {
            randomMasses.push_back(mass);
        }
    } else {
        for (std::size_t i = 0; i < _signalMassesSize; ++i) {
            randomMasses.push_back(_dists[i](_rndm));
        }
    }

    return randomMasses;
}

} // namespace TNAnalysis
