#ifndef TN_SIMPLEFIT_
#define TN_SIMPLEFIT_

#include <TH1.h>

#include <cstddef>
#include <memory>
#include <vector>

namespace TNAnalysis
{

class SimpleFit
{
public:
    SimpleFit(std::vector<TH1 *> prediction,
              std::unique_ptr<TH1> data,
              std::vector<size_t> fitIndices);

    double fitOne(double x);

    std::vector<double> results() { return _results; }

private:
    std::vector<TH1 *> _prediction;
    std::unique_ptr<TH1> _data;
    std::vector<size_t> _fitIndices;

    std::vector<double> _results;
};

} // namespace TNAnalysis

#endif // TN_SIMPLEFIT_
