#include "fill/readers/TruthJetReader.h"

#include "common/Constants.h"
#include "common/LorentzChargeVector.h"
#include "common/Units.h"
#include "common/enums/Config.h"
#include "common/enums/Systematics.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"

#include <Math/GenVector/VectorUtil.h>

#include <algorithm>
#include <cfloat>
#include <cstddef>
#include <cstdlib>
#include <map>
#include <ranges>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace TNAnalysis
{

bool TruthJetReader::groupAndProcess(double * /* weight */)
{
    _jet_passed.clear();
    _jet_light.clear();
    _jet_btagged.clear();
    _jet_v.clear();
    _bjet_v.clear();
    _cjet_v.clear();

    for (size_t i = 0; i < t_jet_m->size(); i++) {
        if (t_jet_pt->at(i) * Units::GeV < config()->globalConfig()->jetPtMin()
            || std::abs(t_jet_eta->at(i)) >= config()->globalConfig()->jetEtaMax()) {
            continue;
        }

        _jet_passed.push_back(i);

        // Collect b-tagged jets
        if (config()->globalConfig()->enableBJets() && t_jet_HadronConeExclTruthLabelID->at(i) == 5) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            _jet_btagged.push_back(i);
        } else if (config()->globalConfig()->enableCJets() && t_jet_HadronConeExclTruthLabelID->at(i) == 4) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            _jet_ctagged.push_back(i);
        } else {
            _jet_light.push_back(i);
        }
    }

    if (config()->jobConfig()->minJets() > 0) {
        if (_jet_passed.size() < static_cast<size_t>(config()->jobConfig()->minJets())) {
            return false;
        }
    }

    if (config()->jobConfig()->maxJets() >= 0) {
        if (_jet_passed.size() > static_cast<size_t>(config()->jobConfig()->maxJets())) {
            return false;
        }
    }

    for (const size_t j : _jet_light) {
        _jet_v.push_back(createVector(j));
    }
    std::ranges::sort(_jet_v, LorentzChargeVector::compareByPt);

    for (const size_t j : _jet_btagged) {
        _bjet_v.push_back(createVector(j));
    }
    std::ranges::sort(_bjet_v, LorentzChargeVector::compareByPt);

    for (const size_t j : _jet_ctagged) {
        _cjet_v.push_back(createVector(j));
    }
    std::ranges::sort(_cjet_v, LorentzChargeVector::compareByPt);

    if (t_HF_jet_HFOriginClassification != nullptr) {
        _jet_btagged_HF.clear();
        _jet_ctagged_HF.clear();

        for (size_t i = 0; i < t_HF_jet_m->size(); i++) {
            if (t_HF_jet_pt->at(i) * Units::GeV < config()->globalConfig()->jetPtMin()
                || std::abs(t_HF_jet_eta->at(i)) >= config()->globalConfig()->jetEtaMax()) {
                continue;
            }

            // Collect b-tagged jets
            if (t_HF_jet_HadronConeExclTruthLabelID->at(i) == 5) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                if (t_HF_jet_HFOriginClassification->at(i) == 5) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                    _jet_btagged_HF.push_back(i);
                }
            } else if (t_HF_jet_HadronConeExclTruthLabelID->at(i) == 4) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                if (t_HF_jet_HFOriginClassification->at(i) == 4) {        // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                    _jet_ctagged_HF.push_back(i);
                }
            }
        }
    }

    return true;
}

void TruthJetReader::processHeavyFlavourSys(double *weight)
{
    if (sys()->current().type != Systematics::HeavyFlavour || !sampleInfo()->isTTbar()) {
        return;
    }

    // Do it to make sure it's run
    groupAndProcess(weight);

    double scaling{1.0};
    if (sys()->current().category == Systematics::HeavyFlavourB) {
        if (!_jet_btagged_HF.empty()) {
            scaling = config()->globalConfig()->heavyFlavourBScale();
        } else {
            scaling = config()->globalConfig()->heavyFlavourLightBScale();
        }
    } else if (sys()->current().category == Systematics::HeavyFlavourC) {
        if (_jet_btagged_HF.empty() && !_jet_ctagged_HF.empty()) {
            scaling = config()->globalConfig()->heavyFlavourCScale();
        } else {
            scaling = config()->globalConfig()->heavyFlavourLightCScale();
        }
    }

    (*weight) *= (1.0 + scaling);
}

std::vector<LorentzChargeVector> TruthJetReader::findHadronicW(HadronicWEstimation::Mode mode) const
{

    using ROOT::Math::VectorUtil::DeltaR;

    // Check if enabled
    if (mode == HadronicWEstimation::Disabled) {
        return {};
    }

    // All other algorims besides ClosestCombination, ThreePtOrderedCandidates and FivePtOrderedCandidates will require at least 2 light jets
    if (mode != HadronicWEstimation::ClosestCombination && mode != HadronicWEstimation::ThreePtOrderedCandidates && mode != HadronicWEstimation::FivePtOrderedCandidates && _jet_light.size() < 2) {
        return {};
    }

    // W mass
    double usedWBosonMass = WBosonMass;
    if (sys()->current().type == Systematics::WMassVar && sys()->current().name.find("down") != std::string::npos) {
        usedWBosonMass -= 2 * WBosonWidth;
    } else if (sys()->current().type == Systematics::WMassVar && sys()->current().name.find("up") != std::string::npos) {
        usedWBosonMass += 2 * WBosonWidth;
    }

    // Find the best jet pair
    size_t n{2};
    size_t best_i{};
    size_t best_j{};
    size_t best_k{};
    if (mode == HadronicWEstimation::ClosestMass) {
        double deltaMass{DBL_MAX};
        for (size_t i{}; i < _jet_v.size() - 1; i++) {
            for (size_t j{i + 1}; j < _jet_v.size(); j++) {
                const double mass = (_jet_v[i] + _jet_v[j]).M();
                if (std::abs(usedWBosonMass - mass) < deltaMass) {
                    best_i = i;
                    best_j = j;
                    deltaMass = std::abs(usedWBosonMass - mass);
                }
            }
        }
    } else if (mode == HadronicWEstimation::ClosestSpace) {
        double minDeltaR{DBL_MAX};
        for (size_t i{}; i < _jet_v.size() - 1; i++) {
            for (size_t j{i + 1}; j < _jet_v.size(); j++) {
                const double deltaR = std::abs(DeltaR(_jet_v[i], _jet_v[j]));
                if (deltaR < minDeltaR) {
                    best_i = i;
                    best_j = j;
                    minDeltaR = deltaR;
                }
            }
        }
    } else if (mode == HadronicWEstimation::ClosestCombination) {
        double deltaMass{DBL_MAX};
        constexpr size_t n1{2};
        constexpr size_t n2{2};
        constexpr size_t n3{1};

        // single jets
        size_t count1{};
        for (size_t i{}; i < _jet_v.size(); i++) {
            count1++;
            if (count1 > n1) {
                break;
            }
            if (std::abs(usedWBosonMass - _jet_v[i].M()) < deltaMass) {
                n = 1;
                best_i = i;
                deltaMass = std::abs(usedWBosonMass - _jet_v[i].M());
            }
        }

        // two jets
        if (_jet_v.size() > 1) {
            std::map<double, std::pair<size_t, size_t>> pairs;
            for (size_t i{}; i < _jet_v.size() - 1; i++) {
                for (size_t j{i + 1}; j < _jet_v.size(); j++) {
                    pairs.emplace((_jet_v[i] + _jet_v[j]).Pt(), std::make_pair(i, j));
                }
            }
            size_t count2{};
            for (const auto &pair : std::ranges::reverse_view(pairs)) {
                count2++;
                if (count2 > n2) {
                    break;
                }
                auto [i, j] = pair.second;
                const double mass = (_jet_v[i] + _jet_v[j]).M();
                if (std::abs(usedWBosonMass - mass) < deltaMass) {
                    n = 2;
                    best_i = i;
                    best_j = j;
                    deltaMass = std::abs(usedWBosonMass - mass);
                }
            }
        }
        // three jets
        if (_jet_v.size() > 2) {
            std::map<double, std::tuple<size_t, size_t, size_t>> triplets;
            for (size_t i{}; i < _jet_v.size() - 2; i++) {
                for (size_t j{i + 1}; j < _jet_v.size() - 1; j++) {
                    for (size_t k{j + 1}; k < _jet_v.size(); k++) {
                        triplets.emplace((_jet_v[i] + _jet_v[j] + _jet_v[k]).Pt(), std::make_tuple(i, j, k));
                    }
                }
            }
            size_t count3{};
            for (const auto &triplet : std::ranges::reverse_view(triplets)) {
                count3++;
                if (count3 > n3) {
                    break;
                }
                auto [i, j, k] = triplet.second;
                const double mass = (_jet_v[i] + _jet_v[j] + _jet_v[k]).M();
                if (std::abs(usedWBosonMass - mass) < deltaMass) {
                    n = 3;
                    best_i = i;
                    best_j = j;
                    best_k = k;
                    deltaMass = std::abs(usedWBosonMass - mass);
                }
            }
        }
    } else if (mode == HadronicWEstimation::ThreePtOrderedCandidates) {
        double deltaMass{DBL_MAX};
        constexpr size_t n1{2};

        // single jets
        size_t count1{};
        for (size_t i{}; i < _jet_v.size(); i++) {
            count1++;
            if (count1 > n1) {
                break;
            }
            if (std::abs(usedWBosonMass - _jet_v[i].M()) < deltaMass) {
                n = 1;
                best_i = i;
                deltaMass = std::abs(usedWBosonMass - _jet_v[i].M());
            }
        }

        // sum of leading and subleading jet
        if (_jet_v.size() >= 2) {
            const double mass = (_jet_v[0] + _jet_v[1]).M();
            if (std::abs(usedWBosonMass - mass) < deltaMass) {
                n = 2;
                best_i = 0;
                best_j = 1;
            }
        }
    } else if (mode == HadronicWEstimation::FivePtOrderedCandidates) {
        double deltaMass{DBL_MAX};
        constexpr size_t n1{2};
        constexpr size_t n2{1};
        constexpr size_t n3{1};

        // single jets
        size_t count1{};
        for (size_t i{}; i < _jet_v.size(); i++) {
            count1++;
            if (count1 > n1) {
                break;
            }
            if (std::abs(usedWBosonMass - _jet_v[i].M()) < deltaMass) {
                n = 1;
                best_i = i;
                deltaMass = std::abs(usedWBosonMass - _jet_v[i].M());
            }
        }
        if (_jet_v.size() >= 2) {
            {
                const double mass = (_jet_v[0] + _jet_v[1]).M();
                if (std::abs(usedWBosonMass - mass) < deltaMass) {
                    n = 2;
                    best_i = 0;
                    best_j = 1;
                    deltaMass = std::abs(usedWBosonMass - mass);
                }
            }
            std::map<double, std::pair<size_t, size_t>> pairs;
            for (size_t i{}; i < _jet_v.size() - 1; i++) {
                for (size_t j{i + 1}; j < _jet_v.size(); j++) {
                    pairs.emplace((_jet_v[i] + _jet_v[j]).Pt(), std::make_pair(i, j));
                }
            }
            size_t count2{};
            for (const auto &pair : std::ranges::reverse_view(pairs)) {
                count2++;
                if (count2 > n2) {
                    break;
                }
                auto [i, j] = pair.second;
                const double mass = (_jet_v[i] + _jet_v[j]).M();
                if (std::abs(usedWBosonMass - mass) < deltaMass) {
                    n = 2;
                    best_i = i;
                    best_j = j;
                    deltaMass = std::abs(usedWBosonMass - mass);
                }
            }
        }
        // three jets
        if (_jet_v.size() >= 3) {
            std::map<double, std::tuple<size_t, size_t, size_t>> triplets;
            for (size_t i{}; i < _jet_v.size() - 2; i++) {
                for (size_t j{i + 1}; j < _jet_v.size() - 1; j++) {
                    for (size_t k{j + 1}; k < _jet_v.size(); k++) {
                        triplets.emplace((_jet_v[i] + _jet_v[j] + _jet_v[k]).Pt(), std::make_tuple(i, j, k));
                    }
                }
            }
            size_t count3{};
            for (const auto &triplet : std::ranges::reverse_view(triplets)) {
                count3++;
                if (count3 > n3) {
                    break;
                }
                auto [i, j, k] = triplet.second;
                const double mass = (_jet_v[i] + _jet_v[j] + _jet_v[k]).M();
                if (std::abs(usedWBosonMass - mass) < deltaMass) {
                    n = 3;
                    best_i = i;
                    best_j = j;
                    best_k = k;
                    deltaMass = std::abs(usedWBosonMass - mass);
                }
            }
        }
    }
    // Prepare result
    std::vector<LorentzChargeVector> result;
    if (best_i == 0 && best_j == 0 && best_k == 0 && n > 1) {
        return result;
    }

    // set vectors
    if (n == 1) {
        result.push_back(_jet_v[best_i]);
        result.push_back(_jet_v[best_i]);
    } else if (n == 2) {
        result.push_back(_jet_v[best_i] + _jet_v[best_j]);
        result.push_back(_jet_v[best_i]);
        result.push_back(_jet_v[best_j]);
    } else if (n == 3) {
        result.push_back(_jet_v[best_i] + _jet_v[best_j] + _jet_v[best_k]);
        result.push_back(_jet_v[best_i]);
        result.push_back(_jet_v[best_j]);
        result.push_back(_jet_v[best_k]);
    }
    std::sort(result.begin() + 1, result.end(), LorentzChargeVector::compareByPt);
    return result;
}

int TruthJetReader::truthLabel(size_t index) const
{
    if (t_jet_PartonTruthLabelID == nullptr) {
        return 0;
    }

    return t_jet_PartonTruthLabelID->at(index);
}

int TruthJetReader::flavourLabel(size_t index) const
{
    if (t_jet_HadronConeExclTruthLabelID == nullptr) {
        return 0;
    }

    if (t_jet_HadronConeExclTruthLabelID->at(index) == 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        return 1;                                           // light jet
    }
    if (t_jet_HadronConeExclTruthLabelID->at(index) == 4) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        return 3;                                           // c-jet
    }
    if (t_jet_HadronConeExclTruthLabelID->at(index) == 5) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        return 4;                                           // b-jet
    }
    if (t_jet_HadronConeExclTruthLabelID->at(index) == 15) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        return 2;                                            // tau jet
    }

    return 0;
}

LorentzChargeVector TruthJetReader::createVector(size_t index) const
{
    return {t_jet_pt->at(index) * Units::GeV,
            t_jet_eta->at(index),
            t_jet_phi->at(index),
            t_jet_m->at(index) * Units::GeV,
            0,
            index};
}

void TruthJetReader::setBranches(TChain *chain,
                                 std::vector<TBranch *> *branches)
{
    setBranch(chain, branches, "truthJet_m", &t_jet_m);
    setBranch(chain, branches, "truthJet_pt", &t_jet_pt);
    setBranch(chain, branches, "truthJet_eta", &t_jet_eta);
    setBranch(chain, branches, "truthJet_phi", &t_jet_phi);

    setBranch(chain, branches, "truthJet_PartonTruthLabelID", &t_jet_PartonTruthLabelID);
    setBranch(chain, branches, "truthJet_HadronConeExclTruthLabelID", &t_jet_HadronConeExclTruthLabelID);

    if (chain->FindBranch("HF.truthJet_m") != nullptr) {
        setBranch(chain, branches, "HF.truthJet_m", &t_HF_jet_m);
        setBranch(chain, branches, "HF.truthJet_pt", &t_HF_jet_pt);
        setBranch(chain, branches, "HF.truthJet_eta", &t_HF_jet_eta);
        setBranch(chain, branches, "HF.truthJet_phi", &t_HF_jet_phi);
        setBranch(chain, branches, "HF.truthJet_HadronConeExclTruthLabelID", &t_HF_jet_HadronConeExclTruthLabelID);
        setBranch(chain, branches, "HF.truthJet_HFOriginClassification", &t_HF_jet_HFOriginClassification);
    }
}

void TruthJetReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    setPreselectionBranch(tree, "truthJet_m", &t_jet_m);
    setPreselectionBranch(tree, "truthJet_pt", &t_jet_pt);
    setPreselectionBranch(tree, "truthJet_eta", &t_jet_eta);
    setPreselectionBranch(tree, "truthJet_phi", &t_jet_phi);

    setPreselectionBranch(tree, "truthJet_PartonTruthLabelID", &t_jet_PartonTruthLabelID);
    setPreselectionBranch(tree, "truthJet_HadronConeExclTruthLabelID", &t_jet_HadronConeExclTruthLabelID);
}

} // namespace TNAnalysis
