#ifndef TN_TRUTHPARTICLEREADER_
#define TN_TRUTHPARTICLEREADER_

#include "common/LorentzChargeVector.h"
#include "fill/readers/BaseReader.h"

#include <gsl/pointers>

#include <cstddef>
#include <vector>

class TBranch;
class TChain;
class TTree;

namespace TNAnalysis
{

class ConfigManager;
class FakesManager;
class SampleInfoManager;
class SystematicsManager;

class TruthParticleReader : public BaseReader
{
public:
    TruthParticleReader(ConfigManager *config,
                        SampleInfoManager *sampleInfo,
                        SystematicsManager *systematics,
                        double particleMass);
    TruthParticleReader(const TruthParticleReader &reader) = delete;
    TruthParticleReader &operator=(const TruthParticleReader &q) = delete;
    ~TruthParticleReader() override;

    virtual size_t process() = 0;

    [[nodiscard]] const std::vector<LorentzChargeVector> &vectors() const { return _selected_v; }
    [[nodiscard]] const std::vector<size_t> &selected() const { return _selected; }

    [[nodiscard]] LorentzChargeVector createVector(size_t index) const override;

protected:
    std::vector<size_t> _selected;                // NOLINT(cppcoreguidelines-non-private-member-variables-in-classes,misc-non-private-member-variables-in-classes)
    std::vector<LorentzChargeVector> _selected_v; // NOLINT(cppcoreguidelines-non-private-member-variables-in-classes,misc-non-private-member-variables-in-classes)

    // TTree branches (prefixed with t_)
    std::vector<float> *t_tp_charge{},        // NOLINT(cppcoreguidelines-non-private-member-variables-in-classes,misc-non-private-member-variables-in-classes)
        *t_tp_pt{}, *t_tp_eta{}, *t_tp_phi{}; // NOLINT(cppcoreguidelines-non-private-member-variables-in-classes,misc-non-private-member-variables-in-classes)

    // Preselection
    gsl::owner<std::vector<bool> *> t_tp_selected{}; // NOLINT(cppcoreguidelines-non-private-member-variables-in-classes,misc-non-private-member-variables-in-classes)

private:
    [[nodiscard]] virtual bool isPrompt(size_t index) const = 0;

    double _mass{};
};

} // namespace TNAnalysis

#endif // TN_TRUTHPARTICLEREADER_
