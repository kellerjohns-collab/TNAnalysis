#include "fill/readers/JetReader.h"
#include "fill/readers/BaseReader.h"

#include "common/Constants.h"
#include "common/LorentzChargeVector.h"
#include "common/Units.h"
#include "common/enums/Config.h"
#include "common/enums/Systematics.h"
#include "common/enums/WorkingPoints.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "fill/FillAlgorithmBase.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <map>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

#ifdef WITH_FASTJET
#include "tools/ReclusteredHadronicMass.h"
#endif

#include <Math/GenVector/PtEtaPhiE4D.h>
#include <Math/GenVector/VectorUtil.h>

#include <tuple>

namespace
{
constexpr double fb = 0.3;
constexpr double ftau = 0.05;
constexpr double DcTight = 3.958;
constexpr double DcMedium = 2.09;
constexpr double DcLoose = 0.503;
constexpr int maxBQuantileForCTagging = 4;
constexpr int minCQuantileForCTagging = 2;
} // namespace

namespace TNAnalysis
{

JetReader::JetReader(ConfigManager *config,
                     SampleInfoManager *sampleInfo,
                     SystematicsManager *systematics)
    : BaseReader(config, sampleInfo, systematics),
      t_jet_charm_quantile(new std::vector<uint8_t>()) {}

JetReader::~JetReader()
{
    delete t_jet_charm_quantile;
}

uint8_t JetReader::computeCharmQuantile(size_t i) const
{
    const double Dc = std::log(t_jet_ftag_pc->at(i) / (fb * t_jet_ftag_pb->at(i) + ftau * t_jet_ftag_ptau->at(i) + (1 - fb - ftau) * t_jet_ftag_pu->at(i)));

    if (Dc > DcTight) { // tight WP
        return 4;
    }
    if (Dc > DcMedium) { // medium WP
        return 3;
    }
    if (Dc > DcLoose) { // loose WP
        return 2;
    }
    return 1;
}

bool JetReader::groupAndProcess(double *weight)
{
    _jet_passed.clear();
    _jet_light.clear();
    _jet_btagged.clear();
    _jet_ctagged.clear();
    _jet_v.clear();
    _bjet_v.clear();
    _cjet_v.clear();

    t_jet_charm_quantile->clear();

    for (size_t i = 0; i < t_jet_pt->size(); i++) {

        if (config()->globalConfig()->enableCJets()) {
            // store a default charm quantile for all jets
            t_jet_charm_quantile->push_back(0);
        }

        if (!t_jet_selected->at(i)) {
            continue;
        }

        if (t_jet_pt->at(i) * Units::GeV < config()->globalConfig()->jetPtMin()
            || std::abs(t_jet_eta->at(i)) >= config()->globalConfig()->jetEtaMax()) {
            continue;
        }

        _jet_passed.push_back(i);

        // compute charm quantile for passing jets if enabled
        if (config()->globalConfig()->enableCJets()) {
            t_jet_charm_quantile->back() = computeCharmQuantile(i);
        }

        // Collect b- and c-tagged jets
        if (config()->globalConfig()->enableBJets() && ((_continuous > 0 && t_jet_ftag_quantile->at(i) >= _continuous) || (t_jet_isBJet != nullptr && t_jet_isBJet->at(i)))) {
            _jet_btagged.push_back(i);
        } else if (config()->globalConfig()->enableCJets() && t_jet_ftag_quantile->at(i) < maxBQuantileForCTagging && t_jet_charm_quantile->at(i) >= minCQuantileForCTagging) {
            _jet_ctagged.push_back(i);
        } else {
            _jet_light.push_back(i);
        }
    }

    if (weight != nullptr && sampleInfo()->isMC() && !sampleInfo()->isLite()) {
        (*weight) *= t_JvtEff_SF;
        (*weight) *= t_FTagEff_SF;
        if (config()->globalConfig()->enableFJVT()) {
            (*weight) *= t_FJvtEff_SF;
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

    // Find higgs candidates
    findHiggsJets();

    return true;
}

std::vector<LorentzChargeVector> JetReader::findHadronicW(HadronicWEstimation::Mode mode) const
{
    constexpr bool debug{false};
    using ROOT::Math::VectorUtil::DeltaR;

    // Check if enabled
    if (mode == HadronicWEstimation::Disabled) {
        return {};
    }

    // Check if light jets vector is empty
    if (_jet_light.empty()) {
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

    // Truth pairs
    std::vector<std::tuple<size_t, size_t, std::string>> truePairs;

    // Truth check
    if (debug) {
        if (_jet_light.size() > 1) {
            std::cout << '\n';
            if (sampleInfo()->isMC() && t_jet_PartonTruthLabelID != nullptr) {
                std::cout << "Truth labels of light jets:";
                for (const size_t j : _jet_light) {
                    std::cout << " " << t_jet_PartonTruthLabelID->at(j);
                }
                std::cout << '\n';

                for (size_t i{}; i < _jet_light.size() - 1; i++) {
                    for (size_t j{i + 1}; j < _jet_light.size(); j++) {
                        const int t1 = t_jet_PartonTruthLabelID->at(_jet_light[i]);
                        const int t2 = t_jet_PartonTruthLabelID->at(_jet_light[j]);
                        if ((t1 == 1 && t2 == 2) || (t1 == 2 && t2 == 1)) { // ud
                            truePairs.emplace_back(i, j, "ud");
                            std::cout << '\t'
                                      << "ud " << i << " " << j << '\n';
                        } else if ((t1 == 3 && t2 == 4) || (t1 == 4 && t2 == 3)) { // cs
                            truePairs.emplace_back(i, j, "cs");
                            std::cout << '\t'
                                      << "cs " << i << " " << j << '\n';
                        } else if ((t1 == 3 && t2 == 2) || (t1 == 2 && t2 == 3)) { // us
                            truePairs.emplace_back(i, j, "us");
                            std::cout << '\t'
                                      << "us " << i << " " << j << '\n';
                        } else if ((t1 == 1 && t2 == 4) || (t1 == 4 && t2 == 1)) { // cd
                            truePairs.emplace_back(i, j, "cd");
                            std::cout << '\t'
                                      << "cd " << i << " " << j << '\n';
                        }
                    }
                }
                if (truePairs.empty()) {
                    std::cout << "No true pair found!\n";
                }
            }
        }
    }

// Reclustering
#ifdef WITH_FASTJET
    if (mode == HadronicWEstimation::Reclustered) {
        const ReclusteredHadronicMass reclustering;
        std::tuple<double, LorentzChargeVector, std::vector<size_t>, double> candidateInfo
            = reclustering.applyReclustering(_jet_v, usedWBosonMass);

        // Prepare result
        std::vector<LorentzChargeVector> result;
        if (std::get<0>(candidateInfo) == 0) { // R
            return result;
        }

        // set vectors
        const LorentzChargeVector &candidate = std::get<1>(candidateInfo);
        result.push_back(candidate);
        for (const size_t i : std::get<2>(candidateInfo)) { // constituents
            result.push_back(_jet_v[i]);
        }

        // extra (unused) info
        // double R = std::get<0>(candidateInfo);
        // double maxDR = std::get<3>(candidateInfo);

        return result;
    }
#endif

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

            // two jet combinations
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
        // select hardest 3-jet pair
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

    // check for success
    /*
    size_t i = best_i > best_j ? best_i : best_j;
    size_t j = best_i > best_j ? best_j : best_i;
    for (const std::tuple<size_t, size_t, std::string> &truePair : truePairs) {
        if (i == std::get<0>(truePair) && j == std::get<1>(truePair)) {
            if (debug) {
                std::cout << "Found matching true pair of type '" << std::get<2>(truePair) << "'\n";
            }
            break;
        }
    }
    */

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

void JetReader::findHiggsJets()
{
    _jet_higgs.clear();
    _jet_higgs_v.clear();

    if (config()->jobConfig()->higgsEstimationMode() == HiggsEstimation::Disabled) {
        return;
    }

    if (config()->jobConfig()->higgsEstimationMode() == HiggsEstimation::TightestCharmJet) {
        for (const size_t i : _jet_passed) {
            if (t_jet_ftag_quantile->at(i) < maxBQuantileForCTagging) {
                _jet_higgs.push_back(i);
            }
        }

        if (_jet_higgs.size() >= 2) {
            // sort by charm quantile and pt
            std::ranges::sort(_jet_higgs, [this](size_t a, size_t b) {
                if (t_jet_charm_quantile->at(a) != t_jet_charm_quantile->at(b)) {
                    return t_jet_charm_quantile->at(a) > t_jet_charm_quantile->at(b);
                }
                return t_jet_pt->at(a) > t_jet_pt->at(b);
            });

            // first two candidates after sorting are the Higgs candidate jets, remove the rest
            _jet_higgs.erase(_jet_higgs.begin() + 2, _jet_higgs.end());

            // build Higgs candidate jets
            for (const size_t j : _jet_higgs) {
                _jet_higgs_v.push_back(createVector(j));
            }
        } else {
            // not enough candidates
            _jet_higgs.clear();
        }
    }
}

int JetReader::truthLabel(size_t index) const
{
    if (t_jet_PartonTruthLabelID == nullptr) {
        return 0;
    }

    return t_jet_PartonTruthLabelID->at(index);
}

int JetReader::flavourLabel(size_t index) const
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

//jk adding this
std::vector<double>* JetReader::tagScores(size_t index) const
{

  if(t_jet_ftag_pb == nullptr) return nullptr;
  if(t_jet_ftag_pb->size() < index) return nullptr;

  std::vector<double>* jkvec = new std::vector<double>();
  jkvec->push_back(t_jet_ftag_pb->at(index));
  jkvec->push_back(t_jet_ftag_pc->at(index));
  jkvec->push_back(t_jet_ftag_pu->at(index));
  jkvec->push_back(t_jet_ftag_ptau->at(index));

  return jkvec;
  
}

bool JetReader::truthWCandidate(size_t i,
                                size_t j) const
{
    if (t_jet_PartonTruthLabelID == nullptr) {
        return false;
    }

    if (j == SIZE_MAX) {
        const int t1 = t_jet_PartonTruthLabelID->at(i);
        return t1 == 1 || t1 == 2 || t1 == 3 || t1 == 4;
    }

    const int t1 = t_jet_PartonTruthLabelID->at(i);
    const int t2 = t_jet_PartonTruthLabelID->at(j);
    if ((t1 == 1 && t2 == 2) || (t1 == 2 && t2 == 1)) { // ud
        return true;
    }
    if ((t1 == 3 && t2 == 4) || (t1 == 4 && t2 == 3)) { // cs
        return true;
    }
    if ((t1 == 3 && t2 == 2) || (t1 == 2 && t2 == 3)) { // us
        return true;
    }
    if ((t1 == 1 && t2 == 4) || (t1 == 4 && t2 == 1)) { // cd
        return true;
    }
    return false;
}

LorentzChargeVector JetReader::createVector(size_t index) const
{
    float m{};

    if (isLegacy()) {
        m = t_jet_m->at(index) * Units::GeV;
    } else {
        const ROOT::Math::PtEtaPhiE4D p(t_jet_pt->at(index), t_jet_eta->at(index), t_jet_phi->at(index), t_jet_e->at(index));
        m = p.M() * Units::GeV;
    }

    return {t_jet_pt->at(index) * Units::GeV,
            t_jet_eta->at(index),
            t_jet_phi->at(index),
            m,
            0,
            index};
}

std::string JetReader::selectionSuffix()
{
    switch (config()->globalConfig()->ORSelection()) {
    case ORSelection::NoTaus:
        return "";
    case ORSelection::Taus:
        return "_taus";
    case ORSelection::BaselineTaus:
        return "_taus_anti";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

void JetReader::setBranches(TChain *chain,
                            std::vector<TBranch *> *branches)
{
    const std::string wp = FlavourTagging::string(config()->globalConfig()->flavourTagging(), config()->globalConfig()->flavourTaggingEff());

    if (isLegacy()) {
        if (chain->FindBranch("jet_m") != nullptr) {
            setBranch(chain, branches, "jet_m", &t_jet_m);
        } else {
            setBranch(chain, branches, sys()->branchName("jet_m", Systematics::JetPt, sampleInfo()->isLite()), &t_jet_m);
        }
    } else {
        if (chain->FindBranch("jet_e") != nullptr) {
            setBranch(chain, branches, "jet_e", &t_jet_e);
        } else {
            setBranch(chain, branches, sys()->branchName("jet_e", Systematics::JetPt, sampleInfo()->isLite()), &t_jet_e);
        }
    }

    setBranch(chain, branches, sys()->branchName("jet_pt", Systematics::JetPt, sampleInfo()->isLite()), &t_jet_pt);
    setBranch(chain, branches, "jet_eta", &t_jet_eta);
    setBranch(chain, branches, "jet_phi", &t_jet_phi);

    setBranch(chain, branches, sys()->branchName("jet_selected" + selectionSuffix(), Systematics::JetSelected, sampleInfo()->isLite()), &t_jet_selected);

    if (sampleInfo()->isLite()) {
        setBranch(chain, branches, "jet_isBJet", &t_jet_isBJet);
    } else {
        if (config()->globalConfig()->flavourTagging() == FlavourTagging::GN2v01) {
            _continuous = FlavourTagging::quantileBin(config()->globalConfig()->flavourTagging(), config()->globalConfig()->flavourTaggingEff());
            setBranch(chain, branches, "jet_FTag_" + wp + "_quantile", &t_jet_ftag_quantile);
        } else {
            setBranch(chain, branches, "jet_FTag_" + wp, &t_jet_isBJet);
        }
    }

    if (config()->globalConfig()->enableCJets() && !sampleInfo()->isLite()) {
        setBranch(chain, branches, "jet_FTag_" + wp + "_pb", &t_jet_ftag_pb);
        setBranch(chain, branches, "jet_FTag_" + wp + "_pc", &t_jet_ftag_pc);
        setBranch(chain, branches, "jet_FTag_" + wp + "_pu", &t_jet_ftag_pu);
        setBranch(chain, branches, "jet_FTag_" + wp + "_ptau", &t_jet_ftag_ptau);
    }

    if (sampleInfo()->isMC()) {
        if (chain->FindBranch("jet_PartonTruthLabelID") != nullptr) {
            setBranch(chain, branches, "jet_PartonTruthLabelID", &t_jet_PartonTruthLabelID);
        }

        if (chain->FindBranch("jet_HadronConeExclTruthLabelID") != nullptr) {
            setBranch(chain, branches, "jet_HadronConeExclTruthLabelID", &t_jet_HadronConeExclTruthLabelID);
        }
    }

    if (!sampleInfo()->isLite() && sampleInfo()->isMC()) {
        setBranch(chain, branches, sys()->branchName(isLegacy() ? "JVTEfficiency" : "weight_effSF_JVT", Systematics::JetEffJVT), &t_JvtEff_SF);
        setBranch(chain, branches, sys()->branchName((isLegacy() ? "FTagEfficiency_" : "weight_effSF_FTag_") + wp + selectionSuffix(), Systematics::JetEffBTagging), &t_FTagEff_SF);
        if (config()->globalConfig()->enableFJVT()) {
            setBranch(chain, branches, sys()->branchName("fJVTEfficiency", Systematics::JetEffFJVT), &t_FJvtEff_SF);
        }
    }
}

void JetReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    if (isLegacy()) {
        setPreselectionBranch(tree, "jet_m", &t_jet_m);
    } else {
        // TODO(anyone): possibly also save jet_m
        setPreselectionBranch(tree, "jet_e", &t_jet_e);
    }
    setPreselectionBranch(tree, "jet_selected", &t_jet_selected);
    setPreselectionBranch(tree, "jet_pt", &t_jet_pt);
    setPreselectionBranch(tree, "jet_eta", &t_jet_eta);
    setPreselectionBranch(tree, "jet_phi", &t_jet_phi);

    if (config()->globalConfig()->flavourTagging() == FlavourTagging::GN2v01) {
        if (config()->globalConfig()->enableBJets()) {
            setPreselectionBranch(tree, "jet_ftag_quantile", &t_jet_ftag_quantile);
        }
        if (config()->globalConfig()->enableCJets()) {
            setPreselectionBranch(tree, "jet_charm_quantile", &t_jet_charm_quantile);
        }
    } else if (config()->globalConfig()->enableBJets()) {
        setPreselectionBranch(tree, "jet_isBJet", &t_jet_isBJet);
    }

    setPreselectionBranch(tree, "jet_PartonTruthLabelID", &t_jet_PartonTruthLabelID);
    setPreselectionBranch(tree, "jet_HadronConeExclTruthLabelID", &t_jet_HadronConeExclTruthLabelID);
}

} // namespace TNAnalysis
