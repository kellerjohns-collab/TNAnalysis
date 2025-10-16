#include "common/enums/Systematics.h"

#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"

#include <string>

namespace TNAnalysis::Systematics
{

std::string typeToString(Type type)
{
    switch (type) {
    case Nominal:
        return "Nominal";
    case JESCalibration:
        return "JESCalibration";
    case JERCalibration:
        return "JERCalibration";
    case JetEfficiency:
        return "JetEfficiency";
    case FTagEfficiency:
        return "FTagEfficiency";
    case EgammaCalibration:
        return "EgammaCalibration";
    case ElectronEfficiency:
        return "ElectronEfficiency";
    case MuonCalibration:
        return "MuonCalibration";
    case MuonEfficiency:
        return "MuonEfficiency";
    case MET:
        return "MET";
    case PileUp:
        return "PileUp";
    case FakeFactors:
        return "FakeFactors";
    case Theory:
        return "Theory";
    case HeavyFlavour:
        return "HeavyFlavour";
    case WMassVar:
        return "WMassVar";
    case StressTest:
        return "StressTest";
    case Detector:
        return "Detector";
    case Total:
        return "All";
    case Unknown:
        break;
    }

    throw RuntimeError("", ConfigError::UnknownSystematics);
}

std::string typeToLabel(Type type)
{
    switch (type) {
    case Nominal:
        return "Nominal";
    case JESCalibration:
        return "Jet energy scale";
    case JERCalibration:
        return "Jet energy resolution";
    case JetEfficiency:
        return "JVT efficiency";
    case FTagEfficiency:
        return "b-tagging efficiency";
    case EgammaCalibration:
        return "e/#gamma calibration";
    case ElectronEfficiency:
        return "electron efficiency";
    case MuonCalibration:
        return "muon calibration";
    case MuonEfficiency:
        return "muon efficiency";
    case MET:
        return "MET";
    case PileUp:
        return "pile-up";
    case FakeFactors:
        return "fake factors";
    case Theory:
        return "theory";
    case HeavyFlavour:
        return "heavy flavour";
    case WMassVar:
        return "W mass variation";
    case StressTest:
        return "stress test";
    case Detector:
        return "Detector";
    case Total:
        return "Total";
    case Unknown:
        break;
    }

    throw RuntimeError("", ConfigError::UnknownSystematics);
}

std::string summaryToLabel(Summary type)
{
    switch (type) {
    case TotalSummary:
        return "total uncertainty";
    case ExpectedStatSummary:
        return "expected stat.";
    case DataStatSummary:
        return "data stat.";
    case MCStatSummary:
        return "MC stat.";
    case JESSummary:
        return "jet energy scale";
    case JERSummary:
        return "jet energy resolution";
    case FTagEfficiencySummary:
        return "b-tagging efficiency";
    case LeptonSummary:
        return "leptons";
    case METPileUpSummary:
        return "MET, pile-up & JVT";
    case FakeFactorsSummary:
        return "fake factors";
    case TheoryBackgroundSummary:
        return "bkg. modelling";
    case TheorySignalSummary:
        return "sig. modelling";
    case WMassVarSummary:
        return "W reconstruction";
    case DetectorSummary:
        return "detector";
    case StressTestSummary:
        return "stress test";
    case OtherSummary:
        return "other";
    }

    throw RuntimeError("", ConfigError::UnknownSystematics);
}

std::string summaryToLabelTheory(SummaryTheory type)
{
    switch (type) {
    case TheoryTotalSummary:
        return "total signal modelling";
    case TheoryCrossSectionSummary:
        return "cross-section";
    case TheoryDRDSSummary:
        return "DR/DS";
    case TheoryScaleSummary:
        return "#mu_{R} + #mu_{F}";
    case TheoryPDFSummary:
        return "PDF + #alpha_{S}";
    case TheoryISRFSRSummary:
        return "ISR + FSR";
    case TheoryHdampSummary:
        return "h_{damp}";
    case TheoryPtHardSummary:
        return "p_{T}^{hard}";
    case TheoryMadSpinSummary:
        return "madspin";
    case TheoryTopRecoilSummary:
        return "recoil to top";
    case TheoryMTopSummary:
        return "top mass";
    case TheoryGeneratorSummary:
        return "generator choice";
    case TheoryShoweringSummary:
        return "showering choice";
    case TheoryHeavyFlavourSummary:
        return "heavy flavour";
    case TheoryOtherSummary:
        return "other";
    }

    throw RuntimeError("", ConfigError::UnknownSystematics);
}

Type typeToEnum(const std::string &type)
{
    if (type.empty() || type == "nominal" || type == "Nominal") {
        return Nominal;
    }
    if (type == "jescalib" || type == "jescalibration" || type == "JESCalibration") {
        return JESCalibration;
    }
    if (type == "jercalib" || type == "jercalibration" || type == "JERCalibration") {
        return JERCalibration;
    }
    if (type == "jeteff" || type == "jetefficiency" || type == "JetEfficiency") {
        return JetEfficiency;
    }
    if (type == "ftageff" || type == "ftagefficiency" || type == "FTagEfficiency") {
        return FTagEfficiency;
    }
    if (type == "egcalib" || type == "egammacalibration" || type == "EgammaCalibration") {
        return EgammaCalibration;
    }
    if (type == "eleff" || type == "electronefficiency" || type == "ElectronEfficiency") {
        return ElectronEfficiency;
    }
    if (type == "mucalib" || type == "muoncalibration" || type == "MuonCalibration") {
        return MuonCalibration;
    }
    if (type == "mueff" || type == "muonefficiency" || type == "MuonEfficiency") {
        return MuonEfficiency;
    }
    if (type == "met" || type == "MET") {
        return MET;
    }
    if (type == "pileup" || type == "PileUp" || type == "prw" || type == "PRW") {
        return PileUp;
    }
    if (type == "fakes" || type == "fakefactors" || type == "FakeFactors") {
        return FakeFactors;
    }
    if (type == "theory" || type == "Theory") {
        return Theory;
    }
    if (type == "hf" || type == "HeavyFlavour") {
        return HeavyFlavour;
    }
    if (type == "wmassvar" || type == "WmassVar" || type == "WMassVar") {
        return WMassVar;
    }
    if (type == "stress" || type == "StressTest") {
        return StressTest;
    }
    if (type == "detector" || type == "Detector") {
        return Detector;
    }
    if (type == "all" || type == "All" || type == "total" || type == "Total") {
        return Total;
    }

    return Unknown;
}

Summary typeToSummary(Type type)
{
    switch (type) {
    case Nominal:
    case Total:
    case Detector:
    case HeavyFlavour:
    case Unknown:
        return OtherSummary;
    case JESCalibration:
        return JESSummary;
    case JERCalibration:
        return JERSummary;
    case FTagEfficiency:
        return FTagEfficiencySummary;
    case EgammaCalibration:
    case ElectronEfficiency:
    case MuonCalibration:
    case MuonEfficiency:
        return LeptonSummary;
    case MET:
    case JetEfficiency:
    case PileUp:
        return METPileUpSummary;
    case FakeFactors:
        return FakeFactorsSummary;
    case Theory:
        return TheoryBackgroundSummary;
    case WMassVar:
        return WMassVarSummary;
    case StressTest:
        return StressTestSummary;
    }

    throw RuntimeError("", ConfigError::UnknownSystematics);
}

std::string categoryToString(Category category)
{
    switch (category) {
    case JVT:
        return "JVT";
    case FJVT:
        return "fJVT";
    case BTagging:
        return "BTag";
    case Identification:
        return "PID";
    case Reconstruction:
        return "Reco";
    case Isolation:
        return "Isol";
    case TriggerEff:
        return "Trig";
    case TTVA:
        return "TTVA";
    case BadMuonVeto:
        return "BadMuonVeto";
    case ChargeFlip:
        return "ChargeFlip";
    case ECIDS:
        return "ECIDS";
    case TheoryNominal:
        return "Nominal";
    case TheoryCrossSection:
        return "CrossSection";
    case TheoryScaleCombined:
        return "ScaleCombined";
    case TheoryScaleRenormalisation:
        return "ScaleRenormalisation";
    case TheoryScaleFactorisation:
        return "ScaleFactorisation";
    case TheoryPDFChoice:
        return "PDFChoice";
    case TheoryPDFAlphaSVariation:
        return "PDFAlphaSVariation";
    case TheoryPDF4LHCAlphaSVariation:
        return "PDF4LHCAlphaSVariation";
    case TheoryEWK:
        return "EWK";
    case TheoryISR:
        return "ISR";
    case TheoryFSR:
        return "FSR";
    case TheoryHdamp:
        return "hdamp";
    case TheoryPtHard:
        return "pThard";
    case TheoryMadSpin:
        return "MadSpin";
    case TheoryTopRecoil:
        return "TopRecoil";
    case TheoryMTop:
        return "mTop";
    case TheoryGeneratorAMCatNLO:
        return "GeneratorAMCatNLO";
    case TheoryShoweringHerwig7:
        return "ShoweringHerwig7";
    case TheoryDRDS:
        return "DRDS";
    case TheoryHeavyFlavourB:
        return "HeavyFlavourB";
    case TheoryHeavyFlavourC:
        return "HeavyFlavourC";
    case StressTestLinear:
        return "StressTestLinear";
    case StressTestData:
        return "StressTestData";
    case Generic:
    case FakeFactorsElectron:
    case FakeFactorsMuon:
    case HeavyFlavourB:
    case HeavyFlavourC:
        break;
    }

    return "";
}

} // namespace TNAnalysis::Systematics
