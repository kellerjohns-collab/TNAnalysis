#include "fill/SystematicsManager.h"

#include "common/Constants.h"
#include "common/SystematicsHelpers.h"
#include "common/enums/Config.h"
#include "common/enums/Systematics.h"
#include "common/enums/WorkingPoints.h"
#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"
#include "common/errors/IOError.h"
#include "common/errors/InternalError.h"
#include "common/histograms/Source.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"

#include <TAxis.h>
#include <TFile.h>
#include <TH1.h>

#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <regex>
#include <set>
#include <string>
#include <tuple>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
const std::unordered_set<std::string> SYS_WHITELIST{
    "Default",
    "WeightNormalisation",
    "NTrials",
    "MEWeight",
    "dyn_scale",
    "0p5muR",
    "0p5muF",
    "2muF",
    "2muR",
    "isrmuRfac2",
    "isrmuRfac15",
    "isrmuRfac0",
    "fsrmuRfac1",
    "fsrmuRfac06",
    "fsrmuRfac07",
    "fsrmuRfac08",
    "hardLo",
    "hardHi",
    "isrPDFminus",
    "isrPDFplus",
    "GEN_1",
    "GEN_UserHook",
    "bare_not_for_analyses"};
} // namespace

namespace TNAnalysis
{

namespace Systematics
{

TheoryInfo::TheoryInfo(std::string name_)
    : name(std::move(name_))
{
    // main
    const std::regex regex1a("GEN_MUR([0-9.]+)_MUF([0-9.]+)_PDF([0-9]+)");
    const std::regex regex1b("GEN_ME_ONLY_MUR([0-9.]+)_MUF([0-9.]+)_PDF([0-9]+)");
    const std::regex regex2a("GEN_MUR([0-9.]+)_MUF([0-9.]+)_PDF([0-9]+)_PSMUR([0-9.]+)_PSMUF([0-9.]+)");
    const std::regex regex2b("GEN_ME_ONLY_MUR([0-9.]+)_MUF([0-9.]+)_PDF([0-9]+)_PSMUR([0-9.]+)_PSMUF([0-9.]+)");

    const std::regex regex3a("GEN_MUR([0-9.]+)_MUF([0-9.]+)_PDF([0-9]+)_([A-Z0-9]+)");
    const std::regex regex3b("GEN_ME_ONLY_MUR([0-9.]+)_MUF([0-9.]+)_PDF([0-9]+)_([A-Z0-9]+)");
    const std::regex regex3c("GEN_MUR([0-9.]+)_MUF([0-9.]+)_([A-Z0-9]+)_([A-Z0-9]+)");

    const std::regex regex4a("GEN_PDF([0-9]+)_MemberID([0-9]+)");
    const std::regex regex4b("GEN_PDF_([0-9]+)");

    const std::regex regex5a("GEN_MUR([0-9]+)");
    const std::regex regex5b("GEN_MUF([0-9]+)");
    const std::regex regex5c("GEN_MUR([0-9]+)_MUF([0-9]+)");
    const std::regex regex5d("GEN_muR_([0-9]+)_muF_([0-9]+)");

    std::smatch match;

    bool special{};
    std::string idStr;
    if (name == "GEN_Var3cUp" || name == "GEN_Var3cDown" || name == "GEN_isrmuRfac10_fsrmuRfac20" || name == "GEN_isrmuRfac10_fsrmuRfac05") {
        // pass
        special = true;
        if (name == "GEN_Var3cUp" || name == "GEN_isrmuRfac10_fsrmuRfac20") {
            up = true;
        }
    } else if (std::regex_match(name, match, regex1a) || std::regex_match(name, match, regex1b) || std::regex_match(name, match, regex2a) || std::regex_match(name, match, regex2b)) {
        mur = std::stof(match[1].str());
        muf = std::stof(match[2].str());
        id = std::stoul(match[3].str());
        idStr = match[3].str();

        if (match.size() > 4) {
            if (std::stof(match[4].str()) != mur || std::stof(match[5].str()) != muf) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                throw RuntimeError("SystematicsManager::TheoryInfo::TheoryInfo: ME and PS MUR and MUF do not match", InternalError::UndefinedBehaviour);
            }
        }

        if (name.find("ME_ONLY") != std::string::npos) {
            return;
        }
    } else if (std::regex_match(name, match, regex3a) || std::regex_match(name, match, regex3b)) {
        mur = std::stof(match[1].str());
        muf = std::stof(match[2].str());
        id = std::stoul(match[3].str());
        idStr = match[3].str();

        category = TheoryEWK;

        if (name.find("ME_ONLY") != std::string::npos) {
            return;
        }

        if (name.find("LO1") != std::string::npos) {
            return;
        }

        if (name == "GEN_MUR1_MUF1_PDF303200_EXPASSEW") {
            category = TheoryNominal;
        }
    } else if (std::regex_match(name, match, regex3c)) {
        return;
    } else if (std::regex_match(name, match, regex4a)) {
        id = std::stoul(match[1].str()) + std::stoul(match[2].str());
        idStr = match[1].str();
        if (match[2].str().size() == 3) {
            idStr.replace(3, 3, match[2].str()); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        } else if (match[2].str().size() == 2) {
            idStr.replace(4, 2, match[2].str()); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        } else if (match[2].str().size() == 1) {
            idStr.replace(5, 1, match[2].str()); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        }
    } else if (std::regex_match(name, match, regex4b)) {
        id = std::stoul(match[1].str());
        idStr = match[1].str();
    } else if (std::regex_match(name, match, regex5a)) {
        mur = std::stof(match[1].str());
    } else if (std::regex_match(name, match, regex5b)) {
        muf = std::stof(match[1].str());
    } else if (std::regex_match(name, match, regex5c) || std::regex_match(name, match, regex5d)) {
        mur = std::stof(match[1].str());
        muf = std::stof(match[2].str());
    } else {
        for (const std::string &w : SYS_WHITELIST) {
            if (name.find(w) != std::string::npos) {
                return;
            }
        }

        throw RuntimeError("Unknown systematics " + name, InternalError::NotSupported);
    }

    if (mur == 10 || mur == 100) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        mur = 1;                   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }
    if (muf == 10 || muf == 100) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        muf = 1;                   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }
    if (mur == 5 || mur == 50) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        mur = 0.5;               // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }
    if (muf == 5 || muf == 50) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        muf = 0.5;               // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }
    if (mur == 20 || mur == 200) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        mur = 2;                   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }
    if (muf == 20 || muf == 200) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        muf = 2;                   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    if ((mur == 0.5 && muf == 2) || (mur == 2 && muf == 0.5)) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        return;
    }

    valid = true;

    if (special) {
        if (name.find("Var3c") != std::string::npos) {
            category = TheoryISR;
        } else {
            category = TheoryFSR;
        }
        return;
    }

    if (idStr.empty()
        || idStr.starts_with("260")
        || idStr.starts_with("261")
        || idStr.starts_with("263")
        || idStr.starts_with("303")
        || idStr.starts_with("904")
        || idStr.starts_with("909")
        || idStr.starts_with("914")
        || idStr.starts_with("933")) {
        if (idStr != "303400") {
            nominalPDF = true;
        }
    }

    if (idStr.starts_with("265")
        || idStr.starts_with("266")
        || idStr.starts_with("269")
        || idStr.starts_with("270")) {
        category = TheoryPDFAlphaSVariation;
        alphaS = true;
        return;
    }

    if (!nominalPDF) {
        category = TheoryPDFChoice;
        return;
    }

    if (category == TheoryEWK) {
        return;
    }

    if (mur == 1 && muf == 1) {
        if (idStr == "303200" || idStr.ends_with("000")) {
            category = TheoryNominal;
        } else {
            if (idStr.front() == '9') {
                category = TheoryPDF4LHCAlphaSVariation;
            } else {
                category = TheoryPDFAlphaSVariation;
            }
        }
    } else if (mur == 1 && (muf == 0.5 || muf == 2.0)) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        category = TheoryScaleFactorisation;
        if (muf == 2.0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            up = true;
        }
    } else if (muf == 1 && (mur == 0.5 || mur == 2.0)) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        category = TheoryScaleRenormalisation;
        if (mur == 2.0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            up = true;
        }
    } else {
        category = TheoryScaleCombined;
    }
}

bool TheoryInfo::operator<(const TheoryInfo &i) const
{
    return std::tie(category, alphaS, id, mur, muf, up, name) < std::tie(i.category, i.alphaS, i.id, i.mur, i.muf, i.up, i.name);
}

std::ostream &operator<<(std::ostream &os, const TheoryInfo &i)
{
    os << "PDF: " << i.id << ", mur=" << i.mur << ", muf=" << i.muf << ", " << categoryToString(i.category);
    if (i.category == TheoryISR || i.category == TheoryFSR) {
        os << " (" << (i.up ? "up" : "down") << ")";
    }
    os << " | " << i.name;
    return os;
}

} // namespace Systematics

SystematicsManager::SystematicsManager(ConfigManager *config,
                                       Systematics::Type type,
                                       TFile *file,
                                       const std::string &initialId,
                                       bool truthTree)
    : _config(config)
{
    if (!initialId.empty()) {
        setupTheory(initialId, truthTree);
    }

    std::unique_ptr<TH1> hist;

    // Nominal:
    auto &listNominal = _map.emplace(Systematics::Nominal, std::set<Systematics::Info>()).first->second;
    listNominal.emplace(Systematics::Nominal, std::string(Systematics::TreeNominal));

    // Total (without nominal)
    auto &listTotal = _map.emplace(Systematics::Total, std::set<Systematics::Info>()).first->second;

    // FakeFactors:
    auto &listFakeFactors = _map.emplace(Systematics::FakeFactors, std::set<Systematics::Info>()).first->second;
    listFakeFactors.emplace(Systematics::FakeFactors, std::string(Systematics::OutFakesElectron) + "__1down", Systematics::FakeFactorsElectron);
    listFakeFactors.emplace(Systematics::FakeFactors, std::string(Systematics::OutFakesElectron) + "__1up", Systematics::FakeFactorsElectron);
    listFakeFactors.emplace(Systematics::FakeFactors, std::string(Systematics::OutFakesMuon) + "__1down", Systematics::FakeFactorsMuon);
    listFakeFactors.emplace(Systematics::FakeFactors, std::string(Systematics::OutFakesMuon) + "__1up", Systematics::FakeFactorsMuon);
    listTotal.insert(listFakeFactors.begin(), listFakeFactors.end());

    // Theory:
    auto &listTheory = _map.emplace(Systematics::Theory, std::set<Systematics::Info>()).first->second;
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_theory"));
    if (hist != nullptr) {
        read(&listTheory, hist.get(), Systematics::Theory);
    }

    // Heavy flavour:
    auto &listHF = _map.emplace(Systematics::HeavyFlavour, std::set<Systematics::Info>()).first->second;
    listHF.emplace(Systematics::HeavyFlavour, std::string(Systematics::OutTheoryHeavyFlavourB) + "__1up", Systematics::HeavyFlavourB);
    listHF.emplace(Systematics::HeavyFlavour, std::string(Systematics::OutTheoryHeavyFlavourC) + "__1up", Systematics::HeavyFlavourC);

    // W mass variation:
    auto &listWMV = _map.emplace(Systematics::WMassVar, std::set<Systematics::Info>()).first->second;
    listWMV.emplace(Systematics::WMassVar, std::string(Systematics::OutWMassVar) + "_signal__1up");
    listWMV.emplace(Systematics::WMassVar, std::string(Systematics::OutWMassVar) + "_signal__1down");

    // Stress test:
    auto &listStressTest = _map.emplace(Systematics::StressTest, std::set<Systematics::Info>()).first->second;
    listStressTest.emplace(Systematics::StressTest, std::string(Systematics::OutStressTestLinear) + "__1up", Systematics::StressTestLinear);
    listStressTest.emplace(Systematics::StressTest, std::string(Systematics::OutStressTestData) + "__1up", Systematics::StressTestData);

    // Do not load all systematics if not needed
    if (type == Systematics::Nominal
        || type == Systematics::FakeFactors
        || type == Systematics::Theory
        || type == Systematics::HeavyFlavour
        || type == Systematics::WMassVar
        || type == Systematics::StressTest) {
        return;
    }

    // Detector (without nominal, fakes and theory)
    auto &listDetector = _map.emplace(Systematics::Detector, std::set<Systematics::Info>()).first->second;

    // JESCalibration and JERCalibrations:
    auto &listJESCalib = _map.emplace(Systematics::JESCalibration, std::set<Systematics::Info>()).first->second;
    auto &listJERCalib = _map.emplace(Systematics::JERCalibration, std::set<Systematics::Info>()).first->second;
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_jetCalib"));
    read(&listJESCalib, hist.get(), Systematics::JESCalibration);
    read(&listJERCalib, hist.get(), Systematics::JERCalibration);
    listTotal.insert(listJESCalib.begin(), listJESCalib.end());
    listTotal.insert(listJERCalib.begin(), listJERCalib.end());
    listDetector.insert(listJESCalib.begin(), listJESCalib.end());
    listDetector.insert(listJERCalib.begin(), listJERCalib.end());

    // JetEfficiency:
    auto &listJetEff = _map.emplace(Systematics::JetEfficiency, std::set<Systematics::Info>()).first->second;
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_jetEffJVT"));
    read(&listJetEff, hist.get(), Systematics::JetEfficiency, Systematics::JVT);
    if (_config->globalConfig()->enableFJVT()) {
        hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_jetEffFJVT"));
        read(&listJetEff, hist.get(), Systematics::JetEfficiency, Systematics::FJVT);
    }
    listTotal.insert(listJetEff.begin(), listJetEff.end());
    listDetector.insert(listJetEff.begin(), listJetEff.end());

    // FTagEfficiency:
    auto &listFTagEff = _map.emplace(Systematics::FTagEfficiency, std::set<Systematics::Info>()).first->second;
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_jetEffFTAG"));
    read(&listFTagEff, hist.get(), Systematics::FTagEfficiency, Systematics::BTagging);
    listTotal.insert(listFTagEff.begin(), listFTagEff.end());
    listDetector.insert(listFTagEff.begin(), listFTagEff.end());

    // EgammaCalibration:
    auto &listEgCalib = _map.emplace(Systematics::EgammaCalibration, std::set<Systematics::Info>()).first->second;
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_egammaCalib"));
    read(&listEgCalib, hist.get(), Systematics::EgammaCalibration);
    listTotal.insert(listEgCalib.begin(), listEgCalib.end());
    listDetector.insert(listEgCalib.begin(), listEgCalib.end());

    // ElectronEfficiency:
    auto &listElEff = _map.emplace(Systematics::ElectronEfficiency, std::set<Systematics::Info>()).first->second;
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_electronEffID"));
    read(&listElEff, hist.get(), Systematics::ElectronEfficiency, Systematics::Identification);
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_electronEffReco"));
    read(&listElEff, hist.get(), Systematics::ElectronEfficiency, Systematics::Reconstruction);
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_electronEffIso"));
    read(&listElEff, hist.get(), Systematics::ElectronEfficiency, Systematics::Isolation);
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_electronEffTrigger"));
    read(&listElEff, hist.get(), Systematics::ElectronEfficiency, Systematics::TriggerEff);
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_electronEffCharge"));
    read(&listElEff, hist.get(), Systematics::ElectronEfficiency, Systematics::ChargeFlip);
    if (_config->jobConfig()->chargeFlipMode() == ChargeFlip::EgammaECIDS) {
        hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_electronEffECIDS"));
        read(&listElEff, hist.get(), Systematics::ElectronEfficiency, Systematics::ECIDS);
    }
    listTotal.insert(listElEff.begin(), listElEff.end());
    listDetector.insert(listElEff.begin(), listElEff.end());

    // MuonCalibration:
    auto &listMuCalib = _map.emplace(Systematics::MuonCalibration, std::set<Systematics::Info>()).first->second;
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_muonCalib"));
    read(&listMuCalib, hist.get(), Systematics::MuonCalibration);
    listTotal.insert(listMuCalib.begin(), listMuCalib.end());
    listDetector.insert(listMuCalib.begin(), listMuCalib.end());

    // MuonEfficiency:
    auto &listMuEff = _map.emplace(Systematics::MuonEfficiency, std::set<Systematics::Info>()).first->second;
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_muonEffReco"));
    read(&listMuEff, hist.get(), Systematics::MuonEfficiency, Systematics::Reconstruction);
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_muonEffIso"));
    read(&listMuEff, hist.get(), Systematics::MuonEfficiency, Systematics::Isolation);
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_muonEffTrig"));
    read(&listMuEff, hist.get(), Systematics::MuonEfficiency, Systematics::TriggerEff);
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_muonEffTTVA"));
    read(&listMuEff, hist.get(), Systematics::MuonEfficiency, Systematics::TTVA);
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_muonEffBadMuonVeto"));
    read(&listMuEff, hist.get(), Systematics::MuonEfficiency, Systematics::BadMuonVeto);
    listTotal.insert(listMuEff.begin(), listMuEff.end());
    listDetector.insert(listMuEff.begin(), listMuEff.end());

    // MET:
    auto &listMET = _map.emplace(Systematics::MET, std::set<Systematics::Info>()).first->second;
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_MET"));
    read(&listMET, hist.get(), Systematics::MET);
    listTotal.insert(listMET.begin(), listMET.end());
    listDetector.insert(listMET.begin(), listMET.end());

    // PileUp:
    auto &listPileUp = _map.emplace(Systematics::PileUp, std::set<Systematics::Info>()).first->second;
    hist = std::unique_ptr<TH1>(file->Get<TH1>("systematics_PRW"));
    read(&listPileUp, hist.get(), Systematics::PileUp);
    listTotal.insert(listPileUp.begin(), listPileUp.end());
    listDetector.insert(listPileUp.begin(), listPileUp.end());
}

const std::set<Systematics::Info> &SystematicsManager::getSet(Systematics::Type type) const
{
    if (type == Systematics::Unknown) {
        throw RuntimeError("unknown systematics", ConfigError::GenericConfigurationError);
    }

    if (type == Systematics::Theory && _theoryNominalOnly) {
        return _map.at(Systematics::Nominal);
    }

    return _map.at(type);
}

const std::set<Systematics::TheoryInfo> &SystematicsManager::getTheorySet(Systematics::Category category) const
{
    return _theory.at(category);
}

std::set<std::string> SystematicsManager::getSetPlain(Systematics::Type type) const
{
    const std::set<Systematics::Info> &list = getSet(type);

    std::set<std::string> out{};
    for (const Systematics::Info &sys : list) {
        if (sys.type != Systematics::Nominal) {
            out.emplace(sys.name);
        }
    }
    return out;
}

std::string SystematicsManager::setupTheory(const std::string &id,
                                            bool truthTree)
{
    _theorySampleId = id;

    _theoryNominalOnly = false;
    if (id.find("ttbar") != std::string::npos
        || id.find("top") != std::string::npos) {
        _theorySplitScale = true;
    }

    if (id.find("Wjets") != std::string::npos
        || id.find("Zjets") != std::string::npos
        || id.find("multiboson") != std::string::npos) {
        _theoryHasHessian = true;
    }

    if (id.find("MiNNLO") != std::string::npos && id.find("stable") == std::string::npos) {
        _theoryNoPDF4LHC = true;
    }

    if (id.find("ttbar_inclusive_fast") != std::string::npos
        || id.find("ttbar_enhanced_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_dyn_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_fast") != std::string::npos
        || id.find("singletop_inclusive_noWt_fast") != std::string::npos) {
        _theoryNominalOnly = !truthTree;
        return std::string(Systematics::TreeFast);
    }
    if (id.find("ttbar_inclusive_aMcAtNlo_fast") != std::string::npos
        || id.find("ttbar_enhanced_aMcAtNlo_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_aMcAtNlo_fast") != std::string::npos
        || id.find("singletop_inclusive_noWt_aMcAtNlo_fast") != std::string::npos) {
        _theoryNominalOnly = !truthTree;
        return std::string(Systematics::TreeAMCatNLO);
    }
    if (id.find("ttbar_inclusive_Herwig71_fast") != std::string::npos
        || id.find("ttbar_enhanced_Herwig71_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_dyn_Herwig72_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_Herwig71_fast") != std::string::npos
        || id.find("singletop_inclusive_noWt_Herwig70_fast") != std::string::npos) {
        _theoryNominalOnly = !truthTree;
        return std::string(Systematics::TreeHerwig7);
    }
    if (id.find("ttbar_inclusive_hdamp_fast") != std::string::npos
        || id.find("ttbar_enhanced_hdamp_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_dyn_hdamp_fast") != std::string::npos) {
        _theoryISRFSROnly = !truthTree;
        return std::string(Systematics::TreeHdamp);
    }
    if (id.find("ttbar_inclusive_pThard_fast") != std::string::npos
        || id.find("ttbar_enhanced_pThard_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_dyn_pThard_fast") != std::string::npos) {
        _theoryNominalOnly = !truthTree;
        return std::string(Systematics::TreePtHard);
    }
    if (id.find("ttbar_inclusive_madspin_fast") != std::string::npos
        || id.find("ttbar_enhanced_madspin_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_dyn_madspin") != std::string::npos) {
        _theoryNominalOnly = !truthTree;
        return std::string(Systematics::TreeMadSpin);
    }
    if (id.find("ttbar_inclusive_Trec_fast") != std::string::npos
        || id.find("ttbar_enhanced_Trec_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_dyn_Trec") != std::string::npos) {
        _theoryNominalOnly = !truthTree;
        return std::string(Systematics::TreeTopRecoil);
    }
    if (id.find("ttbar_inclusive_mtop169_fast") != std::string::npos
        || id.find("ttbar_enhanced_mtop169_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_dyn_mtop169_fast") != std::string::npos) {
        _theoryNominalOnly = !truthTree;
        return std::string(Systematics::TreeMTop169);
    }
    if (id.find("ttbar_inclusive_mtop172_fast") != std::string::npos
        || id.find("ttbar_enhanced_mtop172_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_dyn_mtop172_fast") != std::string::npos) {
        _theoryNominalOnly = !truthTree;
        return std::string(Systematics::TreeMTop172);
    }
    if (id.find("ttbar_inclusive_mtop173_fast") != std::string::npos
        || id.find("ttbar_enhanced_mtop173_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_dyn_mtop173_fast") != std::string::npos) {
        _theoryNominalOnly = !truthTree;
        return std::string(Systematics::TreeMTop173);
    }
    if (id.find("ttbar_inclusive_mtop176_fast") != std::string::npos
        || id.find("ttbar_enhanced_mtop176_fast") != std::string::npos
        || id.find("singletop_inclusive_Wt_DR_dyn_mtop176_fast") != std::string::npos) {
        _theoryNominalOnly = !truthTree;
        return std::string(Systematics::TreeMTop176);
    }

    // special handling
    if (id.find("singletop_inclusive_noWt") != std::string::npos
        || id.find("raretop_MC") != std::string::npos) {
        _theoryNominalOnly = true;
    }

    return std::string(Systematics::TreeTheory);
}

void SystematicsManager::loadFinalTheorySet(const std::vector<Histograms::Source> &predictions)
{
    auto &list = _map.at(Systematics::Theory);
    list.clear();
    for (const Histograms::Source &source : predictions) {
        if (source.files.empty()) {
            continue;
        }

        const Systematics::Summary summary = source.sample->unfoldingSignal ? Systematics::TheorySignalSummary : Systematics::TheoryBackgroundSummary;
        const std::string sampleId = source.sample->unfoldingSignal ? "signal" : source.sample->id;

        TFile *file = source.files.front().get();
        for (const std::unique_ptr<TFile> &f : source.files) {
            if (std::string(f->GetName()).find("CrossSection") != std::string::npos) {
                if (f->GetDirectory((std::string(Systematics::OutTheoryCrossSection) + "_" + sampleId + "__1up").c_str()) != nullptr) {
                    list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryCrossSection) + "_" + sampleId + "__1up", Systematics::TheoryCrossSection, summary, Systematics::TheoryCrossSectionSummary);
                    list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryCrossSection) + "_" + sampleId + "__1down", Systematics::TheoryCrossSection, summary, Systematics::TheoryCrossSectionSummary);
                }
            } else if (std::string(f->GetName()).find("Theory") != std::string::npos) {
                file = f.get();
            }
        }

        if (file->GetDirectory((std::string(Systematics::OutTheoryPDFAlphaSVariation) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryPDFAlphaSVariation) + "_" + sampleId + "__1up", Systematics::TheoryPDFAlphaSVariation, summary, Systematics::TheoryPDFSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryPDFAlphaSVariation) + "_" + sampleId + "__1down", Systematics::TheoryPDFAlphaSVariation, summary, Systematics::TheoryPDFSummary);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryPDF4LHCAlphaSVariation) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryPDF4LHCAlphaSVariation) + "_" + sampleId + "__1up", Systematics::TheoryPDF4LHCAlphaSVariation, summary, Systematics::TheoryPDFSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryPDF4LHCAlphaSVariation) + "_" + sampleId + "__1down", Systematics::TheoryPDF4LHCAlphaSVariation, summary, Systematics::TheoryPDFSummary);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryPDFChoice) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryPDFChoice) + "_" + sampleId + "__1up", Systematics::TheoryPDFChoice, summary, Systematics::TheoryPDFSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryPDFChoice) + "_" + sampleId + "__1down", Systematics::TheoryPDFChoice, summary, Systematics::TheoryPDFSummary);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryScaleCombined) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryScaleCombined) + "_" + sampleId + "__1up", Systematics::TheoryScaleCombined, summary, Systematics::TheoryScaleSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryScaleCombined) + "_" + sampleId + "__1down", Systematics::TheoryScaleCombined, summary, Systematics::TheoryScaleSummary);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryScaleRenormalisation) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryScaleRenormalisation) + "_" + sampleId + "__1up", Systematics::TheoryScaleRenormalisation, summary, Systematics::TheoryScaleSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryScaleRenormalisation) + "_" + sampleId + "__1down", Systematics::TheoryScaleRenormalisation, summary, Systematics::TheoryScaleSummary);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryScaleFactorisation) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryScaleFactorisation) + "_" + sampleId + "__1up", Systematics::TheoryScaleFactorisation, summary, Systematics::TheoryScaleSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryScaleFactorisation) + "_" + sampleId + "__1down", Systematics::TheoryScaleFactorisation, summary, Systematics::TheoryScaleSummary);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryEWK) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryEWK) + "_" + sampleId + "__1up", Systematics::TheoryEWK, summary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryEWK) + "_" + sampleId + "__1down", Systematics::TheoryEWK, summary);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryISR) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryISR) + "_" + sampleId + "__1up", Systematics::TheoryISR, summary, Systematics::TheoryISRFSRSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryISR) + "_" + sampleId + "__1down", Systematics::TheoryISR, summary, Systematics::TheoryISRFSRSummary);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryFSR) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryFSR) + "_" + sampleId + "__1up", Systematics::TheoryFSR, summary, Systematics::TheoryISRFSRSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryFSR) + "_" + sampleId + "__1down", Systematics::TheoryFSR, summary, Systematics::TheoryISRFSRSummary);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryHdamp) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryHdamp) + "_" + sampleId + "__1up", Systematics::TheoryHdamp, summary, Systematics::TheoryHdampSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryHdamp) + "_" + sampleId + "__1down", Systematics::TheoryHdamp, summary, Systematics::TheoryHdampSummary, true);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryPtHard) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryPtHard) + "_" + sampleId + "__1up", Systematics::TheoryPtHard, summary, Systematics::TheoryPtHardSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryPtHard) + "_" + sampleId + "__1down", Systematics::TheoryPtHard, summary, Systematics::TheoryPtHardSummary, true);
        } else if (file->GetDirectory((std::string(Systematics::OutTheoryGeneratorAMCatNLO) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryGeneratorAMCatNLO) + "_" + sampleId + "__1up", Systematics::TheoryGeneratorAMCatNLO, summary, Systematics::TheoryGeneratorSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryGeneratorAMCatNLO) + "_" + sampleId + "__1down", Systematics::TheoryGeneratorAMCatNLO, summary, Systematics::TheoryGeneratorSummary, true);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryMadSpin) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryMadSpin) + "_" + sampleId + "__1up", Systematics::TheoryMadSpin, summary, Systematics::TheoryMadSpinSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryMadSpin) + "_" + sampleId + "__1down", Systematics::TheoryMadSpin, summary, Systematics::TheoryMadSpinSummary, true);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryTopRecoil) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryTopRecoil) + "_" + sampleId + "__1up", Systematics::TheoryTopRecoil, summary, Systematics::TheoryTopRecoilSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryTopRecoil) + "_" + sampleId + "__1down", Systematics::TheoryTopRecoil, summary, Systematics::TheoryTopRecoilSummary, true);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryMTop) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryMTop) + "_" + sampleId + "__1up", Systematics::TheoryMTop, summary, Systematics::TheoryMTopSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryMTop) + "_" + sampleId + "__1down", Systematics::TheoryMTop, summary, Systematics::TheoryMTopSummary);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryShoweringHerwig7) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryShoweringHerwig7) + "_" + sampleId + "__1up", Systematics::TheoryShoweringHerwig7, summary, Systematics::TheoryShoweringSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryShoweringHerwig7) + "_" + sampleId + "__1down", Systematics::TheoryShoweringHerwig7, summary, Systematics::TheoryShoweringSummary, true);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryDRDS) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryDRDS) + "_" + sampleId + "__1up", Systematics::TheoryDRDS, summary, Systematics::TheoryDRDSSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryDRDS) + "_" + sampleId + "__1down", Systematics::TheoryDRDS, summary, Systematics::TheoryDRDSSummary, true);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryHeavyFlavourB) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryHeavyFlavourB) + "_" + sampleId + "__1up", Systematics::TheoryHeavyFlavourB, summary, Systematics::TheoryHeavyFlavourSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryHeavyFlavourB) + "_" + sampleId + "__1down", Systematics::TheoryHeavyFlavourB, summary, Systematics::TheoryHeavyFlavourSummary, true);
        }
        if (file->GetDirectory((std::string(Systematics::OutTheoryHeavyFlavourC) + "_" + sampleId + "__1up").c_str()) != nullptr) {
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryHeavyFlavourC) + "_" + sampleId + "__1up", Systematics::TheoryHeavyFlavourC, summary, Systematics::TheoryHeavyFlavourSummary);
            list.emplace(Systematics::Theory, std::string(Systematics::OutTheoryHeavyFlavourC) + "_" + sampleId + "__1down", Systematics::TheoryHeavyFlavourC, summary, Systematics::TheoryHeavyFlavourSummary, true);
        }
    }

    auto &listTotal = _map.at(Systematics::Total);
    listTotal.insert(list.begin(), list.end());
}

void SystematicsManager::loadAdditionalSystematicsSet(const std::vector<Histograms::Source> &predictions)
{
    auto &list = _map.at(Systematics::Theory);
    list.clear();
    for (const Histograms::Source &source : predictions) {
        if (source.files.empty()) {
            continue;
        }
        const std::string sampleId = source.sample->unfoldingSignal ? "signal" : source.sample->id;

        for (const std::unique_ptr<TFile> &f : source.files) {
            if (std::string(f->GetName()).find("WMassVar") != std::string::npos) {
                if (f->GetDirectory((std::string(Systematics::OutWMassVar) + "_" + sampleId + "__1up").c_str()) != nullptr) {
                    list.emplace(Systematics::WMassVar, std::string(Systematics::OutWMassVar) + "_" + sampleId + "__1up", Systematics::Generic, Systematics::WMassVarSummary, Systematics::TheoryOtherSummary);
                    list.emplace(Systematics::WMassVar, std::string(Systematics::OutWMassVar) + "_" + sampleId + "__1down", Systematics::Generic, Systematics::WMassVarSummary, Systematics::TheoryOtherSummary);
                }
            }
        }
    }
    auto &listTotal = _map.at(Systematics::Total);
    listTotal.insert(list.begin(), list.end());
}

std::string SystematicsManager::branchName(const std::string &branch,
                                           Systematics::Quantity quantity,
                                           bool isLite)
{
    if (_current == nullptr || _current->type == Systematics::Unknown) {
        throw RuntimeError("unknown systematics", ConfigError::GenericConfigurationError);
    }

    if (isLite) {
        return branch;
    }

    std::string out{branch};
    std::string suffix{"_"};

    switch (quantity) {
    case Systematics::PileUpWeight:
        if (_current->type == Systematics::PileUp) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::JetSelected:
    case Systematics::ElectronSelected:
    case Systematics::MuonSelected:
    case Systematics::PhotonSelected:
        if (_current->type == Systematics::EgammaCalibration || _current->type == Systematics::MuonCalibration || _current->type == Systematics::JESCalibration || _current->type == Systematics::JERCalibration) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::JetPt:
        if (_current->type == Systematics::JESCalibration || _current->type == Systematics::JERCalibration) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::JetEffJVT:
        if (_current->type == Systematics::EgammaCalibration || _current->type == Systematics::MuonCalibration
            || _current->type == Systematics::JESCalibration || _current->type == Systematics::JERCalibration
            || (_current->type == Systematics::JetEfficiency && _current->category == Systematics::JVT)) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::JetEffFJVT:
        if (_current->type == Systematics::EgammaCalibration || _current->type == Systematics::MuonCalibration
            || _current->type == Systematics::JESCalibration || _current->type == Systematics::JERCalibration
            || (_current->type == Systematics::JetEfficiency && _current->category == Systematics::FJVT)) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::JetEffBTagging:
        if (_current->type == Systematics::EgammaCalibration || _current->type == Systematics::MuonCalibration
            || _current->type == Systematics::JESCalibration || _current->type == Systematics::JERCalibration
            || (_current->type == Systematics::FTagEfficiency && _current->category == Systematics::BTagging)) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::ElectronCrackVeto:
    case Systematics::ElectronPt:
    case Systematics::ElectronIsolated:
        if (_current->type == Systematics::EgammaCalibration) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::MuonPt:
    case Systematics::MuonIsBadMuon:
    case Systematics::MuonIsHighPt:
    case Systematics::MuonIsolated:
        if (_current->type == Systematics::MuonCalibration) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::TauSelected:
    case Systematics::TauPt:
    case Systematics::TauID:
    case Systematics::TauEffReco:
    case Systematics::TauEffID:
        // TODO(tau-systematics): Implement suffix for all tau systematics
        break;
    case Systematics::PhotonPt:
    case Systematics::PhotonIsolated:
        if (_current->type == Systematics::EgammaCalibration) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::ElectronEffID:
        if (_current->type == Systematics::ElectronEfficiency && _current->category == Systematics::Identification) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::ElectronEffIsolation:
        if (_current->type == Systematics::ElectronEfficiency && _current->category == Systematics::Isolation) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::ElectronEffReco:
        if (_current->type == Systematics::ElectronEfficiency && _current->category == Systematics::Reconstruction) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::ElectronEffChargeFlip:
        if (_current->type == Systematics::ElectronEfficiency && _current->category == Systematics::ChargeFlip) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::ElectronEffECIDS:
        if (_current->type == Systematics::ElectronEfficiency && _current->category == Systematics::ECIDS) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::ElectronEffTriggerSF:
        if (_current->type == Systematics::ElectronEfficiency && _current->category == Systematics::TriggerEff) {
            if (_current->tree.find("TriggerEff") == std::string::npos) {
                suffix.append(_current->tree);
            }
        }
        break;
    case Systematics::ElectronEffTriggerMC:
        if (_current->type == Systematics::ElectronEfficiency && _current->category == Systematics::TriggerEff) {
            if (_current->tree.find("TriggerEff") != std::string::npos) {
                suffix.append(_current->tree);
            }
        }
        break;
    case Systematics::MuonEffIsolation:
        if (_current->type == Systematics::MuonEfficiency && _current->category == Systematics::Isolation) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::MuonEffReco:
        if (_current->type == Systematics::MuonEfficiency && _current->category == Systematics::Reconstruction) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::MuonEffTTVA:
        if (_current->type == Systematics::MuonEfficiency && _current->category == Systematics::TTVA) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::MuonEffTrigger:
        if (_current->type == Systematics::MuonEfficiency && _current->category == Systematics::TriggerEff) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::MuonEffBadMuonVeto:
        if (_current->type == Systematics::MuonEfficiency && _current->category == Systematics::BadMuonVeto) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::METQuantity:
        if (_current->type == Systematics::EgammaCalibration || _current->type == Systematics::MuonCalibration
            || _current->type == Systematics::JESCalibration || _current->type == Systematics::JERCalibration
            || _current->type == Systematics::MET) {
            suffix.append(_current->tree);
        }
        break;
    case Systematics::TheoryWeight:
        break;
    }

    if (suffix != "_") {
        out.append(suffix);

        std::cout << "\tUsing systematics branch '" << out << "'.\n";

        return out;
    }

    suffix.append(Systematics::TreeNominal);
    out.append(suffix);

    return out;
}

void SystematicsManager::read(std::set<Systematics::Info> *list,
                              const TH1 *hist,
                              Systematics::Type type,
                              Systematics::Category category)
{
    if (hist == nullptr) {
        throw LogicError(Systematics::typeToString(type) + " " + Systematics::categoryToString(category), IOError::InputHistogramMissing);
    }

    if (type == Systematics::Theory) {
        readTheory(list, hist);
        return;
    }

    const TAxis *axis = hist->GetXaxis();
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        const std::string name = axis->GetBinLabel(i);
        if (name.empty() || name == " " || name == Systematics::TreeNominal) {
            continue;
        }

        if (type == Systematics::JESCalibration && name.find("JER") != std::string::npos) {
            continue;
        }

        if (type == Systematics::JERCalibration && name.find("JER") == std::string::npos) {
            continue;
        }

        if (type == Systematics::FTagEfficiency && category == Systematics::BTagging) {
            // TODO(tadej): properly handle GN2v01
            if (_config->globalConfig()->flavourTagging() != FlavourTagging::GN2v01) {
                const std::regex FTagRegex("Eigen_(C|B|Light)_([0-9]+)");
                std::smatch matches;
                if (std::regex_search(name, matches, FTagRegex)) {
                    if ((matches[1] == "B" && std::stoi(matches[2]) >= 9)           // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        || (matches[1] == "C" && std::stoi(matches[2]) >= 4)        // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        || (matches[1] == "Light" && std::stoi(matches[2]) >= 4)) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        continue;
                    }
                }
            }
        }

        auto [it, _] = list->emplace(type, name, category);
        if (it->symmetrize) {
            list->emplace(type, name, category, Systematics::OtherSummary, Systematics::TheoryOtherSummary, true);
        }
    }
}

void SystematicsManager::readTheory(std::set<Systematics::Info> *list,
                                    const TH1 *hist)
{
    if (hist == nullptr) {
        throw LogicError(Systematics::typeToString(Systematics::Theory), IOError::InputHistogramMissing);
    }

    auto &setCrossSection = _theory.emplace(Systematics::TheoryCrossSection, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setScaleCombined = _theory.emplace(Systematics::TheoryScaleCombined, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setScaleRenormalisation = _theory.emplace(Systematics::TheoryScaleRenormalisation, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setScaleFactorisation = _theory.emplace(Systematics::TheoryScaleFactorisation, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setPDFVariation = _theory.emplace(Systematics::TheoryPDFAlphaSVariation, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setPDF4LHCVariation = _theory.emplace(Systematics::TheoryPDF4LHCAlphaSVariation, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setPDFChoice = _theory.emplace(Systematics::TheoryPDFChoice, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setEWK = _theory.emplace(Systematics::TheoryEWK, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setISR = _theory.emplace(Systematics::TheoryISR, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setFSR = _theory.emplace(Systematics::TheoryFSR, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setHdamp = _theory.emplace(Systematics::TheoryHdamp, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setPtHard = _theory.emplace(Systematics::TheoryPtHard, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setMadSpin = _theory.emplace(Systematics::TheoryMadSpin, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setTopRecoil = _theory.emplace(Systematics::TheoryTopRecoil, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setMTop = _theory.emplace(Systematics::TheoryMTop, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setGeneratorAMCatNLO = _theory.emplace(Systematics::TheoryGeneratorAMCatNLO, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setShoweringHerwig7 = _theory.emplace(Systematics::TheoryShoweringHerwig7, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setDRDS = _theory.emplace(Systematics::TheoryDRDS, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setHeavyFlavourB = _theory.emplace(Systematics::TheoryHeavyFlavourB, std::set<Systematics::TheoryInfo>()).first->second;
    auto &setHeavyFlavourC = _theory.emplace(Systematics::TheoryHeavyFlavourC, std::set<Systematics::TheoryInfo>()).first->second;

    std::vector<std::reference_wrapper<std::set<Systematics::TheoryInfo>>> setsAllWithoutNominal
        = {setCrossSection,
           setScaleCombined,
           setScaleRenormalisation,
           setScaleFactorisation,
           setPDFVariation,
           setPDFChoice,
           setISR,
           setFSR,
           setHdamp,
           setPtHard,
           setMadSpin,
           setTopRecoil,
           setMTop,
           setGeneratorAMCatNLO,
           setShoweringHerwig7,
           setDRDS,
           setHeavyFlavourB,
           setHeavyFlavourC};

    const TAxis *axis = hist->GetXaxis();

    // check for EWK and special PDF4LHC sets
    bool PDF4LHCNeedsAlphaS{};
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        const std::string name = axis->GetBinLabel(i);
        if (Systematics::isEWKTheory(name)) {
            _theoryHasEWK = true;
        }
        if (name.find("909") != std::string::npos) {
            PDF4LHCNeedsAlphaS = true;
        }
    }

    // Add sample nominal
    list->emplace(Systematics::Theory, "GEN_sample_" + _theorySampleId, Systematics::Generic);

    bool hasNominal{};
    for (int i = 1; i <= hist->GetNbinsX(); i++) {
        const std::string name = axis->GetBinLabel(i);
        if (name.empty() || name == " " || name == Systematics::TreeNominal) {
            continue;
        }

        Systematics::TheoryInfo t(name);
        if (!t.valid) {
            continue;
        }

        if (!_theoryHasHessian && t.id == 303200) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            continue;
        }

        if (_theoryISRFSROnly && t.category != Systematics::TheoryISR && t.category != Systematics::TheoryFSR && t.category != Systematics::TheoryScaleCombined) {
            continue;
        }

        bool ignore{};
        if (_config->globalConfig()->usePDF4LHC() && !_theoryNoPDF4LHC && (t.category == Systematics::TheoryPDFAlphaSVariation || t.category == Systematics::TheoryPDFChoice)) {
            if (!PDF4LHCNeedsAlphaS || t.category != Systematics::TheoryPDFAlphaSVariation || !t.alphaS) {
                ignore = true;
            }
        }
        if (!_config->globalConfig()->usePDF4LHC() && t.category == Systematics::TheoryPDF4LHCAlphaSVariation) {
            continue;
        }

        if (!ignore) {
            list->emplace(Systematics::Theory, name, Systematics::Generic);
        }

        if (t.category == Systematics::TheoryNominal) {
            if (_theoryHasEWK && Systematics::isEWKTheory(t.name)) {
                _theoryNameNominalEWK = t.name;
                t.category = Systematics::TheoryEWK;
                setEWK.insert(std::move(t));
                continue;
            }

            hasNominal = true;
            _theoryNameNominal = t.name;
            for (std::set<Systematics::TheoryInfo> &set : setsAllWithoutNominal) {
                set.insert(t);
            }
        } else if (t.category == Systematics::TheoryScaleCombined
                   || t.category == Systematics::TheoryScaleRenormalisation
                   || t.category == Systematics::TheoryScaleFactorisation) {
            if (t.category == Systematics::TheoryScaleRenormalisation) {
                setScaleRenormalisation.insert(t);
            } else if (t.category == Systematics::TheoryScaleFactorisation) {
                setScaleFactorisation.insert(t);
            }
            t.category = Systematics::TheoryScaleCombined;
            setScaleCombined.insert(t);
        } else if (t.category == Systematics::TheoryPDFChoice) {
            setPDFChoice.insert(std::move(t));
        } else if (t.category == Systematics::TheoryPDFAlphaSVariation) {
            setPDFVariation.insert(t);
            if (_theoryNoPDF4LHC || (PDF4LHCNeedsAlphaS && t.alphaS)) {
                t.category = Systematics::TheoryPDF4LHCAlphaSVariation;
                setPDF4LHCVariation.insert(t);
            }
        } else if (t.category == Systematics::TheoryPDF4LHCAlphaSVariation) {
            setPDF4LHCVariation.insert(std::move(t));
        } else if (t.category == Systematics::TheoryEWK) {
            setEWK.insert(std::move(t));
        } else if (t.category == Systematics::TheoryISR) {
            setISR.insert(std::move(t));
        } else if (t.category == Systematics::TheoryFSR) {
            setFSR.insert(std::move(t));
        }
    }

    std::vector<std::reference_wrapper<std::set<Systematics::TheoryInfo>>> setsNominalFixup
        = {setScaleCombined, setScaleRenormalisation, setScaleFactorisation, setPDFVariation, setPDF4LHCVariation, setPDFChoice, setEWK, setISR, setFSR};
    for (std::set<Systematics::TheoryInfo> &set : setsNominalFixup) {
        if (set.size() == 1 && set.begin()->category == Systematics::TheoryNominal) {
            set.clear();
        }
    }

    uint32_t nominalPDF{};
    if (!hasNominal) {
        nominalPDF = setPDFVariation.begin()->id - 1;

        Systematics::TheoryInfo t("GEN_MUR1_MUF1_PDF" + std::to_string(nominalPDF));
        t.name = "";
        std::vector<std::reference_wrapper<std::set<Systematics::TheoryInfo>>> setsNeedNominalOptional
            = {setScaleCombined, setPDFVariation};
        if (_theoryNoPDF4LHC) {
            setsNeedNominalOptional.emplace_back(setPDF4LHCVariation);
        }
        for (std::set<Systematics::TheoryInfo> &set : setsNeedNominalOptional) {
            if (!set.empty()) {
                set.insert(t);
            }
        }

        std::vector<std::reference_wrapper<std::set<Systematics::TheoryInfo>>> setsNeedNominal
            = {setCrossSection, setHdamp, setPtHard, setMadSpin, setTopRecoil, setMTop, setGeneratorAMCatNLO, setShoweringHerwig7, setDRDS, setHeavyFlavourB, setHeavyFlavourC};
        for (std::set<Systematics::TheoryInfo> &set : setsNeedNominal) {
            set.insert(t);
        }

        list->emplace(Systematics::Theory, "", Systematics::Generic);
    } else {
        nominalPDF = setPDFVariation.begin()->id;
    }

    // Fixup missing PDF info
    std::vector<std::reference_wrapper<std::set<Systematics::TheoryInfo>>> setsPDFFixup
        = {setScaleCombined, setScaleRenormalisation, setScaleFactorisation, setEWK, setISR, setFSR};
    for (std::set<Systematics::TheoryInfo> &set : setsPDFFixup) {
        if (set.end()->id == 0) {
            const std::set<Systematics::TheoryInfo> oldSet = set;
            set.clear();
            for (Systematics::TheoryInfo i : oldSet) {
                i.id = nominalPDF;
                set.insert(i);
            }
        }
    }

    if (!setCrossSection.empty()) {
        const std::set<Systematics::TheoryInfo> oldSet = setCrossSection;
        setCrossSection.clear();
        for (Systematics::TheoryInfo i : oldSet) {
            i.category = Systematics::TheoryCrossSection;
            i.tree = Systematics::TreeNominal;
            i.up = true;
            setCrossSection.insert(i);
            i.up = false;
            setCrossSection.insert(i);
        }
    }

    if (!setHdamp.empty()) {
        const std::set<Systematics::TheoryInfo> oldSet = setHdamp;
        setHdamp.clear();
        for (Systematics::TheoryInfo i : oldSet) {
            i.category = Systematics::TheoryHdamp;
            i.tree = Systematics::TreeHdamp;
            setHdamp.insert(i);
        }
    }

    if (!setPtHard.empty()) {
        const std::set<Systematics::TheoryInfo> oldSet = setPtHard;
        setPtHard.clear();
        for (Systematics::TheoryInfo i : oldSet) {
            i.category = Systematics::TheoryPtHard;
            i.tree = Systematics::TreePtHard;
            setPtHard.insert(i);
        }
    }

    if (!setMadSpin.empty()) {
        const std::set<Systematics::TheoryInfo> oldSet = setMadSpin;
        setMadSpin.clear();
        for (Systematics::TheoryInfo i : oldSet) {
            i.category = Systematics::TheoryMadSpin;
            i.tree = Systematics::TreeMadSpin;
            setMadSpin.insert(i);
        }
    }

    if (!setTopRecoil.empty()) {
        const std::set<Systematics::TheoryInfo> oldSet = setTopRecoil;
        setTopRecoil.clear();
        for (Systematics::TheoryInfo i : oldSet) {
            i.category = Systematics::TheoryTopRecoil;
            i.tree = Systematics::TreeTopRecoil;
            setTopRecoil.insert(i);
        }
    }

    if (!setMTop.empty()) {
        const std::set<Systematics::TheoryInfo> oldSet = setMTop;
        setMTop.clear();
        for (Systematics::TheoryInfo i : oldSet) {
            i.category = Systematics::TheoryMTop;
            i.up = true;
            i.tree = Systematics::TreeMTop173;
            setMTop.insert(i);
            i.up = false;
            i.tree = Systematics::TreeMTop172;
            setMTop.insert(i);
        }
    }

    if (!setGeneratorAMCatNLO.empty()) {
        const std::set<Systematics::TheoryInfo> oldSet = setGeneratorAMCatNLO;
        setGeneratorAMCatNLO.clear();
        for (Systematics::TheoryInfo i : oldSet) {
            i.category = Systematics::TheoryGeneratorAMCatNLO;
            i.tree = Systematics::TreeAMCatNLO;
            setGeneratorAMCatNLO.insert(i);
        }
    }

    if (!setShoweringHerwig7.empty()) {
        const std::set<Systematics::TheoryInfo> oldSet = setShoweringHerwig7;
        setShoweringHerwig7.clear();
        for (Systematics::TheoryInfo i : oldSet) {
            i.category = Systematics::TheoryShoweringHerwig7;
            i.tree = Systematics::TreeHerwig7;
            setShoweringHerwig7.insert(i);
        }
    }

    if (!setDRDS.empty()) {
        const std::set<Systematics::TheoryInfo> oldSet = setDRDS;
        setDRDS.clear();
        for (Systematics::TheoryInfo i : oldSet) {
            i.name = "DSDyn";
            i.category = Systematics::TheoryDRDS;
            i.tree = Systematics::TreeDSDyn;
            setDRDS.insert(i);
        }
    }

    if (!setHeavyFlavourB.empty()) {
        const std::set<Systematics::TheoryInfo> oldSet = setHeavyFlavourB;
        setHeavyFlavourB.clear();
        for (Systematics::TheoryInfo i : oldSet) {
            i.category = Systematics::TheoryHeavyFlavourB;
            i.tree = Systematics::OutTheoryHeavyFlavourB;
            i.tree.append("__1up");
            setHeavyFlavourB.insert(i);
        }
    }

    if (!setHeavyFlavourC.empty()) {
        const std::set<Systematics::TheoryInfo> oldSet = setHeavyFlavourC;
        setHeavyFlavourC.clear();
        for (Systematics::TheoryInfo i : oldSet) {
            i.category = Systematics::TheoryHeavyFlavourC;
            i.tree = Systematics::OutTheoryHeavyFlavourC;
            i.tree.append("__1up");
            setHeavyFlavourC.insert(i);
        }
    }

    if (_config->globalConfig()->usePDF4LHC()) {
        setPDFVariation.clear();
    }
}

} // namespace TNAnalysis
