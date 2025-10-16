#include "fill/readers/BaseReader.h"

#include "fill/SampleInfoManager.h"

#include <cstdint>

namespace TNAnalysis
{

double BaseReader::getLuminosityWeight(uint32_t runNumber,
                                       uint32_t dsid)
{
    return _sampleInfo->luminosityWeight(runNumber, dsid);
}

} // namespace TNAnalysis
