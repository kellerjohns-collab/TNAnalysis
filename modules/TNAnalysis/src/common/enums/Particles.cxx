#include "common/enums/Particles.h"

#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"

#include <string>

namespace IFF
{

std::string label(Type type)
{
    switch (type) {
    case Type::IsoElectron:
        return "Prompt isolated electron";
    case Type::ChargeFlipIsoElectron:
        return "Prompt isolated electron (charge-flip)";
    case Type::PromptPhotonConversion:
        return "Prompt photon conversion";
    case Type::PromptMuon:
        return "Prompt muon";
    case Type::ElectronFromMuon:
        return "Non-prompt muon decay";
    case Type::TauDecay:
        return "Non-prompt tau decay";
    case Type::LightFlavorDecay:
        return "Light hadron decay";
    case Type::BHadronDecay:
        return "B hadron decay";
    case Type::CHadronDecay:
        return "C hadron decay";
    case Type::KnownUnknown:
        return "Known unclassified particle";
    case Type::Unknown:
        return "Unclassified particle";
    }

    throw TNAnalysis::RuntimeError("", TNAnalysis::InternalError::UndefinedBehaviour);
}

std::string label(Count count)
{
    switch (count) {
    case Count::OneFakeLeptonCount:
        return "One fake lepton";
    case Count::TwoFakeLeptonCount:
        return "Two fake leptons";
    case Count::ThreeFakeLeptonCount:
        return "Three fake leptons";
    case Count::FourFakeLeptonCount:
        return "Four fake leptons";
    }

    throw TNAnalysis::RuntimeError("", TNAnalysis::InternalError::UndefinedBehaviour);
}

} // namespace IFF

namespace TNAnalysis::WWClassification
{

std::string label(Type type)
{
    switch (type) {
    case Type::Unknown:
        return "Unknown";
    case Type::ElectronElectron:
        return "ee";
    case Type::ElectronMuon:
        return "e#mu";
    case Type::ElectronTauLep:
        return "e#tau_{lep}";
    case Type::ElectronTauHad:
        return "e#tau_{had}";
    case Type::ElectronJets:
        return "ejj";
    case Type::MuonMuon:
        return "#mu#mu";
    case Type::MuonTauLep:
        return "#mu#tau_{lep}";
    case Type::MuonTauHad:
        return "#mu#tau_{had}";
    case Type::MuonJets:
        return "#mujj";
    case Type::TauLepTauLep:
        return "#tau_{lep}#tau_{lep}";
    case Type::TauLepTauHad:
        return "#tau_{lep}#tau_{had}";
    case Type::TauLepJets:
        return "#tau_{lep}jj";
    case Type::TauHadTauHad:
        return "#tau_{had}#tau_{had}";
    case Type::TauHadJets:
        return "#tau_{had}jj";
    case Type::JetsJets:
        return "jjjj";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

} // namespace TNAnalysis::WWClassification

namespace TNAnalysis::JetTruthClassification
{

std::string label(Type type)
{
    switch (type) {
    case Type::Unknown:
        return "Unknown";
    case Type::D:
        return "d";
    case Type::U:
        return "u";
    case Type::S:
        return "s";
    case Type::C:
        return "c";
    case Type::B:
        return "b";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

} // namespace TNAnalysis::JetTruthClassification

namespace TNAnalysis::JetFlavourClassification
{

std::string label(Type type)
{
    switch (type) {
    case Type::Unknown:
        return "Unknown";
    case Type::LightJet:
        return "light jet";
    case Type::TauJet:
        return "#tau-jet";
    case Type::CJet:
        return "c-jet";
    case Type::BJet:
        return "b-jet";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

} // namespace TNAnalysis::JetFlavourClassification

namespace TNAnalysis::HiggsClassification
{

std::string label(Type type)
{
    switch (type) {
    case Type::Unknown:
        return "Unknown";
    case Type::Charm:
        return "cc";
    case Type::Bottom:
        return "bb";
    case Type::Other:
        return "other";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

} // namespace TNAnalysis::HiggsClassification

namespace TNAnalysis::HFClassification
{

std::string label(Type type)
{
    switch (type) {
    case Type::Unknown:
        return "Unknown";
    case Type::Light:
        return "HFlight";
    case Type::SingleCharm:
        return "HF1c";
    case Type::DoubleCharm:
        return "HF1C";
    case Type::MultiCharm:
        return "HF2c";
    case Type::MultiNoDoubleCharm:
        return "HF2cNo1C";
    case Type::SingleBottom:
        return "HF1b";
    case Type::DoubleBottom:
        return "HF1B";
    case Type::MultiBottom:
        return "HF2b";
    case Type::MultiNoDoubleBottom:
        return "HF2bNo1B";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

} // namespace TNAnalysis::HFClassification
