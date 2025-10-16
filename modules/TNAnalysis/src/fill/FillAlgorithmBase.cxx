#include "fill/FillAlgorithmBase.h"

#include "common/Constants.h"
#include "common/Helpers.h"
#include "common/LorentzChargeVector.h"
#include "common/Quantity.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Systematics.h"
#include "common/histograms/Container.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "fill/EventData.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"
#include "fill/TChainStateTracker.h"
#include "tools/ReweightingManager.h"

#include <TBranch.h>
#include <TChain.h>
#include <TDirectory.h>
#include <TH1.h>
#include <TH2.h>
#include <TH3.h>
#include <TTree.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace TNAnalysis
{

FillAlgorithmBase::FillAlgorithmBase(ConfigManager *config,
                                     SampleInfoManager *sampleInfo,
                                     SystematicsManager *systematics,
                                     std::unique_ptr<TChain> chain)
    : _chainState(std::make_unique<TChainStateTracker>()),
      _chain(std::move(chain)),
      _config(config),
      _sampleInfo(sampleInfo),
      _systematics(systematics)
{
    // Set up a tracker for the chain:
    _chainState->reset();
    _chain->SetNotify(_chainState.get());
    _chain->SetBranchStatus("*", false);

    // Set up cache
    constexpr uint64_t CACHE_SIZE = 50000000;
    _chain->SetCacheSize(CACHE_SIZE);
    _chain->SetCacheLearnEntries(10); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // Set up job size
    const uint64_t N = _chain->GetEntries();
    if (_config->jobConfig()->currentJobNumber() == 0) {
        _minEvent = 0;
        _maxEvent = N;
    } else {
        const uint64_t jobN = _config->jobConfig()->currentJobNumber() * _config->jobConfig()->eventsPerJob();
        _minEvent = (_config->jobConfig()->currentJobNumber() - 1) * _config->jobConfig()->eventsPerJob();
        _maxEvent = std::min(jobN, N);
    }

    setupCutFlow();
}

FillAlgorithmBase::~FillAlgorithmBase() = default;

void FillAlgorithmBase::loadEvent(uint64_t event)
{
    const int64_t localEntry = _chain->LoadTree(static_cast<int64_t>(event));

    // Check if a new file was loaded:
    if ((_chainCurrentTreeIndex != _chain->GetTreeNumber()) || _chainState->internalStateChanged()) {
        // Reset the tracker:
        _chainState->reset();
        // Connect to this new file:
        _chainCurrentTreeIndex = _chain->GetTreeNumber();
        std::cout << "Setting up file #" << (_chainCurrentTreeIndex + 1) << '\n';
        // Setup the branches for current tree
        setupBranches(_chain.get(), &_branches);
    }

    for (TBranch *branch : _branches) {
        branch->GetEntry(localEntry);
    }
}

bool FillAlgorithmBase::validateCharge(const std::vector<LorentzChargeVector> &vec,
                                       const Variation &variation,
                                       const double *weight)
{
    if (vec.empty()) {
        return false;
    }

    if (variation.sign == LeptonSign::AnySign) {
        return true;
    }

    auto size = static_cast<int>(vec.size());
    int positive{};
    int negative{};
    for (const LorentzChargeVector &v : vec) {
        if (v.Charge() > 0) {
            positive++;
        } else {
            negative++;
        }
    }

    const bool allSameSign = size == positive || size == negative;

    bool passed = false;
    if (variation.sign == LeptonSign::AnySignSumOne) {
        passed = std::abs(positive - negative) == 1;
    } else if (size > 2 && variation.sign == LeptonSign::HalfHalfSign) {
        passed = positive == negative;
    } else if (variation.sign == LeptonSign::AllSameOneDifferentSign) {
        passed = (positive == 1 && negative == size - 1)
                 || (negative == 1 && positive == size - 1);
    } else if (variation.sign == LeptonSign::SameSign) {
        passed = allSameSign;
    } else {
        passed = !allSameSign;
    }

    if (passed && weight != nullptr) {
        addToCutFlow("charge", *weight, &variation);
    }

    return passed;
}

bool FillAlgorithmBase::validateLeptonPt(const std::vector<LorentzChargeVector> &lep) const
{
    if (lep.empty()) {
        return true;
    }

    if (_config->globalConfig()->leadingLeptonPairPtMin() <= 0) {
        return true;
    }

    for (size_t i = 0; i < 2 && i < lep.size(); i++) {
        if (lep[i].Pt() < _config->globalConfig()->leadingLeptonPairPtMin()) {
            return false;
        }
    }

    return true;
}

LorentzChargeVector FillAlgorithmBase::transverseVector(const std::vector<LorentzChargeVector> &components,
                                                        const LorentzChargeVector *met)
{
    LorentzChargeVector transverse(*met);
    for (const LorentzChargeVector &v : components) {
        transverse += LorentzChargeVector(v.Pt(), 0, v.Phi(), v.M(), 0);
    }
    return transverse;
}

double FillAlgorithmBase::calculateHt(const std::vector<LorentzChargeVector> &lep,
                                      const std::vector<LorentzChargeVector> &jet)
{
    double sum{};
    for (const LorentzChargeVector &l : lep) {
        sum += l.Pt();
    }
    for (const LorentzChargeVector &j : jet) {
        sum += j.Pt();
    }
    return sum;
}

std::vector<LorentzChargeVector> FillAlgorithmBase::getJetsOutsideWbWb(const std::vector<LorentzChargeVector> &bjets,
                                                                       const std::vector<LorentzChargeVector> &lightJets,
                                                                       const std::vector<LorentzChargeVector> &hadronicW)
{
    std::vector<LorentzChargeVector> jetsOutsideWbWb;

    // we want to get the vector of jets that could be outside the WbWb
    // this means we want to consider all of the light jets and then the every bjet past the leading and subleading
    if (bjets.size() > 2) {
        for (std::size_t i = 2; i < bjets.size(); i++) {
            jetsOutsideWbWb.push_back(bjets[i]);
        }
    }

    // now we compare the set of light jets to the set of jets reconstructed in the hadronic w
    for (const LorentzChargeVector &lightJet : lightJets) {
        bool isJetInW = false;
        for (std::size_t i = 1; i < hadronicW.size(); i++) {
            if (lightJet == hadronicW[i]) {
                isJetInW = true;
                break;
            }
        }

        if (!isJetInW) {
            jetsOutsideWbWb.push_back(lightJet);
        }
    }

    std::ranges::sort(jetsOutsideWbWb, LorentzChargeVector::compareByPt);

    return jetsOutsideWbWb;
}

void FillAlgorithmBase::fillValue(const Variation &variation,
                                  Quantity::Type quantity,
                                  double value,
                                  double weight,
                                  const std::string &suffix)
{
    TH1 *hist = _histograms.get(variation.name, quantity, suffix);
    if (hist == nullptr) {
        return;
    }

    hist->Fill(value, weight);
}

void FillAlgorithmBase::fillValueNegative(const Variation &variation,
                                          Quantity::Type quantity,
                                          double value,
                                          double weight,
                                          const std::string &suffix)
{
    TH1 *hist = _histograms.get(variation.name, quantity, suffix);
    if (hist == nullptr) {
        return;
    }

    if (value < 0) {
        hist->Fill(std::max(value, static_cast<double>(hist->GetBinCenter(1))), weight);
    } else {
        hist->Fill(std::min(value, static_cast<double>(hist->GetBinCenter(hist->GetNbinsX()))), weight);
    }
}

void FillAlgorithmBase::fillValue(const Variation &variation,
                                  Quantity::Type quantityX,
                                  Quantity::Type quantityY,
                                  double valueX,
                                  double valueY,
                                  double weight,
                                  const std::string &suffix)
{
    TH2 *hist = _histograms.get(variation.name, quantityX, quantityY, suffix);
    if (hist == nullptr) {
        return;
    }

    hist->Fill(valueX, valueY, weight);
}

void FillAlgorithmBase::fillValue(const Variation &variation,
                                  Quantity::Type quantityX,
                                  Quantity::Type quantityY,
                                  Quantity::Type quantityZ,
                                  double valueX,
                                  double valueY,
                                  double valueZ,
                                  double weight,
                                  const std::string &suffix)
{
    TH3 *hist = _histograms.get(variation.name, quantityX, quantityY, quantityZ, suffix);
    if (hist == nullptr) {
        return;
    }

    hist->Fill(valueX, valueY, valueZ, weight);
}

void FillAlgorithmBase::fillQuantities(const Variation &variation,
                                       const EventData *event,
                                       double weight,
                                       double truthWeight,
                                       const std::string &suffix)
{
    // for now all histograms have reco weight when running on reco trees
    (void)truthWeight;

    const Histograms::H1DQuantityMap *histograms1D = _histograms.get1D(variation.name, suffix);
    if (histograms1D != nullptr) {
        for (const auto &[quantity, data] : *histograms1D) {
            bool valid = true;
            const double value = getQuantityValue(quantity, event, &valid);
            TH1 *hist = data.second.get();

            if (valid) {
                if (quantity == Quantity::MCEventWeight) {
                    hist->Fill(value, 1);
                } else {
                    double processedWeight = weight;
                    if (sys()->current().type == Systematics::StressTest && reweightingManager() != nullptr) {
                        const Quantity::Type quantityTruth = Quantity::toTruth(quantity);
                        const double valueReweighting = getQuantityValue(quantityTruth, event, &valid);
                        if (valid) {
                            processedWeight *= reweightingManager()->getWeight(quantityTruth, sys()->current().category, valueReweighting);
                        }
                    }
                    hist->Fill(value, processedWeight);
                }
            } else {
                // handle special cases
                if (quantity == Quantity::PtLep) {
                    for (const LorentzChargeVector &lep : event->leptons()) {
                        hist->Fill(lep.Pt(), weight);
                    }
                }
            }
        }
    }

    const Histograms::H2DQuantityMap *histograms2D = _histograms.get2D(variation.name, suffix);
    if (histograms2D != nullptr) {
        for (const auto &[quantityX, map] : *histograms2D) {
            for (const auto &[quantityY, data] : map) {
                bool validX = true;
                bool validY = true;
                const double valueX = getQuantityValue(quantityX, event, &validX);
                const double valueY = getQuantityValue(quantityY, event, &validY);
                TH2 *hist = data.second.get();

                if (validX && validY) {
                    hist->Fill(valueX, valueY, weight);
                }
            }
        }
    }
}

void FillAlgorithmBase::setupCutFlow()
{
    for (const Variation &v : config()->jobConfig()->variations()) {
        _variationsCutFlow.emplace(&v, std::make_unique<VariationCutFlow>());
        _variationsCutFlowCutout.emplace(&v, std::make_unique<VariationCutFlow>());
    }
}

void FillAlgorithmBase::addToCutFlow(const std::string &name,
                                     double weight,
                                     const Variation *variation,
                                     bool cutout)
{
    std::unordered_map<const Variation *, std::unique_ptr<VariationCutFlow>> &cutFlow
        = cutout ? _variationsCutFlowCutout : _variationsCutFlow;

    if (variation != nullptr) {
        addToCutFlow(cutFlow.at(variation).get(), name, weight);
    } else {
        for (const auto &[_, cf] : cutFlow) {
            addToCutFlow(cf.get(), name, weight);
        }
    }
}

void FillAlgorithmBase::addToCutFlow(VariationCutFlow *cf,
                                     const std::string &name,
                                     double weight)
{
    if (!contains(cf->list, name)) {
        cf->list.push_back(name);
        cf->unit[name] = 0;
        cf->weighted[name] = 0;
    }

    if (weight == 0) {
        return;
    }

    cf->unit[name] += 1;
    cf->weighted[name] += weight;
}

void FillAlgorithmBase::postprocessInclusive()
{
    if (_preselection) {
        return;
    }

    // Histogram
    for (const Variation &inclusive : config()->jobConfig()->variations()) {
        if (!inclusive.isInclusive()) {
            continue;
        }

        for (const Variation &channel : config()->jobConfig()->variations()) {
            if (channel.isInclusive()) {
                continue;
            }

            if (channel.sign != inclusive.sign
                || channel.id != inclusive.id) {
                continue;
            }

            auto it1 = _histograms._data1D.find(inclusive.name);
            if (it1 != _histograms._data1D.end()) {
                for (const auto &[suffix, _] : it1->second) {
                    const Histograms::H1DQuantityMap *inclusiveMap = _histograms.get1D(inclusive.name, suffix);
                    const Histograms::H1DQuantityMap *channelMap = _histograms.get1D(channel.name, suffix);
                    auto it1_inclusive = inclusiveMap->begin();
                    auto it1_channel = channelMap->begin();
                    for (; it1_inclusive != inclusiveMap->end() && it1_channel != channelMap->end(); ++it1_inclusive, ++it1_channel) {
                        it1_inclusive->second.second->Add(it1_channel->second.second.get());
                    }
                }
            }

            auto it2 = _histograms._data2D.find(inclusive.name);
            if (it2 != _histograms._data2D.end()) {
                for (const auto &[suffix, _] : it2->second) {
                    const Histograms::H2DQuantityMap *inclusiveMapX = _histograms.get2D(inclusive.name, suffix);
                    const Histograms::H2DQuantityMap *channelMapX = _histograms.get2D(channel.name, suffix);
                    auto it2_inclusiveX = inclusiveMapX->begin();
                    auto it2_channelX = channelMapX->begin();
                    for (; it2_inclusiveX != inclusiveMapX->end() && it2_channelX != channelMapX->end(); ++it2_inclusiveX, ++it2_channelX) {
                        const std::unordered_map<Quantity::Type, const Histograms::H2DData> *inclusiveMapY = &it2_inclusiveX->second;
                        const std::unordered_map<Quantity::Type, const Histograms::H2DData> *channelMapY = &it2_channelX->second;
                        auto it2_inclusiveY = inclusiveMapY->begin();
                        auto it2_channelY = channelMapY->begin();
                        for (; it2_inclusiveY != inclusiveMapY->end() && it2_channelY != channelMapY->end(); ++it2_inclusiveY, ++it2_channelY) {
                            it2_inclusiveY->second.second->Add(it2_channelY->second.second.get());
                        }
                    }
                }
            }
        }
    }

    // Cutflow
    postprocessInclusiveCutFlow(_variationsCutFlow);
    postprocessInclusiveCutFlow(_variationsCutFlowCutout);
}

void FillAlgorithmBase::postprocessInclusiveCutFlow(const std::unordered_map<const Variation *, std::unique_ptr<VariationCutFlow>> &cutFlow)
{
    for (const Variation &inclusive : config()->jobConfig()->variations()) {
        if (!inclusive.isInclusive()) {
            continue;
        }

        VariationCutFlow *cf = cutFlow.at(&inclusive).get();

        std::string last;
        for (const std::string &n : cf->list) {
            if (cf->unit[n] > 0) {
                last = n;
                continue;
            }

            break;
        }

        for (const Variation &channel : config()->jobConfig()->variations()) {
            if (channel.isInclusive()) {
                continue;
            }

            if (channel.sign != inclusive.sign
                || channel.id != inclusive.id) {
                continue;
            }

            VariationCutFlow *cfAdd = cutFlow.at(&channel).get();

            bool modify = false;
            for (const std::string &n : cfAdd->list) {
                if (n == last) {
                    modify = true;
                    continue;
                }

                if (!modify) {
                    continue;
                }

                if (!contains(cf->list, n)) {
                    cf->list.push_back(n);
                    cf->unit[n] = 0;
                    cf->weighted[n] = 0;
                }

                cf->unit[n] += cfAdd->unit[n];
                cf->weighted[n] += cfAdd->weighted[n];
            }
        }
    }
}

void FillAlgorithmBase::writeCutFlow(TDirectory *out)
{
    TDirectory *folder = out->mkdir("cutflow");
    folder->cd();

    writeCutFlow(_variationsCutFlow);
    writeCutFlow(_variationsCutFlowCutout);
}

void FillAlgorithmBase::writeCutFlow(const std::unordered_map<const Variation *, std::unique_ptr<VariationCutFlow>> &cutFlow)
{
    const bool isCutout = &cutFlow == &_variationsCutFlowCutout;
    for (const Variation &v : config()->jobConfig()->variations()) {
        if (cutFlow.at(&v)->list.empty()) {
            continue;
        }

        const std::unique_ptr<VariationCutFlow> &cf = cutFlow.at(&v);

        std::string name;
        if (!v.name.empty()) {
            name = v.name + "_";
        }

        auto cutFlow = std::make_unique<TH1D>((name + (isCutout ? "cutflow_fill_cutout" : "cutflow_fill")).c_str(), "Fill cut flow", cf->list.size(), 0, cf->list.size());
        auto cutFlowWeighted = std::make_unique<TH1D>((name + (isCutout ? "cutflow_fill_cutout_weighted" : "cutflow_fill_weighted")).c_str(), "Fill cut flow (weighted)", cf->list.size(), 0, cf->list.size());
        for (size_t i = 0; i < cf->list.size(); i++) {
            const auto bin = static_cast<int>(i + 1);
            cutFlow->GetXaxis()->SetBinLabel(bin, cf->list[i].c_str());
            cutFlowWeighted->GetXaxis()->SetBinLabel(bin, cf->list[i].c_str());
            cutFlow->SetBinContent(bin, cf->unit[cf->list[i]]);
            cutFlowWeighted->SetBinContent(bin, cf->weighted[cf->list[i]]);
        }
        cutFlow->Write();
        cutFlowWeighted->Write();

        constexpr double cutflowMaximum = 1.04;
        std::unique_ptr<TH1> cutFlowNormalized(dynamic_cast<TH1 *>(cutFlow->Clone((name + (isCutout ? "cutflow_fill_cutout_normalized" : "cutflow_fill_normalized")).c_str())));
        std::unique_ptr<TH1> cutFlowWeightedNormalized(dynamic_cast<TH1 *>(cutFlowWeighted->Clone((name + (isCutout ? "cutflow_fill_cutout_weighted_normalized" : "cutflow_fill_weighted_normalized")).c_str())));
        cutFlowNormalized->Scale(1.0 / cf->unit[cf->list[0]]);
        cutFlowWeightedNormalized->Scale(1.0 / cf->weighted[cf->list[0]]);
        cutFlowNormalized->SetMinimum(0);
        cutFlowNormalized->SetMaximum(cutflowMaximum);
        cutFlowWeightedNormalized->SetMinimum(0);
        cutFlowWeightedNormalized->SetMaximum(cutflowMaximum);
        cutFlowNormalized->Write();
        cutFlowWeightedNormalized->Write();
    }
}

void FillAlgorithmBase::writeHistograms(TDirectory *out)
{
    TDirectory *histFolder = out->mkdir("hist");
    histFolder->cd();

    for (TH1 *hist : _histograms.get1DPtr()) {
        hist->Write();
    }
    for (TH2 *hist : _histograms.get2DPtr()) {
        hist->Write();
    }
    for (TH3 *hist : _histograms.get3DPtr()) {
        hist->Write();
    }
}

TTree *FillAlgorithmBase::outputTree(const Variation &variation)
{
    auto result = _outputTrees.find(&variation);
    if (result != _outputTrees.end()) {
        return result->second.get();
    }

    return nullptr;
}

void FillAlgorithmBase::setupOutputTrees()
{
    if (config()->jobConfig()->variations().size() > 1) {
        for (const Variation &variation : config()->jobConfig()->variations()) {
            _outputTrees.emplace(&variation, std::make_unique<TTree>(variation.id.c_str(), variation.label.c_str()));
        }
    } else {
        _outputTrees.emplace(&config()->jobConfig()->variations().back(), std::make_unique<TTree>("physics", "physics"));
    }
}

void FillAlgorithmBase::printSummary(uint64_t i) const
{
    if (i > 1 && i % PRINT_SUMMARY == 1) {
        std::cout << "Done events: " << i - _minEvent - 1 << '\n';
    }
}

} // namespace TNAnalysis
