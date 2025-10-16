#ifndef TN_ENUMS_PARTICLES_
#define TN_ENUMS_PARTICLES_

#include <cstdint>
#include <string>

namespace IFF
{

constexpr int type_size = 11;
constexpr int count_size = 4;

enum class Type : uint8_t {
    Unknown,
    KnownUnknown,
    IsoElectron,
    ChargeFlipIsoElectron,
    PromptMuon,
    PromptPhotonConversion,
    ElectronFromMuon,
    TauDecay,
    BHadronDecay,
    CHadronDecay,
    LightFlavorDecay,
};

enum class Count : uint8_t {
    OneFakeLeptonCount,
    TwoFakeLeptonCount,
    ThreeFakeLeptonCount,
    FourFakeLeptonCount,
};

std::string label(IFF::Type type);
std::string label(IFF::Count count);

} // namespace IFF

namespace TNAnalysis
{

namespace Particle
{
enum Type : uint8_t {
    Electron,
    Muon,
    Tau,
    Photon,
    Other
};
} // namespace Particle

namespace Selection
{
enum Type : uint8_t {
    Tight,
    Loose,
    StrictlyLoose,
    Unknown
};
} // namespace Selection

namespace WWClassification
{
enum Type : uint8_t {
    Unknown = 0,
    ElectronElectron,
    ElectronMuon,
    ElectronTauLep,
    ElectronTauHad,
    ElectronJets,
    MuonMuon,
    MuonTauLep,
    MuonTauHad,
    MuonJets,
    TauLepTauLep,
    TauLepTauHad,
    TauLepJets,
    TauHadTauHad,
    TauHadJets,
    JetsJets,
};

constexpr int type_size = 16;

std::string label(Type type);
} // namespace WWClassification

namespace JetTruthClassification
{
enum Type : uint8_t {
    Unknown = 0,
    D,
    U,
    S,
    C,
    B,
};

constexpr int type_size = 6;

std::string label(Type type);
} // namespace JetTruthClassification

namespace JetFlavourClassification
{
enum Type : uint8_t {
    Unknown = 0,
    LightJet = 1,
    TauJet = 2,
    CJet = 3,
    BJet = 4,
};

constexpr int type_size = 5;

std::string label(Type type);
} // namespace JetFlavourClassification

namespace HiggsClassification
{
enum Type : uint8_t {
    Unknown = 0,
    Charm = 1,
    Bottom = 2,
    Other = 3,
};

constexpr int type_size = 4;

std::string label(Type type);
} // namespace HiggsClassification

namespace HFClassification
{
enum Type : uint8_t {
    Unknown = 0,
    Light = 1,
    SingleCharm = 2,
    DoubleCharm = 3,
    MultiCharm = 4,
    MultiNoDoubleCharm = 5,
    SingleBottom = 6,
    DoubleBottom = 7,
    MultiBottom = 8,
    MultiNoDoubleBottom = 9,
};

std::string label(Type type);
} // namespace HFClassification

}; // namespace TNAnalysis

#endif // TN_ENUMS_PARTICLES_
