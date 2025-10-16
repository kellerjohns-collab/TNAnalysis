#include "fill/readers/PreselectionReader.h"

#include "common/LorentzChargeVector.h"
#include "common/Quantity.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "config/ConfigManager.h"
#include "config/JobConfig.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"

#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace TNAnalysis
{

bool PreselectionReader::setQuantityValue(TTree *tree,
                                          Quantity::Type quantity,
                                          float value)
{
    if (config()->jobConfig()->quantitiesML().empty()) {
        return false;
    }

    std::unordered_map<Quantity::Type, float> &map = t_branches.at(tree);
    if (map.count(quantity) == 1) {
        map.at(quantity) = value;
        return true;
    }

    return false;
}

void PreselectionReader::setRunNumber(TTree *tree,
                                      uint32_t value)
{
    t_runNumber.at(tree) = value;
}

void PreselectionReader::setEventNumber(TTree *tree,
                                        uint64_t value)
{
    t_eventNumber.at(tree) = value;
}

void PreselectionReader::setEventWeight(TTree *tree,
                                        float value)
{
    t_eventWeight.at(tree) = value;
}

LorentzChargeVector PreselectionReader::createVector(size_t /* index */) const
{
    return {0, 0, 0, 0, 0};
}

void PreselectionReader::setBranches(TChain * /* chain */,
                                     std::vector<TBranch *> * /* branches */)
{
}

void PreselectionReader::setPreselectionBranches(TTree *tree)
{
    if (config()->jobConfig()->quantitiesML().empty()) {
        return;
    }

    enablePreselection();

    // Add tree
    auto [treeIt, treeInserted] = t_branches.emplace(tree, std::unordered_map<Quantity::Type, float>());
    if (!treeInserted) {
        throw RuntimeError(tree->GetName(), InternalError::UndefinedBehaviour);
    }
    std::unordered_map<Quantity::Type, float> &map = treeIt->second;

    // Event info
    auto [runNumberIt, runNumberInserted] = t_runNumber.emplace(tree, 0UL);
    if (!runNumberInserted) {
        throw RuntimeError(tree->GetName(), InternalError::UndefinedBehaviour);
    }
    setPreselectionBranch(tree, Quantity::name(Quantity::Run), &(runNumberIt->second));

    auto [eventNumberIt, eventNumberInserted] = t_eventNumber.emplace(tree, 0ULL);
    if (!eventNumberInserted) {
        throw RuntimeError(tree->GetName(), InternalError::UndefinedBehaviour);
    }
    setPreselectionBranch(tree, Quantity::name(Quantity::Event), &(eventNumberIt->second));

    auto [eventWeightIt, eventWeightInserted] = t_eventWeight.emplace(tree, 0.F);
    if (!eventWeightInserted) {
        throw RuntimeError(tree->GetName(), InternalError::UndefinedBehaviour);
    }
    setPreselectionBranch(tree, Quantity::name(Quantity::EventWeight), &(eventWeightIt->second));

    // Other variables
    for (const Quantity::Type q : config()->jobConfig()->quantitiesML()) {
        if (!sampleInfo()->isMC() && Quantity::isTruth(q)) {
            continue;
        }

        if (sampleInfo()->isTruth() && !Quantity::isTruth(q)) {
            continue;
        }

        auto [it, inserted] = map.emplace(q, 0);
        if (!inserted) {
            throw RuntimeError(Quantity::name(q), InternalError::UndefinedBehaviour);
        }
        setPreselectionBranch(tree, Quantity::name(q), &(it->second));
    }
}

} // namespace TNAnalysis
