#ifndef TN_RANDOMMANAGER_
#define TN_RANDOMMANAGER_

#include <cstddef>
#include <cstdint>
#include <random>
#include <string>
#include <vector>

namespace TNAnalysis
{

class RandomManager
{
public:
    explicit RandomManager(uint16_t jobNumber,
                           const std::string &file,
                           const std::vector<float> &signalMasses,
                           const std::vector<float> &signalMassRange,
                           const bool &isSignal);
    std::vector<double> generateRandomMass();

private:
    std::vector<float> _signalMasses;
    bool _isSignal{false};
    std::size_t _signalMassesSize{};

    std::mt19937 _rndm;
    std::vector<std::uniform_real_distribution<double>> _dists;
};

}; // namespace TNAnalysis

#endif // TN_RANDOMMANAGER_
