#ifndef TN_VECTORTOTENSOR_
#define TN_VECTORTOTENSOR_

#include <onnxruntime_c_api.h>
#include <onnxruntime_cxx_api.h>

#include <cstdint>
#include <vector>

namespace TNAnalysis
{

template <typename T>
static Ort::Value vectorToTensor(std::vector<T> &data, const std::vector<std::int64_t> &shape)
{
    const Ort::MemoryInfo memInfo = Ort::MemoryInfo::CreateCpu(OrtAllocatorType::OrtArenaAllocator, OrtMemType::OrtMemTypeDefault);
    auto tensor = Ort::Value::CreateTensor<T>(memInfo, data.data(), data.size(), shape.data(), shape.size());
    return tensor;
};

}; // namespace TNAnalysis

#endif // TN_VECTORTOTENSOR_
