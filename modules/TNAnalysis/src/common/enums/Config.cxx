#include "common/enums/Config.h"

#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"

#include <string>

namespace TNAnalysis
{

namespace LeptonChannel
{

std::string id(Type channel)
{
    switch (channel) {
    case ZeroLepton:
        return "j";
    case SingleLepton:
        return "l";
    case SingleElectron:
        return "e";
    case SingleMuon:
        return "m";
    case SingleTau:
        return "t";
    case DiLepton:
        return "ll";
    case DiElectron:
        return "ee";
    case DiMuon:
        return "mm";
    case DiTau:
        return "tt";
    case ElectronMuon:
        return "em";
    case ElectronTau:
        return "et";
    case MuonTau:
        return "mt";
    case TriLepton:
        return "lll";
    case TriElectron:
        return "eee";
    case TriMuon:
        return "mmm";
    case TriTau:
        return "ttt";
    case DiElectronMuon:
        return "eem";
    case ElectronDiMuon:
        return "emm";
    case DiElectronTau:
        return "eet";
    case ElectronDiTau:
        return "ett";
    case DiMuonTau:
        return "mmt";
    case MuonDiTau:
        return "mtt";
    case ElectronMuonTau:
        return "emt";
    case FourLepton:
        return "llll";
    case FourElectron:
        return "eeee";
    case FourMuon:
        return "mmmm";
    case FourTau:
        return "tttt";
    case DiElectronDiMuon:
        return "eemm";
    case TriElectronMuon:
        return "eeem";
    case TriElectronTau:
        return "eeet";
    case DiElectronDiTau:
        return "eett";
    case ElectronTriTau:
        return "ettt";
    case TriMuonElectron:
        return "emmm";
    case TriMuonTau:
        return "mmmt";
    case DiMuonDiTau:
        return "mmtt";
    case MuonTriTau:
        return "mttt";
    case DiElectronMuonTau:
        return "eemt";
    case ElectronDiMuonTau:
        return "emmt";
    case ElectronMuonDiTau:
        return "emtt";
    case FiveLepton:
        return "lllll";
    case Unknown:
        break;
    }

    throw RuntimeError("channel ID: unknown channel", ConfigError::GenericConfigurationError);
}

std::string latex(Type channel)
{
    switch (channel) {
    case ZeroLepton:
        return "j";
    case SingleLepton:
        return "l";
    case SingleElectron:
        return "e";
    case SingleMuon:
        return R"(\mu)";
    case SingleTau:
        return R"(\tau)";
    case DiLepton:
        return "ll";
    case DiElectron:
        return "ee";
    case DiMuon:
        return R"(\mu\mu)";
    case DiTau:
        return R"(\tau\tau)";
    case ElectronMuon:
        return R"(e\mu)";
    case ElectronTau:
        return R"(e\tau)";
    case MuonTau:
        return R"(\mu\tau)";
    case TriLepton:
        return "lll";
    case TriElectron:
        return "eee";
    case TriMuon:
        return R"(\mu\mu\mu)";
    case TriTau:
        return R"(\tau\tau\tau)";
    case DiElectronMuon:
        return R"(ee\mu)";
    case ElectronDiMuon:
        return R"(e\mu\mu)";
    case DiElectronTau:
        return R"(ee\tau)";
    case ElectronDiTau:
        return R"(e\tau\tau)";
    case DiMuonTau:
        return R"(\mu\mu\tau)";
    case MuonDiTau:
        return R"(\mu\tau\tau)";
    case ElectronMuonTau:
        return R"(e\mu\tau)";
    case FourLepton:
        return "llll";
    case FourElectron:
        return "eeee";
    case FourMuon:
        return R"(\mu\mu\mu\mu)";
    case FourTau:
        return R"(\tau\tau\tau\tau)";
    case DiElectronDiMuon:
        return R"(ee\mu\mu)";
    case TriElectronMuon:
        return R"(eee\mu)";
    case TriElectronTau:
        return R"(eee\tau)";
    case DiElectronDiTau:
        return R"(ee\tau\tau)";
    case ElectronTriTau:
        return R"(e\tau\tau\tau)";
    case TriMuonElectron:
        return R"(e\mu\mu\mu)";
    case TriMuonTau:
        return R"(\mu\mu\mu\tau)";
    case DiMuonDiTau:
        return R"(\mu\mu\tau\tau)";
    case MuonTriTau:
        return R"(\mu\tau\tau\tau)";
    case DiElectronMuonTau:
        return R"(ee\mu\tau)";
    case ElectronDiMuonTau:
        return R"(e\mu\mu\tau)";
    case ElectronMuonDiTau:
        return R"(e\mu\tau\tau)";
    case FiveLepton:
        return "lllll";
    case Unknown:
        break;
    }

    throw RuntimeError("latex: unknown channel", ConfigError::GenericConfigurationError);
}

std::string latex_sign(Type channel,
                       LeptonSign::Type sign)
{
    switch (sign) {
    case LeptonSign::AnySign:
    case LeptonSign::AnySignSumOne:
        return latex(channel);
    case LeptonSign::OppositeSign:
    case LeptonSign::HalfHalfSign:
        switch (channel) {
        case SingleLepton:
        case SingleElectron:
        case SingleMuon:
        case SingleTau:
            return latex(channel);
        case DiLepton:
            return R"(l^{\pm}l^{\mp})";
        case DiElectron:
            return R"(e^{\pm}e^{\mp})";
        case DiMuon:
            return R"(\mu^{\pm}\mu^{\mp})";
        case DiTau:
            return R"(\tau^{\pm}\tau^{\mp})";
        case ElectronMuon:
            return R"(e^{\pm}\mu^{\mp})";
        case ElectronTau:
            return R"(e^{\pm}\tau^{\mp})";
        case MuonTau:
            return R"(\mu^{\pm}\tau^{\mp})";
        case TriLepton:
        case TriElectron:
        case TriMuon:
        case TriTau:
        case DiElectronMuon:
        case ElectronDiMuon:
        case DiElectronTau:
        case ElectronDiTau:
        case DiMuonTau:
        case MuonDiTau:
        case ElectronMuonTau:
            return latex(channel);
        case FourLepton:
            return R"(l^{\pm}l^{\pm}l^{\mp}l^{\mp})";
        case FourElectron:
        case FourMuon:
        case FourTau:
        case DiElectronDiMuon:
        case TriElectronMuon:
        case TriElectronTau:
        case DiElectronDiTau:
        case ElectronTriTau:
        case TriMuonElectron:
        case TriMuonTau:
        case DiMuonDiTau:
        case MuonTriTau:
        case DiElectronMuonTau:
        case ElectronDiMuonTau:
        case ElectronMuonDiTau:
        case FiveLepton:
        case ZeroLepton:
            return latex(channel);
        case Unknown:
            break;
        }
        break;
    case LeptonSign::SameSign:
        switch (channel) {
        case ZeroLepton:
        case SingleLepton:
        case SingleElectron:
        case SingleMuon:
        case SingleTau:
            return latex(channel);
        case DiLepton:
            return R"(l^{\pm}l^{\pm})";
        case DiElectron:
            return R"(e^{\pm}e^{\pm})";
        case DiMuon:
            return R"(\mu^{\pm}\mu^{\pm})";
        case DiTau:
            return R"(\tau^{\pm}\tau^{\pm})";
        case ElectronMuon:
            return R"(e^{\pm}\mu^{\pm})";
        case ElectronTau:
            return R"(e^{\pm}\tau^{\pm})";
        case MuonTau:
            return R"(\mu^{\pm}\tau^{\pm})";
        case TriLepton:
            return R"(l^{\pm}l^{\pm}l^{\pm})";
        case TriElectron:
            return R"(e^{\pm}e^{\pm}e^{\pm})";
        case TriMuon:
            return R"(\mu^{\pm}\mu^{\pm}\mu^{\pm})";
        case TriTau:
            return R"(\tau^{\pm}\tau^{\pm}\tau^{\pm})";
        case DiElectronMuon:
            return R"(e^{\pm}e^{\pm}\mu^{\pm})";
        case ElectronDiMuon:
            return R"(e^{\pm}\mu^{\pm}\mu^{\pm})";
        case DiElectronTau:
            return R"(e^{\pm}e^{\pm}\tau^{\pm})";
        case ElectronDiTau:
            return R"(e^{\pm}\tau^{\pm}\tau^{\pm})";
        case DiMuonTau:
            return R"(\mu^{\pm}\mu^{\pm}\tau^{\pm})";
        case MuonDiTau:
            return R"(\mu^{\pm}\tau^{\pm}\tau^{\pm})";
        case ElectronMuonTau:
            return R"(e^{\pm}\mu^{\pm}\tau^{\pm})";
        case FourLepton:
            return R"(l^{\pm}l^{\pm}l^{\pm}l^{\pm})";
        case FourElectron:
            return R"(e^{\pm}e^{\pm}e^{\pm}e^{\pm})";
        case FourMuon:
            return R"(\mu^{\pm}\mu^{\pm}\mu^{\pm}\mu^{\pm})";
        case FourTau:
            return R"(\tau^{\pm}\tau^{\pm}\tau^{\pm}\tau^{\pm})";
        case DiElectronDiMuon:
            return R"(e^{\pm}e^{\pm}\mu^{\pm}\mu^{\pm})";
        case TriElectronMuon:
            return R"(e^{\pm}e^{\pm}e^{\pm}\mu^{\pm})";
        case TriElectronTau:
            return R"(e^{\pm}e^{\pm}e^{\pm}\tau^{\pm})";
        case DiElectronDiTau:
            return R"(e^{\pm}e^{\pm}\tau^{\pm}\tau^{\pm})";
        case ElectronTriTau:
            return R"(e^{\pm}\tau^{\pm}\tau^{\pm}\tau^{\pm})";
        case TriMuonElectron:
            return R"(\mu^{\pm}\mu^{\pm}\mu^{\pm}e^{\pm})";
        case TriMuonTau:
            return R"(\mu^{\pm}\mu^{\pm}\mu^{\pm}\tau^{\pm})";
        case DiMuonDiTau:
            return R"(\mu^{\pm}\mu^{\pm}\tau^{\pm}\tau^{\pm})";
        case MuonTriTau:
            return R"(\mu^{\pm}\tau^{\pm}\tau^{\pm}\tau^{\pm})";
        case DiElectronMuonTau:
            return R"(e^{\pm}e^{\pm}\mu^{\pm}\tau^{\pm})";
        case ElectronDiMuonTau:
            return R"(e^{\pm}\mu^{\pm}\mu^{\pm}\tau^{\pm})";
        case ElectronMuonDiTau:
            return R"(e^{\pm}\mu^{\pm}\tau^{\pm}\tau^{\pm})";
        case FiveLepton:
            return R"(l^{\pm}l^{\pm}l^{\pm}l^{\pm}l^{\pm})";
        case Unknown:
            break;
        }
        break;
    case LeptonSign::AllSameOneDifferentSign:
        switch (channel) {
        case ZeroLepton:
        case SingleLepton:
        case SingleElectron:
        case SingleMuon:
        case SingleTau:
            return latex(channel);
        case DiLepton:
        case DiElectron:
        case DiMuon:
        case DiTau:
        case ElectronMuon:
        case ElectronTau:
        case MuonTau:
            return latex_sign(channel, LeptonSign::OppositeSign);
        case TriLepton:
            return R"(l^{\pm}l^{\pm}l^{\mp})";
        case TriElectron:
            return R"(e^{\pm}e^{\pm}e^{\mp})";
        case TriMuon:
            return R"(\mu^{\pm}\mu^{\pm}\mu^{\mp})";
        case TriTau:
            return R"(\tau^{\pm}\tau^{\pm}\tau^{\mp})";
        case DiElectronMuon:
            return R"(e^{\pm}e^{\pm}\mu^{\mp})";
        case ElectronDiMuon:
            return R"(e^{\pm}\mu^{\pm}\mu^{\mp})";
        case DiElectronTau:
            return R"(e^{\pm}e^{\pm}\tau^{\mp})";
        case ElectronDiTau:
            return R"(e^{\pm}\tau^{\pm}\tau^{\mp})";
        case DiMuonTau:
            return R"(\mu^{\pm}\mu^{\pm}\tau^{\mp})";
        case MuonDiTau:
            return R"(\mu^{\pm}\tau^{\pm}\tau^{\mp})";
        case ElectronMuonTau:
            return R"(e^{\pm}\mu^{\pm}\tau^{\mp})";
        case FourLepton:
            return R"(l^{\pm}l^{\pm}l^{\pm}l^{\mp})";
        case FourElectron:
        case FourMuon:
        case FourTau:
        case DiElectronDiMuon:
        case TriElectronMuon:
        case TriElectronTau:
        case DiElectronDiTau:
        case ElectronTriTau:
        case TriMuonElectron:
        case TriMuonTau:
        case DiMuonDiTau:
        case MuonTriTau:
        case DiElectronMuonTau:
        case ElectronDiMuonTau:
        case ElectronMuonDiTau:
            return latex(channel);
        case FiveLepton:
            return R"(l^{\pm}l^{\pm}l^{\pm}l^{\pm}l^{\mp})";
        case Unknown:
            break;
        }
        break;
    }

    throw RuntimeError("latex: unknown channel/sign combination", ConfigError::GenericConfigurationError);
}

} // namespace LeptonChannel

namespace LeptonSign
{

std::string string(Type sign)
{
    switch (sign) {
    case AllSameOneDifferentSign:
        return "OneDiff";
    case HalfHalfSign:
        return "HalfHalf";
    case OppositeSign:
        return "OS";
    case SameSign:
        return "SS";
    case AnySignSumOne:
        return "AS1";
    case AnySign:
        return "AS";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

} // namespace LeptonSign

namespace HadronicTopEstimation
{

std::string string(Mode mode)
{
    switch (mode) {
    case Disabled:
        return "";
    case ClosestMass:
        return R"(bW pair closest in invariant mass)";
    case SmallestChiSquare:
        return R"(bW pair with smallest chi square)";
    case Minimax:
        return R"(bW pair selected by minimax quantity)";
#ifdef WITH_FASTJET
    case Reclustered:
        return R"(Reclustered mass)";
#endif
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

} // namespace HadronicTopEstimation

namespace HadronicWEstimation
{

std::string string(Mode mode)
{
    switch (mode) {
    case Disabled:
        return "";
    case ClosestMass:
        return R"(Jet pair closest in invariant mass)";
    case ClosestSpace:
        return R"(Jet pair closest in \(\Delta R\))";
    case ClosestCombination:
        return R"(Best jet combination)";
    case ThreePtOrderedCandidates:
        return R"(Select from leading, subleading and sum of both)";
    case FivePtOrderedCandidates:
        return R"(Select from leading, subleading, sum of both, hardest 2- and 3-jet combination)";
#ifdef WITH_FASTJET
    case Reclustered:
        return R"(Reclustered mass)";
#endif
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

} // namespace HadronicWEstimation

namespace HiggsEstimation
{

std::string string(Mode mode)
{
    switch (mode) {
    case Disabled:
        return "";
    case TightestCharmJet:
        return R"(Select by tightest charm jet combination)";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

} // namespace HiggsEstimation

namespace TTbarReweighting
{

std::string string(Mode mode)
{
    switch (mode) {
    case Disabled:
        return "";
    case Recursive:
        return R"(Recursive)";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

} // namespace TTbarReweighting

} // namespace TNAnalysis
