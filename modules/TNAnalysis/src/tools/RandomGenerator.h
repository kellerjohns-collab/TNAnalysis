#ifndef TN_RANDOMGENERATOR_
#define TN_RANDOMGENERATOR_

#include <cstdint>
#include <random>

namespace TNAnalysis
{

class RandomGenerator
{
public:
    explicit RandomGenerator(uint32_t seed);

    double generateNormal();
    uint64_t generatePoisson(double mean);

private:
    std::mt19937_64 _engine;
    std::normal_distribution<double> _normalDistribution;
};

} // namespace TNAnalysis

#endif // TN_SIMPLEFIT_
