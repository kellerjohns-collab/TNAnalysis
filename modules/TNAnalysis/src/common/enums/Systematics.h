#ifndef TN_ENUMS_SYSTEMATICS_
#define TN_ENUMS_SYSTEMATICS_

#include <cstdint>
#include <string>

namespace TNAnalysis::Systematics
{

enum Summary : uint8_t {
    TotalSummary,
    ExpectedStatSummary,
    DataStatSummary,
    MCStatSummary,
    JESSummary,
    JERSummary,
    FTagEfficiencySummary,
    LeptonSummary,
    METPileUpSummary,
    FakeFactorsSummary,
    TheoryBackgroundSummary,
    TheorySignalSummary,
    WMassVarSummary,
    DetectorSummary,
    StressTestSummary,
    OtherSummary,
};

enum SummaryTheory : uint8_t {
    TheoryTotalSummary,
    TheoryCrossSectionSummary,
    TheoryDRDSSummary,
    TheoryScaleSummary,
    TheoryPDFSummary,
    TheoryISRFSRSummary,
    TheoryHdampSummary,
    TheoryPtHardSummary,
    TheoryMadSpinSummary,
    TheoryTopRecoilSummary,
    TheoryMTopSummary,
    TheoryGeneratorSummary,
    TheoryShoweringSummary,
    TheoryHeavyFlavourSummary,
    TheoryOtherSummary,
};

enum Type : uint8_t {
    Nominal,
    JESCalibration,
    JERCalibration,
    JetEfficiency,
    FTagEfficiency,
    EgammaCalibration,
    ElectronEfficiency,
    MuonCalibration,
    MuonEfficiency,
    MET,
    PileUp,
    FakeFactors,
    Theory,
    HeavyFlavour,
    WMassVar,
    StressTest,
    Detector,
    Total,
    Unknown
};

enum Category : uint8_t {
    Generic,
    JVT,
    FJVT,
    BTagging,
    Identification,
    Reconstruction,
    Isolation,
    TriggerEff,
    TTVA,
    BadMuonVeto,
    ChargeFlip,
    ECIDS,
    FakeFactorsElectron,
    FakeFactorsMuon,
    HeavyFlavourB,
    HeavyFlavourC,
    TheoryNominal,
    TheoryCrossSection,
    TheoryScaleCombined,
    TheoryScaleRenormalisation,
    TheoryScaleFactorisation,
    TheoryPDFChoice,
    TheoryPDFAlphaSVariation,
    TheoryPDF4LHCAlphaSVariation,
    TheoryEWK,
    TheoryISR,
    TheoryFSR,
    TheoryHdamp,
    TheoryPtHard,
    TheoryMadSpin,
    TheoryTopRecoil,
    TheoryMTop,
    TheoryGeneratorAMCatNLO,
    TheoryShoweringHerwig7,
    TheoryDRDS,
    TheoryHeavyFlavourB,
    TheoryHeavyFlavourC,
    StressTestLinear,
    StressTestData,
};

enum Quantity : uint8_t {
    PileUpWeight,
    JetSelected,
    JetPt,
    JetEffJVT,
    JetEffFJVT,
    JetEffBTagging,
    ElectronCrackVeto,
    ElectronSelected,
    ElectronPt,
    ElectronIsolated,
    ElectronEffID,
    ElectronEffIsolation,
    ElectronEffReco,
    ElectronEffChargeFlip,
    ElectronEffECIDS,
    ElectronEffTriggerSF,
    ElectronEffTriggerMC,
    MuonSelected,
    MuonPt,
    MuonIsBadMuon,
    MuonIsHighPt,
    MuonIsolated,
    MuonEffIsolation,
    MuonEffReco,
    MuonEffTTVA,
    MuonEffTrigger,
    MuonEffBadMuonVeto,
    TauSelected,
    TauPt,
    TauID,
    TauEffReco,
    TauEffID,
    PhotonSelected,
    PhotonPt,
    PhotonIsolated,
    METQuantity,
    TheoryWeight
};

std::string typeToString(Type type);
std::string typeToLabel(Type type);
std::string summaryToLabel(Summary type);
std::string summaryToLabelTheory(SummaryTheory type);
Type typeToEnum(const std::string &type);
Summary typeToSummary(Type type);

std::string categoryToString(Category category);

} // namespace TNAnalysis::Systematics

#endif // TN_ENUMS_SYSTEMATICS_
