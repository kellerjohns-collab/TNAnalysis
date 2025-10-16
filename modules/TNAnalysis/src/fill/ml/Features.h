#ifndef TN_MLFEATURES_
#define TN_MLFEATURES_

#include "fill/readers/ElectronReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace TNAnalysis
{

enum class Feature : std::uint8_t {
    el_pt,
    el_abs_caloCluster_eta,
    met,
    N_jets
};

class Features
{
public:
    explicit Features(const ElectronReader *electrons,
                      const MuonReader *muons,
                      const METReader *met,
                      const JetReader *jets);

    [[nodiscard]] std::vector<float> getFeaturesVector(const std::vector<std::string> &columnNames, const std::size_t &idx);

    [[nodiscard]] const ElectronReader *electrons() const { return _electrons; };
    [[nodiscard]] const MuonReader *muons() const { return _muons; };
    [[nodiscard]] const METReader *met() const { return _met; };
    [[nodiscard]] const JetReader *jets() const { return _jets; };

private:
    std::map<std::string, Feature> _featureMap;

    [[nodiscard]] float getFeature(const std::string &featureName, const std::size_t &idx) const;

    const ElectronReader *_electrons{};
    const MuonReader *_muons{};
    const METReader *_met{};
    const JetReader *_jets{};
};

}; // namespace TNAnalysis

#endif // TN_MLFEATURES_
