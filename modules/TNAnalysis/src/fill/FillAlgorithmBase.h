#ifndef TN_FILLALGORITHMBASE_
#define TN_FILLALGORITHMBASE_

#include "common/LorentzChargeVector.h"
#include "common/Quantity.h"
#include "common/Variation.h"
#include "common/histograms/Container.h"
#include "fill/TChainStateTracker.h"

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class TBranch;
class TChain;
class TDirectory;
class TTree;

namespace TNAnalysis
{

class ConfigManager;
class EventData;
class ReweightingManager;
class SampleInfoManager;
class SystematicsManager;

class FillAlgorithmBase
{
public:
    FillAlgorithmBase(ConfigManager *config,
                      SampleInfoManager *sampleInfo,
                      SystematicsManager *systematics,
                      std::unique_ptr<TChain> chain);
    virtual ~FillAlgorithmBase();

    FillAlgorithmBase(const FillAlgorithmBase &alg) = delete;
    FillAlgorithmBase &operator=(const FillAlgorithmBase &alg) = delete;

    [[nodiscard]] Histograms::Container &histograms() { return _histograms; }

    void postprocessInclusive();
    void writeCutFlow(TDirectory *out);
    void writeHistograms(TDirectory *out);

    static double quantityValue(Quantity::Type quantity,
                                const EventData *event,
                                bool *valid);

    virtual void init() = 0;
    virtual void execute() = 0;
    virtual void processEvent(double weight) = 0;
    virtual void finalize() = 0;

    void setReweightingManager(ReweightingManager *rm) { _reweightingManager = rm; }
    [[nodiscard]] ReweightingManager *reweightingManager() { return _reweightingManager; }

protected:
    virtual void setupBranches(TChain *chain,
                               std::vector<TBranch *> *branches)
        = 0;
    void loadEvent(uint64_t event);

    virtual double getQuantityValue(Quantity::Type quantity,
                                    const EventData *event,
                                    bool *valid);

    bool validateCharge(const std::vector<LorentzChargeVector> &vec,
                        const Variation &variation,
                        const double *weight = nullptr);
    [[nodiscard]] bool validateLeptonPt(const std::vector<LorentzChargeVector> &lep) const;

    static LorentzChargeVector transverseVector(const std::vector<LorentzChargeVector> &components,
                                                const LorentzChargeVector *met);

    static double calculateHt(const std::vector<LorentzChargeVector> &lep,
                              const std::vector<LorentzChargeVector> &jet);

    static std::vector<LorentzChargeVector> getJetsOutsideWbWb(const std::vector<LorentzChargeVector> &bjets,
                                                               const std::vector<LorentzChargeVector> &lightJets,
                                                               const std::vector<LorentzChargeVector> &hadronicW);

    void fillValue(const Variation &variation,
                   Quantity::Type quantity,
                   double value,
                   double weight,
                   const std::string &suffix = "");
    void fillValueNegative(const Variation &variation,
                           Quantity::Type quantity,
                           double value,
                           double weight,
                           const std::string &suffix = "");
    void fillValue(const Variation &variation,
                   Quantity::Type quantityX,
                   Quantity::Type quantityY,
                   double valueX,
                   double valueY,
                   double weight,
                   const std::string &suffix = "");
    void fillValue(const Variation &variation,
                   Quantity::Type quantityX,
                   Quantity::Type quantityY,
                   Quantity::Type quantityZ,
                   double valueX,
                   double valueY,
                   double valueZ,
                   double weight,
                   const std::string &suffix = "");
    void fillQuantities(const Variation &variation,
                        const EventData *event,
                        double weight,
                        double truthWeight,
                        const std::string &suffix = "");

    void setupCutFlow();
    void addToCutFlow(const std::string &name,
                      double weight,
                      const Variation *variation = nullptr,
                      bool cutout = false);
    static void addToCutFlow(VariationCutFlow *cf,
                             const std::string &name,
                             double weight);

    void printSummary(uint64_t i) const;

    [[nodiscard]] ConfigManager *config() { return _config; }
    [[nodiscard]] SystematicsManager *sys() const { return _systematics; }
    [[nodiscard]] SampleInfoManager *sampleInfo() const { return _sampleInfo; }

    [[nodiscard]] TChain *chain() { return _chain.get(); }
    TTree *outputTree(const Variation &variation);
    void setupOutputTrees();

    [[nodiscard]] bool preselection() const { return _preselection; }
    void enablePreselection() { _preselection = true; }

    [[nodiscard]] uint64_t minEvent() const { return _minEvent; }
    [[nodiscard]] uint64_t maxEvent() const { return _maxEvent; }
    [[nodiscard]] uint64_t counter() const { return _eventCounter; }
    void increaseCounter() { _eventCounter++; }

private:
    void postprocessInclusiveCutFlow(const std::unordered_map<const Variation *, std::unique_ptr<VariationCutFlow>> &cutFlow);
    void writeCutFlow(const std::unordered_map<const Variation *, std::unique_ptr<VariationCutFlow>> &cutFlow);

    std::unique_ptr<TChainStateTracker> _chainState;
    std::unique_ptr<TChain> _chain;
    int _chainCurrentTreeIndex{-1};
    std::vector<TBranch *> _branches;

    bool _preselection{false};

    Histograms::Container _histograms;

    ConfigManager *_config;
    ReweightingManager *_reweightingManager{};
    SampleInfoManager *_sampleInfo;
    SystematicsManager *_systematics;
    std::unordered_map<const Variation *, std::unique_ptr<TTree>> _outputTrees;
    std::unordered_map<const Variation *, std::unique_ptr<VariationCutFlow>> _variationsCutFlow;
    std::unordered_map<const Variation *, std::unique_ptr<VariationCutFlow>> _variationsCutFlowCutout;

    uint64_t _minEvent{};
    uint64_t _maxEvent{};
    uint64_t _eventCounter{};
};

}; // namespace TNAnalysis

#endif // TN_FILLALGORITHM_
