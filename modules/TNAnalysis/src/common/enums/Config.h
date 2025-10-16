#ifndef TN_ENUMS_CONFIG_
#define TN_ENUMS_CONFIG_

#include <cstdint>
#include <string>
#include <vector>

namespace TNAnalysis
{

namespace Config
{
enum Mode : uint8_t {
    Default,
    Plot,
    Fit
};
} // namespace Config

namespace Random
{
enum Distribution : uint8_t {
    Normal,
    Poisson,
};
} // namespace Random

namespace Fill
{
enum Mode : uint8_t {
    ZeroLepton,
    SingleLepton,
    DiLepton,
    TriLepton,
    FourLepton,
    FiveLepton,
    FakeElectron,
    FakeElectronTP,
    FakeElectronClosure,
    FakeElectronClosureTP,
    FakeMuon,
    FakeMuonTP,
    FakeMuonClosure,
    FakeMuonClosureTP,
    SingleLeptonPreselection,
    DiLeptonPreselection,
    TriLeptonPreselection,
    FourLeptonPreselection,
    SingleLeptonPreselectionML,
    DiLeptonPreselectionML,
    TriLeptonPreselectionML,
    FourLeptonPreselectionML,
    HadronicWPreselectionML,
    Unknown
};

const std::vector<Mode> preselection{
    SingleLeptonPreselection,
    DiLeptonPreselection,
    TriLeptonPreselection,
    FourLeptonPreselection};

const std::vector<Mode> noHistRequired{
    SingleLeptonPreselection,
    DiLeptonPreselection,
    TriLeptonPreselection,
    FourLeptonPreselection,
    SingleLeptonPreselectionML,
    DiLeptonPreselectionML,
    TriLeptonPreselectionML,
    FourLeptonPreselectionML,
    HadronicWPreselectionML};

} // namespace Fill

namespace LeptonSign
{
enum Type : uint8_t {
    AnySign,
    AnySignSumOne,
    OppositeSign,
    SameSign,
    AllSameOneDifferentSign,
    HalfHalfSign
};

std::string string(Type sign);
} // namespace LeptonSign

namespace LeptonChannel
{
enum Type : uint8_t {
    ZeroLepton,
    SingleLepton,
    SingleElectron,
    SingleMuon,
    SingleTau,
    DiLepton,
    DiElectron,
    DiMuon,
    DiTau,
    ElectronMuon,
    ElectronTau,
    MuonTau,
    TriLepton,
    TriElectron,
    TriMuon,
    TriTau,
    DiElectronMuon,
    ElectronDiMuon,
    DiElectronTau,
    ElectronDiTau,
    DiMuonTau,
    MuonDiTau,
    ElectronMuonTau,
    FourLepton,
    FourElectron,
    FourMuon,
    FourTau,
    DiElectronDiMuon,
    TriElectronMuon,
    TriElectronTau,
    DiElectronDiTau,
    ElectronTriTau,
    TriMuonElectron,
    TriMuonTau,
    DiMuonDiTau,
    MuonTriTau,
    DiElectronMuonTau,
    ElectronDiMuonTau,
    ElectronMuonDiTau,
    FiveLepton,
    Unknown
};

std::string id(Type channel);
std::string latex(Type channel);
std::string latex_sign(Type channel,
                       LeptonSign::Type sign);
} // namespace LeptonChannel

namespace ORSelection
{
enum Mode : uint8_t {
    NoTaus,
    Taus,
    BaselineTaus,
};
} // namespace ORSelection

namespace ChargeFlip
{
enum Mode : uint8_t {
    Disabled,
    Egamma,
    EgammaECIDS
};
} // namespace ChargeFlip

namespace FakeEstimation
{
enum Mode : uint8_t {
    Hybrid,
    HybridElectrons,
    HybridMuons,
    LowPt,
    LowPtElectrons,
    LowPtMuons,
    HighPt,
    HighPtElectrons,
    HighPtMuons,
    Unknown
};
} // namespace FakeEstimation

namespace Truth
{
enum Mode : uint8_t {
    Nominal = 0,
    AllMC = 1,
    FakeOnly = 2
};
} // namespace Truth

namespace StatEnhancementTT
{
enum Mode : uint8_t {
    Disabled,
    MET,
    HT,
    HTMET,
    METHT
};
} // namespace StatEnhancementTT

namespace HadronicTopEstimation
{
enum Mode : uint8_t {
    Disabled,
    ClosestMass,
    SmallestChiSquare,
    Minimax,
#ifdef WITH_FASTJET
    Reclustered,
#endif
};

std::string string(Mode mode);
} // namespace HadronicTopEstimation

namespace HadronicWEstimation
{
enum Mode : uint8_t {
    Disabled,
    ClosestMass,
    ClosestSpace,
    ClosestCombination,
    ThreePtOrderedCandidates,
    FivePtOrderedCandidates,
#ifdef WITH_FASTJET
    Reclustered,
#endif
};

std::string string(Mode mode);
} // namespace HadronicWEstimation

namespace HiggsEstimation
{
enum Mode : uint8_t {
    Disabled,
    TightestCharmJet,
};

std::string string(Mode mode);
} // namespace HiggsEstimation

namespace TTbarReweighting
{
enum Mode : uint8_t {
    Disabled,
    Recursive,
};

std::string string(Mode mode);
} // namespace TTbarReweighting

}; // namespace TNAnalysis

#endif // TN_ENUMS_CONFIG_
