#ifndef TN_NUMERICALMINIMIZER_
#define TN_NUMERICALMINIMIZER_

#include <Math/Minimizer.h>
#include <TH1.h>

#include <memory>
#include <string>
#include <vector>

namespace TNAnalysis
{

class NumericalMinimizer
{
public:
    NumericalMinimizer(std::vector<std::unique_ptr<TH1>> prediction,
                       std::unique_ptr<TH1> data,
                       std::vector<int> fitIndices);

    void NumericalMinimization1D(const std::string &minName = "Minuit2",
                                 const std::string &algoName = "");
    double LogLikelihood1D(const double *parameters);

    [[nodiscard]] const std::vector<double> &results() { return _results; }

private:
    std::vector<std::unique_ptr<TH1>> _prediction;
    std::unique_ptr<TH1> _data;
    std::vector<int> _fitIndices;

    std::unique_ptr<ROOT::Math::Minimizer> _min;

    std::vector<double> _results;
};

} // namespace TNAnalysis

#endif // TN_NUMERICALMINIMIZER_
