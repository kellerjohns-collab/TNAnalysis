#ifndef TN_ENUMS_WORKINGPOINTS_
#define TN_ENUMS_WORKINGPOINTS_

#include <cstdint>
#include <string>

namespace TNAnalysis
{

namespace ElectronID
{
enum Type : uint8_t {
    LHMedium,
    LHTight
};

std::string string(Type id);
} // namespace ElectronID

namespace ElectronIsolation
{
enum Type : uint8_t {
    TightTrackOnly_VarRad,
    TightTrackOnly_FixedRad,
    Loose_VarRad,
    Tight_VarRad,
    FCLoose,
    FCTight,
    PLVLoose,
    PLVTight,
    PLImprovedTight,
    Tight,
    TightTrackOnly,
    HighPtCaloOnly,
};

std::string string(Type isol);
} // namespace ElectronIsolation

namespace MuonReco
{
enum Type : uint8_t {
    Medium,
    Tight,
    HighPt
};

std::string string(Type reco);
} // namespace MuonReco

namespace MuonIsolation
{
enum Type : uint8_t {
    PflowTight_VarRad,
    PflowTight_FixedRad,
    PflowLoose_VarRad,
    PflowLoose_FixedRad,
    TightTrackOnly_VarRad,
    TightTrackOnly_FixedRad,
    FCTightTrackOnly,
    FCLoose,
    FCTight,
    PLVLoose,
    PLVTight,
    PLImprovedTight,
    Loose_VarRad,
    Tight_VarRad,
};

std::string string(Type isol);
} // namespace MuonIsolation

namespace TauID
{
enum Type : uint8_t {
    Baseline,
    Loose,
    Medium,
    Tight,
};

std::string string(Type id);
} // namespace TauID

namespace PhotonIsolation
{
enum Type : uint8_t {
    FixedCutTightCaloOnly,
    FixedCutTight
};

std::string string(Type isol);
} // namespace PhotonIsolation

namespace FlavourTagging
{
enum Type : uint8_t {
    DL1r,
    GN2v01,
};

std::string string(Type wp,
                   int eff);
int quantileBin(Type wp, int eff);
} // namespace FlavourTagging

}; // namespace TNAnalysis

#endif // TN_ENUMS_WORKINGPOINTS_
