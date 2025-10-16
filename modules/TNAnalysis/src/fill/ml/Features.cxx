#include "fill/ml/Features.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"

#include <cstddef>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>

namespace TNAnalysis
{

Features::Features(const ElectronReader *electrons,
                   const MuonReader *muons,
                   const METReader *met,
                   const JetReader *jets)
    : _electrons(electrons), _muons(muons), _met(met), _jets(jets)
{
    _featureMap = {
        {"el_pt", Feature::el_pt},
        {"el_abs_caloCluster_eta", Feature::el_abs_caloCluster_eta},
        {"met", Feature::met},
        {"N_jets", Feature::N_jets},
    };
}

float Features::getFeature(const std::string &featureName, const std::size_t &idx) const
{
    const Feature feature = _featureMap.at(featureName);

    switch (feature) {
    case Feature::el_pt:
        return static_cast<float>(_electrons->pt(idx));
    case Feature::el_abs_caloCluster_eta:
        return std::abs(static_cast<float>(_electrons->caloClusterEta(idx)));
    case Feature::met:
        return static_cast<float>(_met->vector().Pt());
    case Feature::N_jets:
        return static_cast<float>(_jets->selectedJets().size());
    default:
        throw std::runtime_error("Feature not supported!");
    }
}

std::vector<float> Features::getFeaturesVector(const std::vector<std::string> &columnNames, const std::size_t &idx)
{
    std::vector<float> featuresVector;
    featuresVector.reserve(columnNames.size());

    for (const std::string &featureName : columnNames) {
        featuresVector.push_back(getFeature(featureName, idx));
    }

    return featuresVector;
}

} // namespace TNAnalysis
