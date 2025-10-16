#ifndef TN_UNFOLDINGCONFIG_
#define TN_UNFOLDINGCONFIG_

#include "common/Quantity.h"
#include "common/enums/Unfolding.h"

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace TNAnalysis
{

class UnfoldingConfig
{
public:
    explicit UnfoldingConfig(const std::string &file);

    void print(bool detailed = false) const;
    [[nodiscard]] std::string typeString() const;

    void setTestMode();
    void setStressTestMode();

    [[nodiscard]] bool pseudoData() const { return _pseudoData; }
    [[nodiscard]] bool normalized() const { return _normalized; }
    [[nodiscard]] Unfolding::Type type() const { return _type; }
    [[nodiscard]] Unfolding::SysMode systematicsMode() const { return _systematicsMode; }
    [[nodiscard]] Unfolding::TheoryMode theoryMode() const { return _theoryMode; }
    [[nodiscard]] Unfolding::AcceptanceMode acceptanceMode() const { return _acceptanceMode; }
    [[nodiscard]] Unfolding::BreakdownMode breakdownMode() const { return _breakdownMode; }
    [[nodiscard]] Unfolding::PlotMode plotMode() const { return _plotMode; }
    [[nodiscard]] uint32_t NToysSys() const { return _toysSys; }
    [[nodiscard]] uint32_t NToysStat() const { return _toysStat; }
    [[nodiscard]] uint32_t NToysTotal() const { return _toysTotal; }
    [[nodiscard]] uint32_t seed() const { return _seed; }
    [[nodiscard]] bool removeOverflowBin() const { return _removeOverflowBin; }
    [[nodiscard]] bool debugPlots() const { return _debugPlots; }

    [[nodiscard]] const std::vector<std::string> &dataStressTestFunctions() const { return _dataStressTestFunctions; }
    [[nodiscard]] const std::unordered_map<Quantity::Type, std::string> &dataStressTestFunctionsMap() const { return _dataStressTestFunctionsMap; }

private:
    bool _pseudoData{};
    bool _normalized{};
    bool _removeOverflowBin{};
    bool _debugPlots{};
#ifdef WITH_ROOUNFOLD
    Unfolding::Type _type{Unfolding::RooUnfoldWithTUnfold};
#else
    Unfolding::Type _type{Unfolding::TUnfoldStandalone};
#endif
    Unfolding::SysMode _systematicsMode{Unfolding::OptionA};
    Unfolding::TheoryMode _theoryMode{Unfolding::TheoryDirect};
    Unfolding::AcceptanceMode _acceptanceMode{Unfolding::AcceptanceMultiplication};
    Unfolding::BreakdownMode _breakdownMode{Unfolding::FullOnly};
    Unfolding::PlotMode _plotMode{Unfolding::MarkerMode};
    uint32_t _toysSys{};
    uint32_t _toysStat{};
    uint32_t _toysTotal{};
    uint32_t _seed{};

    std::vector<std::string> _dataStressTestFunctions;
    std::unordered_map<Quantity::Type, std::string> _dataStressTestFunctionsMap;
};

} // namespace TNAnalysis

#endif // TN_UNFOLDINGCONFIG_
