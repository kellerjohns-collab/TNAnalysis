#include "fill/SampleInfoManager.h"

#include "common/Constants.h"
#include "common/Helpers.h"
#include "common/enums/Particles.h"
#include "common/errors/Exceptions.h"
#include "config/GlobalConfig.h"
#include "config/XSectionsConfig.h"

#include <TFile.h>
#include <TH1.h>
#include <TKey.h>
#include <TObject.h>

#include <array>
#include <cstdint>
#include <iostream>
#include <map>
#include <memory>
#include <regex>
#include <string>
#include <vector>

namespace
{
constexpr int binInitialSumOfWeights = 2;
constexpr int binInitialSumOfSquaredWeights = 3;

const std::regex regexCBK("CutBookkeeper_([0-9]+)_([0-9]+)_([A-Za-z0-9_.]+)");

const std::array<uint32_t, 4> run2Runs{TNAnalysis::RunNumberMC16a, TNAnalysis::RunNumberMC16d, TNAnalysis::RunNumberMC16e, TNAnalysis::RunNumberTruth};
} // namespace

namespace TNAnalysis
{

SampleInfoManager::SampleInfoManager(XSectionsConfig *config,
                                     TFile *file,
                                     bool isMC,
                                     const std::string &id)
    : _config(config),
      _isMC(isMC)
{
    if (!isMC) {
        return;
    }

    // Initialize maps
    for (const uint32_t run : run2Runs) {
        _luminosityWeightMap.emplace(run, std::map<uint32_t, double>());
        _initialSumOfWeightsMap.emplace(run, std::map<std::string, double>());
        _initialSumOfSquaredWeightsMap.emplace(run, std::map<std::string, double>());
    }

    // Signal mass detection
    if (id.find("signal") != std::string::npos) {
        _isSignal = true;
        std::cout << "These samples are signal samples\n";

        const std::regex numberRegex("\\d+"); // Assume mass(es) is(are) a sequence of digits
        std::sregex_iterator iter(id.begin(), id.end(), numberRegex);
        const std::sregex_iterator end;

        while (iter != end) {
            _signalMasses.push_back(std::stof(iter->str()));
            ++iter;
        }

        std::cout << "Signal sample masses: ";
        for (const float mass : _signalMasses) {
            std::cout << mass << ' ';
        }
        std::cout << '\n';
    }

    if (id.find("Wjets") != std::string::npos || id.find("Zjets") != std::string::npos
        || id.find("diboson") != std::string::npos || id.find("multiboson") != std::string::npos) {
        std::cout << "These MC samples are generated with Sherpa\n";
        _isSherpa = true;
    }

    if (id.find("fast") != std::string::npos) {
        std::cout << "These MC samples are simulated with Fast Simulation\n";
        _isFastSim = true;
    }

    if (id.find("ttbar") != std::string::npos) {
        std::cout << "These MC samples are ttbar\n";
        _isTTbar = true;

        if (id.find("HFlight") != std::string::npos) {
            _hfType = HFClassification::Light;
        } else if (id.find("HF1c") != std::string::npos) {
            _hfType = HFClassification::SingleCharm;
        } else if (id.find("HF2cNo1C") != std::string::npos) {
            _hfType = HFClassification::MultiNoDoubleCharm;
        } else if (id.find("HF1C") != std::string::npos) {
            _hfType = HFClassification::DoubleCharm;
        } else if (id.find("HF2c") != std::string::npos) {
            _hfType = HFClassification::MultiCharm;
        } else if (id.find("HF1b") != std::string::npos) {
            _hfType = HFClassification::SingleBottom;
        } else if (id.find("HF2bNo1B") != std::string::npos) {
            _hfType = HFClassification::MultiNoDoubleBottom;
        } else if (id.find("HF1B") != std::string::npos) {
            _hfType = HFClassification::DoubleBottom;
        } else if (id.find("HF2b") != std::string::npos) {
            _hfType = HFClassification::MultiBottom;
        }
    }

    if (id.find("ttH") != std::string::npos) {
        std::cout << "These MC samples are ttH\n";
        _isTTH = true;

        if (id.find("ttH_cc") != std::string::npos) {
            _ttHType = HiggsClassification::Charm;
        } else if (id.find("ttH_bb") != std::string::npos) {
            _ttHType = HiggsClassification::Bottom;
        } else if (id.find("ttH_other") != std::string::npos) {
            _ttHType = HiggsClassification::Other;
        }
    }

    if (id.find("MiNNLO") != std::string::npos) {
        std::cout << "These MC samples have broken metadata\n";
        _isBroken = true;
    }

    loadLuminosityData(file);
}

void SampleInfoManager::loadLuminosityData(TFile *file)
{
    for (TObject *obj : *file->GetListOfKeys()) {
        auto *key = dynamic_cast<TKey *>(obj);
        if (key->IsFolder()) {
            continue;
        }

        const std::string keyName = key->GetName();
        if (keyName.find("CutBookkeeper_") == std::string::npos) {
            continue;
        }

        std::smatch match;
        if (!std::regex_match(keyName, match, regexCBK)) {
            continue;
        }

        const uint32_t dsid = std::stol(match[1].str());
        const uint32_t runNumber = std::stol(match[2].str());
        const std::string sysSuffix = match[3].str();
        const std::string id = std::to_string(dsid) + "_" + sysSuffix;

        if (runNumber == RunNumberTruth) {
            _isTruthDerivation = true;
        }

        if (!contains(_dsids, dsid)) {
            _dsids.push_back(dsid);
        }

        std::map<std::string, double> &mapSumOfWeights = _initialSumOfWeightsMap.at(runNumber);
        std::map<std::string, double> &mapSumOfSquaredWeights = _initialSumOfSquaredWeightsMap.at(runNumber);

        std::unique_ptr<TH1> metadataHist(file->Get<TH1>(keyName.c_str()));
        if (metadataHist == nullptr) {
            throw MetadataError(std::to_string(runNumber));
        }

        const double sumOfWeights = metadataHist->GetBinContent(binInitialSumOfWeights);
        const double sumOfSquaredWeights = metadataHist->GetBinContent(binInitialSumOfSquaredWeights);
        if (_verbose) {
            std::cout << "  " << dsid << " initial sum of weights for run " << runNumber << " and sys. " << sysSuffix << ": " << sumOfWeights << '\n';
        }

        mapSumOfWeights.emplace(id, sumOfWeights);
        mapSumOfSquaredWeights.emplace(id, sumOfSquaredWeights);

        if (brokenMetadata(dsid)) {
            const std::string idPrevious = std::to_string(dsid - 1) + "_" + sysSuffix;
            const double sumOfWeightsTotal = mapSumOfWeights.at(idPrevious) + sumOfWeights;
            const double sumOfSquaredWeightsTotal = mapSumOfSquaredWeights.at(idPrevious) + sumOfSquaredWeights;
            mapSumOfWeights.at(id) = sumOfWeightsTotal;
            mapSumOfWeights.at(idPrevious) = sumOfWeightsTotal;
            mapSumOfSquaredWeights.at(id) = sumOfSquaredWeightsTotal;
            mapSumOfSquaredWeights.at(idPrevious) = sumOfSquaredWeightsTotal;
        }
    }

    // Luminosity weight calculation
    for (const uint32_t dsid : _dsids) {
        const double xsec = brokenMetadata(dsid) ? _config->get(dsid - 1) : _config->get(dsid);

        if (_verbose) {
            std::cout << "Metadata for MC sample with DSID " << dsid << ":\n";
            std::cout << "  " << dsid << " x-section: " << xsec << '\n';
        }

        for (const uint32_t runNumber : run2Runs) {
            const double sumOfWeights = initialSumOfWeightsForSys(runNumber, dsid, std::string(Systematics::TreeNominal));

            _luminosityWeightMap[runNumber].emplace(dsid, xsec * GlobalConfig::luminosity(runNumber) / sumOfWeights);
            if (sumOfWeights > 0) {
                std::cout << "  " << dsid << " event luminosity weight for run " << runNumber << ": " << _luminosityWeightMap[runNumber][dsid] << '\n';
            }
        }
    }
}

double SampleInfoManager::luminosityWeight(uint32_t runNumber,
                                           uint32_t dsid) const
{
    if (_isTruthDerivation) {
        return _luminosityWeightMap.at(RunNumberTruth).at(dsid);
    }
    return _luminosityWeightMap.at(runNumber).at(dsid);
}

double SampleInfoManager::initialSumOfWeightsForSys(uint32_t runNumber,
                                                    uint32_t dsid,
                                                    const std::string &sys) const
{
    std::string sysName = sys;
    if (sysName.empty()) {
        sysName = Systematics::TreeNominal;
    }

    const std::string id = std::to_string(dsid) + "_" + sysName;
    const std::map<std::string, double> &map = _initialSumOfWeightsMap.at(runNumber);
    auto it = map.find(id);
    if (it != map.end()) {
        return it->second;
    }

    if ((_isTruthDerivation && runNumber != RunNumberTruth) || (!_isTruthDerivation && runNumber == RunNumberTruth)) {
        return 0;
    }

    // TODO(tadej): Disable the metadata error for now as we move towards per-campaign processing
    // throw MetadataError(std::to_string(runNumber));
    return 0;
}

double SampleInfoManager::totalInitialSumOfWeights() const
{
    double value{};
    const std::vector<uint32_t> runs(_isTruthDerivation ? run2Runs.end() - 1 : run2Runs.begin(), _isTruthDerivation ? run2Runs.end() : run2Runs.end() - 1);
    for (const uint32_t runNumber : runs) {
        for (const uint32_t dsid : _dsids) {
            value += _initialSumOfWeightsMap.at(runNumber).at(std::to_string(dsid) + "_" + std::string(Systematics::TreeNominal));
        }
    }
    return value;
}

double SampleInfoManager::totalInitialSumOfSquaredWeights() const
{
    double value{};
    const std::vector<uint32_t> runs(_isTruthDerivation ? run2Runs.end() - 1 : run2Runs.begin(), _isTruthDerivation ? run2Runs.end() : run2Runs.end() - 1);
    for (const uint32_t runNumber : runs) {
        for (const uint32_t dsid : _dsids) {
            value += _initialSumOfSquaredWeightsMap.at(runNumber).at(std::to_string(dsid) + "_" + std::string(Systematics::TreeNominal));
        }
    }
    return value;
}

bool SampleInfoManager::brokenMetadata(uint32_t dsid) const
{
    if (!_isBroken) {
        return false;
    }

    return ((_dsids.front() == 950735 && (dsid == 950736 || dsid == 950738))      // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            || (_dsids.front() == 950736 && (dsid == 950737 || dsid == 950739))); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
}

} // namespace TNAnalysis
