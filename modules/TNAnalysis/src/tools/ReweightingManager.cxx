#include "tools/ReweightingManager.h"

#include "common/Constants.h"
#include "common/Quantity.h"
#include "common/enums/Systematics.h"
#include "common/errors/Exceptions.h"
#include "common/errors/IOError.h"
#include "common/errors/InternalError.h"

#include <TF1.h>
#include <TFile.h>
#include <TH1.h>

#include <algorithm>
#include <memory>
#include <string>
#include <utility>

namespace TNAnalysis
{

ReweightingManager::ReweightingManager(std::unique_ptr<TFile> file)
    : _file(std::move(file)) {}

double ReweightingManager::getWeight(Quantity::Type quantity,
                                     Systematics::Category sys,
                                     double value)
{
    if (sys == Systematics::StressTestLinear) {
        return getWeightLinear(quantity, value);
    }

    if (sys == Systematics::StressTestData) {
        return getWeightData(quantity, value);
    }

    throw RuntimeError("sys", InternalError::UndefinedBehaviour);
}

double ReweightingManager::getWeightLinear(Quantity::Type quantity,
                                           double value)
{
    auto it = _histMapLinear.find(quantity);
    if (it == _histMapLinear.end()) {
        std::string name = "signal";
        name.append("_").append(Quantity::name(Quantity::toTruth(quantity)));

        auto *hist = _file->Get<TH1D>(name.c_str());
        if (hist == nullptr) {
            throw RuntimeError(name, IOError::InputHistogramMissing);
        }

        auto add = _histMapLinear.emplace(quantity, std::unique_ptr<TH1>(hist));
        it = add.first;
    }

    int bin = it->second->FindBin(value);
    if (bin == 0) {
        bin = 1;
    } else if (bin == it->second->GetNbinsX() + 1) {
        bin = it->second->GetNbinsX();
    }

    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
    return ((bin - 1.0) / it->second->GetNbinsX()) + 0.5;
}

double ReweightingManager::getWeightData(Quantity::Type quantity,
                                         double value)
{
    auto it = _functionMapData.find(quantity);
    if (it == _functionMapData.end()) {
        std::string name = "inversion_weight_function";
        name.append("_").append(Quantity::name(quantity)).append("_").append(Systematics::TreeNominal);

        auto *function = _file->Get<TF1>(name.c_str());
        if (function == nullptr) {
            throw RuntimeError(name, IOError::InputFunctionMissing);
        }

        auto add = _functionMapData.emplace(quantity, std::unique_ptr<TF1>(function));
        it = add.first;
    }

    auto hit = _histMapData.find(quantity);
    if (hit == _histMapData.end()) {
        std::string name = "inversion_unfolding_ratio";
        name.append("_").append(Quantity::name(quantity)).append("_").append(Systematics::TreeNominal);

        auto *hist = _file->Get<TH1D>(name.c_str());
        if (hist == nullptr) {
            throw RuntimeError(name, IOError::InputHistogramMissing);
        }

        auto add = _histMapData.emplace(quantity, std::unique_ptr<TH1>(hist));
        hit = add.first;
    }

    value = std::max(value, hit->second->GetXaxis()->GetXmax());

    return it->second->Eval(value);
}

} // namespace TNAnalysis
