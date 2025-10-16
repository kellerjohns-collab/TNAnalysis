#include "config/GlobalConfig.h"

#include "common/Constants.h"
#include "common/enums/Config.h"
#include "common/enums/Plotting.h"
#include "common/enums/WorkingPoints.h"
#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"

#include <libs/json.hpp>

using json = nlohmann::json;

#include <cfloat>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace TNAnalysis
{

GlobalConfig::GlobalConfig(const std::string &file)
{
    // Read a the JSON config file
    std::ifstream i(file);
    json j;
    i >> j;

    json global = j["global"];
    if (!global.is_object()) {
        throw RuntimeError("global", ConfigError::ConfigurationLoadError);
    }

    // Common
    _sqrtS = global["sqrtS"].get<float>();
    _isLegacy = global["isLegacy"].get<bool>();
    _label = global["label"].get<std::string>();
    _truthMode = static_cast<Truth::Mode>(global["truthMode"].get<int>());
    _truthMCTC = global["truthMCTC"].get<bool>();
    if (global.contains("truthMCTCChargeFlipFallback")) {
        _truthMCTCChargeFlipFallback = global["truthMCTCChargeFlipFallback"].get<bool>();
    }

    _eventWeightThreshold = global["eventWeightThreshold"].get<double>();
    _sherpaWeightThreshold = global["sherpaWeightThreshold"].get<double>();

    _enableFJVT = global["enableFJVT"].get<bool>();
    _enableBJets = global["enableBJets"].get<bool>();
    _enableCJets = global["enableCJets"].get<bool>();
    _enablePhotons = global["enablePhotons"].get<bool>();
    _enableLightLeptons = global["enableLightLeptons"].get<bool>();
    _enableTaus = global["enableTaus"].get<bool>();
    _enableTruth = global["enableTruth"].get<bool>();
    _enableTruthOverlapRemoval = global["enableTruthOverlapRemoval"].get<bool>();
    _usePDF4LHC = global["usePDF4LHC"].get<bool>();
    _disableTriggerMatching = global["disableTriggerMatching"].get<bool>();
    _orSelection = global["ORSelection"].get<ORSelection::Mode>();
    if (!_enableTaus && _orSelection != ORSelection::NoTaus) {
        throw LogicError("ORSelection includes taus, but taus are disabled", ConfigError::ORSelectionMisconfiguration);
    }
    if (_enableTaus && _orSelection == ORSelection::NoTaus) {
        throw LogicError("Taus enabled: Choose an ORSelection that includes taus", ConfigError::ORSelectionMisconfiguration);
    }

    _publication = static_cast<Publication::Type>(global["publication"].get<int>());
    _fittedBackgrounds = global["fittedBackgrounds"].get<std::vector<std::string>>();
    _signalMassRange = global["signalMassRange"].get<std::vector<float>>();
    _signals = global["signals"].get<std::vector<float>>();

    _jetPtMin = global["jetPtMin"].get<double>();
    if (global["jetEtaMax"].is_string() && global["jetEtaMax"].get<std::string>() == "inf") {
        _jetEtaMax = DBL_MAX;
    } else {
        _jetEtaMax = global["jetEtaMax"].get<double>();
    }
    _electronPtMin = global["electronPtMin"].get<double>();
    _muonPtMin = global["muonPtMin"].get<double>();
    _muonHighPtThreshold = global["muonHighPtThreshold"].get<double>();
    _tauPtMin = global["tauPtMin"].get<double>();
    _photonPtMin = global["photonPtMin"].get<double>();
    _leadingLeptonPairPtMin = global["leadingLeptonPairPtMin"].get<double>();
    _candidateMassWMin = global["WCandidateMassMin"].get<double>();
    _candidateMassWMax = global["WCandidateMassMax"].get<double>();
    _candidateMassZMin = global["ZCandidateMassMin"].get<double>();
    _candidateMassZMax = global["ZCandidateMassMax"].get<double>();
    _candidateZIncludeSS = global["ZCandidateIncludeSS"].get<bool>();
    _candidateMassHMin = global["HCandidateMassMin"].get<double>();
    _candidateMassHMax = global["HCandidateMassMax"].get<double>();

    _electronIdTight = static_cast<ElectronID::Type>(global["electronIdTight"].get<int>());
    _electronIdEqual = global["electronIdEqual"].get<bool>();
    _electronIsolation = static_cast<ElectronIsolation::Type>(global["electronIsolation"].get<int>());
    _alternativeElectronSelection = global["alternativeElectronSelection"].get<bool>();
    _muonRecoTight = static_cast<MuonReco::Type>(global["muonRecoTight"].get<int>());
    _muonRecoEqual = global["muonRecoEqual"].get<bool>();
    _muonIsolation = static_cast<MuonIsolation::Type>(global["muonIsolation"].get<int>());
    _tauIdLoose = static_cast<TauID::Type>(global["tauIdLoose"].get<int>());
    _tauIdTight = static_cast<TauID::Type>(global["tauIdTight"].get<int>());
    if (_tauIdTight <= _tauIdLoose) {
        throw LogicError("Tight tau ID WP is looser or equal to Loose WP", ConfigError::WorkingPointMisconfiguration);
    }
    if (_enableTaus && _tauIdLoose == TauID::Baseline && _orSelection != ORSelection::BaselineTaus) {
        throw LogicError("Baseline tau ID WP requires BaselineTaus ORSelection", ConfigError::ORSelectionMisconfiguration);
    }
    if (_enableTaus && _tauIdLoose != TauID::Baseline && _orSelection == ORSelection::BaselineTaus) {
        throw LogicError("BaselineTaus ORSelection should only be used with Baseline tau loose ID WP", ConfigError::ORSelectionMisconfiguration);
    }

    _photonIsolation = static_cast<PhotonIsolation::Type>(global["photonIsolation"].get<int>());
    _flavourTagging = static_cast<FlavourTagging::Type>(global["flavourTagging"].get<int>());
    _flavourTaggingEff = global["flavourTaggingEff"].get<int>();

    _vetoSameFlavourLeptons = global["vetoSameFlavourLeptons"].get<bool>();
    _statEnhancementTT = static_cast<StatEnhancementTT::Mode>(global["statEnhancementTT"].get<int>());

    // Heavy flavour sys
    if (global.contains("enableHeavyFlavourSys")) {
        _enableHeavyFlavourSys = global["enableHeavyFlavourSys"].get<bool>();
    }
    if (global.contains("heavyFlavourBScale")) {
        _heavyFlavourBScale = global["heavyFlavourBScale"].get<double>();
    }
    if (global.contains("heavyFlavourCScale")) {
        _heavyFlavourCScale = global["heavyFlavourCScale"].get<double>();
    }
    if (global.contains("heavyFlavourLightBScale")) {
        _heavyFlavourLightBScale = global["heavyFlavourLightBScale"].get<double>();
    }
    if (global.contains("heavyFlavourLightCScale")) {
        _heavyFlavourLightCScale = global["heavyFlavourLightCScale"].get<double>();
    }

    // Fakes
    _fakeError = global["fakeError"].get<double>();

    // Job overrides
    json job = j["job"];
    if (!job.is_object()) {
        throw RuntimeError("job", ConfigError::ConfigurationLoadError);
    }

    if (job.contains("enableBJets")) {
        _enableBJets = job["enableBJets"].get<bool>();
    }
    if (job.contains("enableCJets")) {
        _enableCJets = job["enableCJets"].get<bool>();
    }
    if (job.contains("enableLightLeptons")) {
        _enableLightLeptons = job["enableLightLeptons"].get<bool>();
    }
    if (job.contains("disableTriggerMatching")) {
        _disableTriggerMatching = job["disableTriggerMatching"].get<bool>();
    }
    if (job["electronPtMin"].get<double>() > 0) {
        _electronPtMin = job["electronPtMin"].get<double>();
    }
    if (job["muonPtMin"].get<double>() > 0) {
        _muonPtMin = job["muonPtMin"].get<double>();
    }
    if (job["muonHighPtThreshold"].get<double>() > 0) {
        _muonHighPtThreshold = job["muonHighPtThreshold"].get<double>();
    }
    if (job["leadingLeptonPairPtMin"].get<double>() > 0) {
        _leadingLeptonPairPtMin = job["leadingLeptonPairPtMin"].get<double>();
    }
    if (job["photonPtMin"].get<double>() > 0) {
        _photonPtMin = job["photonPtMin"].get<double>();
    }
    if (job["jetPtMin"].get<double>() > 0) {
        _jetPtMin = job["jetPtMin"].get<double>();
    }
    if (job["WCandidateMassMin"].get<double>() > 0) {
        _candidateMassWMin = job["WCandidateMassMin"].get<double>();
    }
    if (job["WCandidateMassMax"].get<double>() > 0) {
        _candidateMassWMax = job["WCandidateMassMax"].get<double>();
    }
    if (job["ZCandidateMassMin"].get<double>() > 0) {
        _candidateMassZMin = job["ZCandidateMassMin"].get<double>();
    }
    if (job["ZCandidateMassMax"].get<double>() > 0) {
        _candidateMassZMax = job["ZCandidateMassMax"].get<double>();
    }
    if (job["HCandidateMassMin"].get<double>() > 0) {
        _candidateMassHMin = job["HCandidateMassMin"].get<double>();
    }
    if (job["HCandidateMassMax"].get<double>() > 0) {
        _candidateMassHMax = job["HCandidateMassMax"].get<double>();
    }

    if (job["flavourTagging"].get<int>() >= 0) {
        _flavourTagging = static_cast<FlavourTagging::Type>(job["flavourTagging"].get<int>());
    }
    if (job["flavourTaggingEff"].get<int>() > 0) {
        _flavourTaggingEff = job["flavourTaggingEff"].get<int>();
    }

    if (job["eventWeightThreshold"].get<double>() > 0) {
        _eventWeightThreshold = job["eventWeightThreshold"].get<double>();
    }
    if (job["sherpaWeightThreshold"].get<double>() > 0) {
        _sherpaWeightThreshold = job["sherpaWeightThreshold"].get<double>();
    }

    if (job.find("statEnhancementTT") != job.end()) {
        _statEnhancementTT = static_cast<StatEnhancementTT::Mode>(job["statEnhancementTT"].get<int>());
    }
}

double GlobalConfig::luminosity(uint32_t runNumber)
{
    if (runNumber == RunNumberMC16a) {
        return LuminosityMC16a;
    }
    if (runNumber == RunNumberMC16d) {
        return LuminosityMC16d;
    }
    if (runNumber == RunNumberMC16e) {
        return LuminosityMC16e;
    }
    if (runNumber == RunNumberTruth) {
        return LuminosityFull;
    }

    throw std::runtime_error("undefined");
}

void GlobalConfig::overrideElectronIdTight(ElectronID::Type id)
{
    _electronIdTight = id;
}

void GlobalConfig::overrideMuonRecoTight(MuonReco::Type reco)
{
    _muonRecoTight = reco;
}

} // namespace TNAnalysis
