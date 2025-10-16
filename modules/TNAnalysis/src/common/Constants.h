#ifndef TN_CONSTANTS_
#define TN_CONSTANTS_

#include <cstdint>
#include <string_view>

namespace TNAnalysis
{

// Global
constexpr double PRECISION = 1e-10;
constexpr uint64_t PRINT_SUMMARY = 10000;

// Luminosity
constexpr double LuminosityMC16a = 3244.54 + 33402.2;
constexpr double LuminosityMC16d = 44630.6;
constexpr double LuminosityMC16e = 58791.6;
constexpr double LuminosityFull = LuminosityMC16a + LuminosityMC16d + LuminosityMC16e;
constexpr double LuminosityInverse = 1.0 / LuminosityFull;
constexpr double LuminosityUncertainty = 0.0083;

// MC run numbers
constexpr uint32_t RunNumberMC16a = 284500;
constexpr uint32_t RunNumberMC16d = 300000;
constexpr uint32_t RunNumberMC16e = 310000;
constexpr uint32_t RunNumberTruth = 999999;

// Data run numbers
constexpr uint32_t RunNumber2016 = 290000;
constexpr uint32_t RunNumber2016BStart = 300300;
constexpr uint32_t RunNumber2016D4Start = 302900;
constexpr uint32_t RunNumber2016FStart = 303900;
constexpr uint32_t RunNumber2017 = 324000;
constexpr uint32_t RunNumber2017PrescaleStart = 326834;
constexpr uint32_t RunNumber2017PrescaleEnd = 328394;
constexpr uint32_t RunNumber2017B2Start = 326000;
constexpr uint32_t RunNumber2017B3Start = 326444;
constexpr uint32_t RunNumber2017B8Start = 327500;
constexpr uint32_t RunNumber2017CStart = 329000;
constexpr uint32_t RunNumber2018 = 348000;

// Particle properties
constexpr double WBosonMass = 80.379;
constexpr double WBosonWidth = 2.085;
constexpr double ElectronMass = 0.510998;
constexpr double MuonMass = 105.6583715;
constexpr double BottomQuarkMass = 4.18;

// Systematics
namespace Systematics
{
constexpr std::string_view TreeNominal = "NOSYS";
constexpr std::string_view TreeTheory = "GEN_ALL";
constexpr std::string_view TreeFast = "GEN_NOMINAL_FAST";
constexpr std::string_view TreeHdamp = "GEN_HDAMP";
constexpr std::string_view TreePtHard = "GEN_PTHARD";
constexpr std::string_view TreeMadSpin = "GEN_MADSPIN";
constexpr std::string_view TreeTopRecoil = "GEN_TOPRECOIL";
constexpr std::string_view TreeHerwig7 = "GEN_HERWIG7";
constexpr std::string_view TreeAMCatNLO = "GEN_AMCATNLO";
constexpr std::string_view TreeMTop169 = "GEN_MTOP169";
constexpr std::string_view TreeMTop172 = "GEN_MTOP172";
constexpr std::string_view TreeMTop173 = "GEN_MTOP173";
constexpr std::string_view TreeMTop176 = "GEN_MTOP176";
constexpr std::string_view TreeDR = "GEN_DR";
constexpr std::string_view TreeDRDyn = "GEN_DR_DYN";
constexpr std::string_view TreeDS = "GEN_DS";
constexpr std::string_view TreeDSDyn = "GEN_DS_DYN";
constexpr std::string_view OutFakesElectron = "FAKES_Electron";
constexpr std::string_view OutFakesMuon = "FAKES_Muon";
constexpr std::string_view OutTheoryScaleCombined = "THEORY_SCALE_COMBINED";
constexpr std::string_view OutTheoryScaleRenormalisation = "THEORY_SCALE_RENORMALISATION";
constexpr std::string_view OutTheoryScaleFactorisation = "THEORY_SCALE_FACTORISATION";
constexpr std::string_view OutTheoryPDFChoice = "THEORY_PDF_CHOICE";
constexpr std::string_view OutTheoryPDFAlphaSVariation = "THEORY_PDF_VARIATION";
constexpr std::string_view OutTheoryPDF4LHCAlphaSVariation = "THEORY_PDF4LHC_VARIATION";
constexpr std::string_view OutTheoryEWK = "THEORY_EWK";
constexpr std::string_view OutTheoryISR = "THEORY_ISR";
constexpr std::string_view OutTheoryFSR = "THEORY_FSR";
constexpr std::string_view OutTheoryHdamp = "THEORY_HDAMP";
constexpr std::string_view OutTheoryPtHard = "THEORY_PTHARD";
constexpr std::string_view OutTheoryMadSpin = "THEORY_MADSPIN";
constexpr std::string_view OutTheoryTopRecoil = "THEORY_TOPRECOIL";
constexpr std::string_view OutTheoryGeneratorAMCatNLO = "THEORY_GENERATOR_AMCATNLO";
constexpr std::string_view OutTheoryShoweringHerwig7 = "THEORY_SHOWERING_HERWIG7";
constexpr std::string_view OutTheoryDRDS = "THEORY_DR_DS";
constexpr std::string_view OutTheoryMTop = "THEORY_TOP_MASS";
constexpr std::string_view OutTheoryCrossSection = "THEORY_CROSS_SECTION";
constexpr std::string_view OutTheoryCrossSectionPrediction = "THEORY_CROSS_SECTION_PREDICTION";
constexpr std::string_view OutTheoryHeavyFlavourB = "THEORY_HEAVY_FLAVOUR_B";
constexpr std::string_view OutTheoryHeavyFlavourC = "THEORY_HEAVY_FLAVOUR_C";
constexpr std::string_view OutTheoryNominal = "THEORY_NOSYS";
constexpr std::string_view OutWMassVar = "WMASS_VAR";
constexpr std::string_view OutStressTestLinear = "STRESS_TEST_LINEAR";
constexpr std::string_view OutStressTestData = "STRESS_TEST_DATA";
constexpr std::string_view OutStatMC = "STAT_MC";
constexpr std::string_view OutStatData = "STAT_DATA";
constexpr std::string_view OutLuminosity = "LUMINOSITY";
constexpr std::string_view OutFullSysSum = "FULL_SYS_SUM";
constexpr std::string_view OutFullSysSumDetector = "FULL_SYS_SUM_DETECTOR";
constexpr std::string_view OutFullSysSumTheory = "FULL_SYS_SUM_THEORY";
constexpr std::string_view OutFullSysToys = "FULL_SYS_TOYS";
constexpr std::string_view OutTotalSys = "TOTAL_SYSONLY";
constexpr std::string_view OutTotalNoDRDS = "TOTAL_NO_DR_DS";
constexpr std::string_view OutTotal = "TOTAL";
} // namespace Systematics

// Misc
constexpr double EpsilonValue = 1e-3;
constexpr double EpsilonComparison = 1e-6;
constexpr double BinCenterShift = -0.5;
constexpr double ElCrackEtaMin = 1.37;
constexpr double ElCrackEtaMax = 1.52;

// Metadata
constexpr int MetadataBinInitialSumOfWeights = 1;
constexpr int MetadataBinInitialSumOfSquaredWeights = 2;

// Fits
constexpr double FIT_PRECISION = 1e-10;
constexpr double FIT_ITERATIONS = 1e9;

} // namespace TNAnalysis

#endif // TN_CONSTANTS_
