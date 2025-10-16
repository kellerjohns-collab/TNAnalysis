#include "config/UnfoldingConfig.h"
#include "common/Quantity.h"
#include "common/enums/Unfolding.h"

#include <libs/json.hpp>
using json = nlohmann::json;

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace TNAnalysis
{

UnfoldingConfig::UnfoldingConfig(const std::string &file)
{
    // Read a the JSON config file
    std::ifstream i(file);
    json j;
    i >> j;

    json global = j["global"];
    if (!global.is_object()) {
        return;
    }

    // Unfolding
    _pseudoData = global["unfoldingPseudoData"].is_boolean() ? global["unfoldingPseudoData"].get<bool>() : false;
    _normalized = global["unfoldingNormalized"].is_boolean() ? global["unfoldingNormalized"].get<bool>() : false;
#ifdef WITH_ROOUNFOLD
    const Unfolding::Type defaultUnfoldingType = Unfolding::RooUnfoldWithTUnfold;
#else
    const Unfolding::Type defaultUnfoldingType = Unfolding::TUnfoldStandalone;
#endif
    _type = global["unfoldingType"].is_number_integer() ? static_cast<Unfolding::Type>(global["unfoldingType"].get<int>()) : defaultUnfoldingType;
    _systematicsMode = global["unfoldingSystematicsMode"].is_number_integer() ? static_cast<Unfolding::SysMode>(global["unfoldingSystematicsMode"].get<int>()) : Unfolding::OptionA;
    _theoryMode = global["unfoldingTheoryMode"].is_number_integer() ? static_cast<Unfolding::TheoryMode>(global["unfoldingTheoryMode"].get<int>()) : Unfolding::TheoryDirect;
    _acceptanceMode = global["unfoldingAcceptanceMode"].is_number_integer() ? static_cast<Unfolding::AcceptanceMode>(global["unfoldingAcceptanceMode"].get<int>()) : Unfolding::AcceptanceMultiplication;
    _breakdownMode = global["unfoldingBreakdownMode"].is_number_integer() ? static_cast<Unfolding::BreakdownMode>(global["unfoldingBreakdownMode"].get<int>()) : Unfolding::FullOnly;
    _plotMode = global["unfoldingPlotMode"].is_number_integer() ? static_cast<Unfolding::PlotMode>(global["unfoldingPlotMode"].get<int>()) : Unfolding::MarkerMode;
    _toysSys = global["unfoldingNToysSys"].is_number_integer() ? global["unfoldingNToysSys"].get<int>() : 0;
    _toysStat = global["unfoldingNToysStat"].is_number_integer() ? global["unfoldingNToysStat"].get<int>() : 0;
    _toysTotal = global["unfoldingNToysTotal"].is_number_integer() ? global["unfoldingNToysTotal"].get<int>() : 0;
    _seed = global["unfoldingSeed"].is_number_integer() ? global["unfoldingSeed"].get<int>() : 12345; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    _removeOverflowBin = global["unfoldingRemoveOverflowBin"].is_boolean() ? global["unfoldingRemoveOverflowBin"].get<bool>() : false;
    _debugPlots = global["unfoldingDebugPlots"].is_boolean() ? global["unfoldingDebugPlots"].get<bool>() : false;

    // Job overrides
    json job = j["job"];
    if (!job.is_object()) {
        return;
    }

    if (job.contains("unfoldingDataStressTestFunctions")) {
        const json &list = job["unfoldingDataStressTestFunctions"];
        if (list.is_array() && !list.empty()) {
            _dataStressTestFunctions = list.get<std::vector<std::string>>();
        }
    }
    if (_dataStressTestFunctions.empty()) {
        _dataStressTestFunctions = {"pol1", "pol2", "expo"};
    }

    if (job.contains("unfoldingDataStressTestFunctionsMap")) {
        const json &dict = job["unfoldingDataStressTestFunctionsMap"];
        if (dict.is_object() && !dict.empty()) {
            for (const auto &[quantityId, function] : dict.items()) {
                _dataStressTestFunctionsMap.emplace(static_cast<Quantity::Type>(std::stoi(quantityId)), function.get<std::string>());
            }
        }
    }
}

void UnfoldingConfig::print(bool detailed) const
{
    std::cout << "Unfolding pseudo-data: " << _pseudoData << '\n';
    std::cout << "Unfolding normalized: " << _normalized << '\n';
    std::cout << "Unfolding type: " << Unfolding::typeToString(_type) << '\n';
    std::cout << "Unfolding systematics mode: " << Unfolding::sysModeToString(_systematicsMode) << '\n';
    std::cout << "Unfolding theory mode: " << Unfolding::theoryModeToString(_theoryMode) << '\n';
    std::cout << "Unfolding acceptance mode: " << Unfolding::acceptanceModeToString(_acceptanceMode) << '\n';
    if (detailed) {
        std::cout << "Unfolding N toys:\n";
        std::cout << "  statistics: " << _toysStat << '\n';
        std::cout << "  systematics (individual): " << _toysSys << '\n';
        std::cout << "  systematics (total): " << _toysTotal << '\n';
        std::cout << "Unfolding seed: " << _seed << '\n';

        if (!_dataStressTestFunctions.empty()) {
            std::cout << "Unfolding data stress test functions:";
            for (const std::string &function : _dataStressTestFunctions) {
                std::cout << " " << function;
            }
            std::cout << '\n';
        }
        if (!_dataStressTestFunctionsMap.empty()) {
            std::cout << "Unfolding data stress test functions map:\n";
            for (const auto &[quantity, function] : _dataStressTestFunctionsMap) {
                std::cout << "  " << Quantity::name(quantity) << ": " << function << '\n';
            }
        }
    }

    std::cout << '\n';
}

std::string UnfoldingConfig::typeString() const
{
    std::string unfoldingTypeString = Unfolding::typeToString(_type);
    unfoldingTypeString.append("_").append(Unfolding::sysModeToString(_systematicsMode)).append("_").append(_pseudoData ? "pseudodata" : "data");

    const std::string unfoldingTheoryString = Unfolding::theoryModeToString(_theoryMode);
    if (!unfoldingTheoryString.empty()) {
        unfoldingTypeString.append("_").append(unfoldingTheoryString);
    }

    const std::string unfoldingAcceptanceString = Unfolding::acceptanceModeToString(_acceptanceMode);
    if (!unfoldingAcceptanceString.empty()) {
        unfoldingTypeString.append("_").append(unfoldingAcceptanceString);
    }

    if (_normalized) {
        unfoldingTypeString.append("_normalized");
    }

    return unfoldingTypeString;
}

void UnfoldingConfig::setTestMode()
{
    _toysStat = 1000;  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    _toysSys = 1000;   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    _toysTotal = 1000; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
}

void UnfoldingConfig::setStressTestMode()
{
    _acceptanceMode = Unfolding::AcceptanceSubtraction;
}

} // namespace TNAnalysis
