#include "common/enums/WorkingPoints.h"

#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"

#include <string>

namespace TNAnalysis
{

namespace ElectronID
{
std::string string(Type id)
{
    switch (id) {
    case LHMedium:
        return "Medium";
    case LHTight:
        return "Tight";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}
} // namespace ElectronID

namespace ElectronIsolation
{
std::string string(Type isol)
{
    switch (isol) {
    case TightTrackOnly_VarRad:
        return "TightTrackOnly_VarRad";
    case TightTrackOnly_FixedRad:
        return "TightTrackOnly_FixedRad";
    case Loose_VarRad:
        return "Loose_VarRad";
    case Tight_VarRad:
        return "Tight_VarRad";
    case FCLoose:
        return "FCLoose";
    case FCTight:
        return "FCTight";
    case PLVLoose:
        return "PLVLoose";
    case PLVTight:
        return "PLVTight";
    case PLImprovedTight:
        return "PLImprovedTight";
    case Tight:
        return "Tight";
    case TightTrackOnly:
        return "TightTrackOnly";
    case HighPtCaloOnly:
        return "HighPtCaloOnly";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}
} // namespace ElectronIsolation

namespace MuonReco
{
std::string string(Type reco)
{
    switch (reco) {
    case Medium:
        return "Medium";
    case Tight:
        return "Tight";
    case HighPt:
        return "HighPt";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}
} // namespace MuonReco

namespace MuonIsolation
{
std::string string(Type isol)
{
    switch (isol) {
    case PflowTight_VarRad:
        return "PflowTight_VarRad";
    case PflowTight_FixedRad:
        return "PflowTight_FixedRad";
    case PflowLoose_VarRad:
        return "PflowLoose_VarRad";
    case PflowLoose_FixedRad:
        return "PflowLoose_FixedRad";
    case TightTrackOnly_VarRad:
        return "TightTrackOnly_VarRad";
    case TightTrackOnly_FixedRad:
        return "TightTrackOnly_FixedRad";
    case FCTightTrackOnly:
        return "FCTightTrackOnly";
    case FCLoose:
        return "FCLoose";
    case FCTight:
        return "FCTight";
    case PLVLoose:
        return "PLVLoose";
    case PLVTight:
        return "PLVTight";
    case PLImprovedTight:
        return "PLImprovedTight";
    case Loose_VarRad:
        return "Loose_VarRad";
    case Tight_VarRad:
        return "Tight_VarRad";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}
} // namespace MuonIsolation

namespace TauID
{
std::string string(Type id)
{
    switch (id) {
    case Baseline:
        return "Baseline";
    case Loose:
        return "Loose";
    case Medium:
        return "Medium";
    case Tight:
        return "Tight";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}
} // namespace TauID

namespace PhotonIsolation
{
std::string string(Type isol)
{
    switch (isol) {
    case FixedCutTightCaloOnly:
        return "FixedCutTightCaloOnly";
    case FixedCutTight:
        return "FixedCutTight";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}
} // namespace PhotonIsolation

namespace FlavourTagging
{
std::string string(Type wp,
                   int eff)
{
    switch (wp) {
    case DL1r:
        return "DL1r_FixedCutBEff_" + std::to_string(eff);
    case GN2v01:
        return "GN2v01";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

int quantileBin(Type wp, int eff)
{
    if (wp == GN2v01) {
        if (eff == 90) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return 2;
        }
        if (eff == 85) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return 3;
        }
        if (eff == 77) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return 4;
        }
        if (eff == 70) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return 5;    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        }
        if (eff == 65) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return 6;    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        }
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}
} // namespace FlavourTagging

} // namespace TNAnalysis
