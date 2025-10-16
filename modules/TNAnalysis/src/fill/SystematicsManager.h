#ifndef TN_SYSTEMATICSMANAGER_
#define TN_SYSTEMATICSMANAGER_

#include "common/SystematicsHelpers.h"
#include "common/enums/Systematics.h"
#include "common/histograms/Source.h"

#include <set>
#include <string>
#include <unordered_map>
#include <vector>

class TFile;
class TH1;

namespace TNAnalysis
{

class ConfigManager;

class SystematicsManager
{
public:
    SystematicsManager(ConfigManager *config,
                       Systematics::Type type,
                       TFile *file,
                       const std::string &initialId = "",
                       bool truthTree = false);

    [[nodiscard]] const std::set<Systematics::Info> &getSet(Systematics::Type type) const;
    [[nodiscard]] const std::set<Systematics::TheoryInfo> &getTheorySet(Systematics::Category category) const;
    [[nodiscard]] std::set<std::string> getSetPlain(Systematics::Type type) const;

    [[nodiscard]] const Systematics::Info &current() const { return *_current; }
    void setCurrent(const Systematics::Info &current) { _current = &current; }

    [[nodiscard]] bool theoryNominalOnly() const { return _theoryNominalOnly; }
    [[nodiscard]] bool theorySplitScale() const { return _theorySplitScale; }
    [[nodiscard]] bool theoryHasEWK() const { return _theoryHasEWK; }
    [[nodiscard]] const std::string &theoryNominalWeight() const { return _theoryNameNominal; }
    [[nodiscard]] const std::string &theoryNominalWeightEWK() const { return _theoryNameNominalEWK; }

    std::string setupTheory(const std::string &id,
                            bool truthTree);
    void loadFinalTheorySet(const std::vector<Histograms::Source> &predictions);
    void loadAdditionalSystematicsSet(const std::vector<Histograms::Source> &predictions);

    std::string branchName(const std::string &branch,
                           Systematics::Quantity quantity,
                           bool isLite = false);

private:
    ConfigManager *_config{};
    void read(std::set<Systematics::Info> *list,
              const TH1 *hist,
              Systematics::Type type,
              Systematics::Category category = Systematics::Generic);

    void readTheory(std::set<Systematics::Info> *list,
                    const TH1 *hist);

    std::unordered_map<Systematics::Type, std::set<Systematics::Info>> _map;
    std::unordered_map<Systematics::Category, std::set<Systematics::TheoryInfo>> _theory;

    const Systematics::Info *_current{};
    bool _theoryNominalOnly{};
    bool _theoryISRFSROnly{};
    bool _theorySplitScale{};
    bool _theoryHasHessian{};
    bool _theoryHasEWK{};
    bool _theoryNoPDF4LHC{};
    std::string _theorySampleId;
    std::string _theoryNameNominal;
    std::string _theoryNameNominalEWK;
};

} // namespace TNAnalysis

#endif // TN_SYSTEMATICSMANAGER_
