#include "tools/RandomGenerator.h"

#include <cstdint>
#include <random>

namespace TNAnalysis
{

RandomGenerator::RandomGenerator(uint32_t seed)
    : _engine{seed}
{
}

double RandomGenerator::generateNormal()
{
    return _normalDistribution(_engine);
}

uint64_t RandomGenerator::generatePoisson(double mean)
{
    std::poisson_distribution<uint64_t> poissonDistribution(mean);
    return poissonDistribution(_engine);
}

} // namespace TNAnalysis
