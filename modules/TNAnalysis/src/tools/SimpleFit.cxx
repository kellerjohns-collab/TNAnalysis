#include "tools/SimpleFit.h"

#include "common/Constants.h"

#include <TH1.h>

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

namespace TNAnalysis
{

SimpleFit::SimpleFit(std::vector<TH1 *> prediction,
                     std::unique_ptr<TH1> data,
                     std::vector<size_t> fitIndices)
    : _prediction(std::move(prediction)),
      _data(std::move(data)),
      _fitIndices(std::move(fitIndices))
{
    double x1 = 1;
    double x2 = fitOne(x1);
    std::cout << x2 << '\n';
    while (std::abs(x2 - x1) > FIT_PRECISION) {
        x1 = x2;
        x2 = fitOne(x1);
        std::cout << x2 << '\n';
    }

    _results = {x2};
}

double SimpleFit::fitOne(double x)
{
    double sum{};
    double scale{};
    for (int i = 1; i <= _data->GetNbinsX(); i++) {
        double numerator{};
        double denominator{};
        for (size_t j = 0; j < _prediction.size(); j++) {
            const TH1 *hist = _prediction[j];
            if (hist->GetBinContent(i) <= 0) {
                continue;
            }

            auto f = std::ranges::find(_fitIndices, j);
            if (f != _fitIndices.end()) {
                numerator += _data->GetBinContent(i) * hist->GetBinContent(i);
                denominator += x * hist->GetBinContent(i);
                scale += hist->GetBinContent(i);
            } else {
                denominator += hist->GetBinContent(i);
            }
        }

        if (denominator <= 0) {
            denominator = 1;
        }

        sum += numerator / denominator;
    }

    if (scale == 0) {
        return 1;
    }

    return x * sum / scale;
}

} // namespace TNAnalysis
