#ifndef TN_GLOBALCONFIG_
#define TN_GLOBALCONFIG_

#include "common/enums/Config.h"
#include "common/enums/Plotting.h"
#include "common/enums/WorkingPoints.h"

#include <cstdint>
#include <string>
#include <vector>

namespace TNAnalysis
{

class GlobalConfig
{
public:
    explicit GlobalConfig(const std::string &file);

    // Global defines
    static double luminosity(uint32_t runNumber);

    [[nodiscard]] float sqrtS() const { return _sqrtS; }

    [[nodiscard]] const bool &isLegacy() const { return _isLegacy; }

    // Global flags
    [[nodiscard]] double eventWeightThreshold() const { return _eventWeightThreshold; }
    [[nodiscard]] double sherpaWeightThreshold() const { return _sherpaWeightThreshold; }
    [[nodiscard]] Truth::Mode truthMode() const { return _truthMode; }
    [[nodiscard]] bool truthMCTC() const { return _truthMCTC; }
    [[nodiscard]] bool truthMCTCChargeFlipFallback() const { return _truthMCTCChargeFlipFallback; }
    [[nodiscard]] bool enableFJVT() const { return _enableFJVT; }
    [[nodiscard]] bool enableBJets() const { return _enableBJets; }
    [[nodiscard]] bool enableCJets() const { return _enableCJets; }
    [[nodiscard]] bool enablePhotons() const { return _enablePhotons; }
    [[nodiscard]] bool enableLightLeptons() const { return _enableLightLeptons; }
    [[nodiscard]] bool enableTaus() const { return _enableTaus; }
    [[nodiscard]] bool enableTruth() const { return _enableTruth; }
    [[nodiscard]] bool enableTruthOverlapRemoval() const { return _enableTruthOverlapRemoval; }
    [[nodiscard]] bool usePDF4LHC() const { return _usePDF4LHC; }
    [[nodiscard]] bool disableTriggerMatching() const { return _disableTriggerMatching; }
    [[nodiscard]] ORSelection::Mode ORSelection() const { return _orSelection; }

    // Global metadata
    [[nodiscard]] Publication::Type publication() const { return _publication; }
    void setPublication(Publication::Type type) { _publication = type; }
    [[nodiscard]] const std::vector<std::string> &fittedBackgrounds() const { return _fittedBackgrounds; }
    [[nodiscard]] const std::vector<float> &signalMassRange() const { return _signalMassRange; }
    [[nodiscard]] const std::vector<float> &signals() const { return _signals; }

    // Global cuts
    [[nodiscard]] double jetPtMin() const { return _jetPtMin; }
    [[nodiscard]] double jetEtaMax() const { return _jetEtaMax; }
    [[nodiscard]] double electronPtMin() const { return _electronPtMin; }
    [[nodiscard]] double muonPtMin() const { return _muonPtMin; }
    [[nodiscard]] double muonHighPtThreshold() const { return _muonHighPtThreshold; }
    [[nodiscard]] double tauPtMin() const { return _tauPtMin; }
    [[nodiscard]] double photonPtMin() const { return _photonPtMin; }
    [[nodiscard]] double leadingLeptonPairPtMin() const { return _leadingLeptonPairPtMin; }
    [[nodiscard]] double WCandidateMassMin() const { return _candidateMassWMin; }
    [[nodiscard]] double WCandidateMassMax() const { return _candidateMassWMax; }
    [[nodiscard]] double ZCandidateMassMin() const { return _candidateMassZMin; }
    [[nodiscard]] double ZCandidateMassMax() const { return _candidateMassZMax; }
    [[nodiscard]] bool ZCandidateIncludeSS() const { return _candidateZIncludeSS; }
    [[nodiscard]] double HCandidateMassMin() const { return _candidateMassHMin; }
    [[nodiscard]] double HCandidateMassMax() const { return _candidateMassHMax; }

    // Global working points
    [[nodiscard]] ElectronID::Type electronIdTight() const { return _electronIdTight; }
    [[nodiscard]] bool electronIdEqual() const { return _electronIdEqual; }
    [[nodiscard]] ElectronIsolation::Type electronIsolation() const { return _electronIsolation; }
    [[nodiscard]] bool alternativeElectronSelection() const { return _alternativeElectronSelection; }
    [[nodiscard]] MuonReco::Type muonRecoTight() const { return _muonRecoTight; }
    [[nodiscard]] bool muonRecoEqual() const { return _muonRecoEqual; }
    [[nodiscard]] MuonIsolation::Type muonIsolation() const { return _muonIsolation; }
    [[nodiscard]] TauID::Type tauIdLoose() const { return _tauIdLoose; }
    [[nodiscard]] TauID::Type tauIdTight() const { return _tauIdTight; }
    [[nodiscard]] PhotonIsolation::Type photonIsolation() const { return _photonIsolation; }
    [[nodiscard]] FlavourTagging::Type flavourTagging() const { return _flavourTagging; }
    [[nodiscard]] int flavourTaggingEff() const { return _flavourTaggingEff; }

    [[nodiscard]] bool vetoSameFlavourLeptons() const { return _vetoSameFlavourLeptons; }
    [[nodiscard]] StatEnhancementTT::Mode statEnhancementTT() const { return _statEnhancementTT; }
    void setStatEnhancementTT(StatEnhancementTT::Mode mode) { _statEnhancementTT = mode; }

    // Heavy flavour systematics
    [[nodiscard]] bool enableHeavyFlavourSys() const { return _enableHeavyFlavourSys; }
    [[nodiscard]] double heavyFlavourBScale() const { return _heavyFlavourBScale; }
    [[nodiscard]] double heavyFlavourCScale() const { return _heavyFlavourCScale; }
    [[nodiscard]] double heavyFlavourLightBScale() const { return _heavyFlavourLightBScale; }
    [[nodiscard]] double heavyFlavourLightCScale() const { return _heavyFlavourLightCScale; }

    // Fakes
    [[nodiscard]] double fakeError() const { return _fakeError; }

    // Override helpers
    void overrideElectronIdTight(ElectronID::Type id);
    void overrideMuonRecoTight(MuonReco::Type reco);

private:
    // Global defines
    float _sqrtS;
    std::string _label;

    bool _isLegacy;

    // Global flags
    double _eventWeightThreshold;
    double _sherpaWeightThreshold;
    Truth::Mode _truthMode;
    bool _truthMCTC{};
    bool _truthMCTCChargeFlipFallback{};
    bool _enableFJVT{};
    bool _enableBJets{};
    bool _enableCJets{};
    bool _enablePhotons{};
    bool _enableLightLeptons{true};
    bool _enableTaus{};
    bool _enableTruth{};
    bool _enableTruthOverlapRemoval{};
    bool _usePDF4LHC{true};
    bool _disableTriggerMatching{};
    bool _candidateZIncludeSS{};
    ORSelection::Mode _orSelection;

    // Global metadata
    Publication::Type _publication;
    std::vector<std::string> _fittedBackgrounds;
    std::vector<float> _signalMassRange;
    std::vector<float> _signals;

    // Global cuts
    double _jetPtMin;
    double _jetEtaMax;
    double _electronPtMin;
    double _muonPtMin;
    double _muonHighPtThreshold;
    double _tauPtMin;
    double _photonPtMin;
    double _leadingLeptonPairPtMin;
    double _candidateMassWMin;
    double _candidateMassWMax;
    double _candidateMassZMin;
    double _candidateMassZMax;
    double _candidateMassHMin;
    double _candidateMassHMax;

    // Global working points
    bool _electronIdEqual;
    bool _muonRecoEqual;
    bool _alternativeElectronSelection;
    bool _vetoSameFlavourLeptons;
    ElectronID::Type _electronIdTight;
    ElectronIsolation::Type _electronIsolation;
    MuonReco::Type _muonRecoTight;
    MuonIsolation::Type _muonIsolation;
    TauID::Type _tauIdLoose;
    TauID::Type _tauIdTight;
    PhotonIsolation::Type _photonIsolation;
    FlavourTagging::Type _flavourTagging;
    int _flavourTaggingEff;

    StatEnhancementTT::Mode _statEnhancementTT;

    // Heavy flavour sys
    bool _enableHeavyFlavourSys{};
    double _heavyFlavourBScale{};
    double _heavyFlavourCScale{};
    double _heavyFlavourLightBScale{};
    double _heavyFlavourLightCScale{};

    // Fakes
    double _fakeError;
};

} // namespace TNAnalysis

#endif // TN_GLOBALCONFIG_
