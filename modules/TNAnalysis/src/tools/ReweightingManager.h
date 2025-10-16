#ifndef TN_REWEIGHTINGMANAGER_
#define TN_REWEIGHTINGMANAGER_

#include "common/Quantity.h"
#include "common/enums/Systematics.h"

#include <TF1.h>
#include <TFile.h>
#include <TH1.h>

#include <map>
#include <memory>

namespace TNAnalysis
{

class ReweightingManager
{
public:
    explicit ReweightingManager(std::unique_ptr<TFile> file);

    [[nodiscard]] double getWeight(Quantity::Type quantity,
                                   Systematics::Category sys,
                                   double value);

private:
    [[nodiscard]] double getWeightLinear(Quantity::Type quantity,
                                         double value);

    [[nodiscard]] double getWeightData(Quantity::Type quantity,
                                       double value);

    std::map<Quantity::Type, std::unique_ptr<TF1>> _functionMapData;
    std::map<Quantity::Type, std::unique_ptr<TH1>> _histMapLinear;
    std::map<Quantity::Type, std::unique_ptr<TH1>> _histMapData;
    std::unique_ptr<TFile> _file;
};

}; // namespace TNAnalysis

#endif // TN_REWEIGHTINGMANAGER_
