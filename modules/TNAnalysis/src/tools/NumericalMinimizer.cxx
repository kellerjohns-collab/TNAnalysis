#include "tools/NumericalMinimizer.h"

#include "common/Constants.h"

#include <Fit/ParameterSettings.h>
#include <Math/Factory.h>
#include <Math/Functor.h>

#include <TH1.h>

#include <gsl/span>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis
{

NumericalMinimizer::NumericalMinimizer(std::vector<std::unique_ptr<TH1>> prediction,
                                       std::unique_ptr<TH1> data,
                                       std::vector<int> fitIndices)
    : _prediction(std::move(prediction)),
      _data(std::move(data)),
      _fitIndices(std::move(fitIndices))
{
    NumericalMinimization1D();

    ROOT::Fit::ParameterSettings pars;
    for (size_t i = 0; i < _fitIndices.size(); i++) {
        _min->GetVariableSettings(i, pars);
        _results.push_back(pars.Value());
    }
}

void NumericalMinimizer::NumericalMinimization1D(const std::string &minName,
                                                 const std::string &algoName)
{
    _min = std::unique_ptr<ROOT::Math::Minimizer>(ROOT::Math::Factory::CreateMinimizer(minName, algoName));

    _min->SetMaxFunctionCalls(FIT_ITERATIONS); // for Minuit/Minuit2
    _min->SetMaxIterations(FIT_ITERATIONS);    // for GSL
    _min->SetTolerance(FIT_PRECISION);
    _min->SetPrintLevel(1);

    const ROOT::Math::Functor f(this, &NumericalMinimizer::LogLikelihood1D, 1);

    _min->SetFunction(f);

    const double stepSize = FIT_PRECISION;
    for (size_t i = 0; i < _fitIndices.size(); i++) {
        _min->SetVariable(i, ("mu" + std::to_string(_fitIndices[i])), 0, stepSize);
        _min->SetVariableLowerLimit(i, stepSize);
    }

    _min->Minimize();
}

double NumericalMinimizer::LogLikelihood1D(const double *parameters)
{
    const auto x = gsl::span<const double>(parameters, _fitIndices.size());

    double value = 0;
    for (int i = 1; i <= _data->GetNbinsX(); i++) {
        double sum = 0;
        for (size_t j = 0; j < _prediction.size(); j++) {
            const std::unique_ptr<TH1> &hist = _prediction[j];
            if (hist->GetBinContent(i) < 0) {
                continue;
            }

            auto f = std::ranges::find(_fitIndices, j);
            if (f != _fitIndices.end()) {
                sum += x[f - _fitIndices.begin()] * hist->GetBinContent(i);
            } else {
                sum += hist->GetBinContent(i);
            }
        }

        if (sum == 0) {
            continue;
        }

        value += _data->GetBinContent(i) * log(sum) - sum;
    }

    return -value;
}

} // namespace TNAnalysis
