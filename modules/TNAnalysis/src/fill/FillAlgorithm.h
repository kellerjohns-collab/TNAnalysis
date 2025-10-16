#ifndef TN_FILLALGORITHM_
#define TN_FILLALGORITHM_

#include "common/LorentzChargeVector.h"
#include "common/ParticlePair.h"
#include "common/Quantity.h"
#include "common/QuantityRange.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "fill/EventData.h"
#include "fill/FillAlgorithmBase.h"
#include "fill/ml/ClassifierMLManager.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class TBranch;
class TChain;

namespace TNAnalysis
{

class ConfigManager;
class ElectronReader;
class EventReader;
class FakesManager;
class JetReader;
class METReader;
class BinaryClassifierMLManager;
class FakesMLManager;
class MuonReader;
class PhotonReader;
class PreselectionReader;
class RandomManager;
class SampleInfoManager;
class TauReader;
class TriggerReader;
class TruthBottomReader;
class TruthElectronReader;
class TruthJetReader;
class TruthMETReader;
class TruthMuonReader;
class TruthTopReader;
class TruthWReader;
class TTbarNNLOReweighting;

class FillAlgorithm : public FillAlgorithmBase
{
public:
    FillAlgorithm(ConfigManager *config,
                  SampleInfoManager *sampleInfo,
                  SystematicsManager *systematics,
                  std::unique_ptr<TChain> chain);
    ~FillAlgorithm() override;

    FillAlgorithm(const FillAlgorithm &other) = delete;
    FillAlgorithm &operator=(const FillAlgorithm &other) = delete;

    void execute() final;
    void finalize() override;

    void setFakesManager(const FakesManager *fm);
    void setTTbarNNLOReweighting(const TTbarNNLOReweighting *ttbarNNLO);
    void setRandomManager(RandomManager *rndm) { _randomManager = rndm; }

    void setMLBinaryClassifierManager(BinaryClassifierMLManager *mlm);
    BinaryClassifierMLManager *mlBinaryClassifierManager() const { return _mlBinaryClassifierManager; }
    void setMLElectronFakesManager(FakesMLManager *mlm);
    FakesMLManager *mlElectronFakesManager() const { return _mlElectronFakesManager; }

    [[nodiscard]] EventReader *event() const { return _event.get(); }
    [[nodiscard]] METReader *missingET() const { return _met.get(); }
    [[nodiscard]] ElectronReader *electrons() const { return _electrons.get(); }
    [[nodiscard]] MuonReader *muons() const { return _muons.get(); }
    [[nodiscard]] TauReader *taus() const { return _taus.get(); }
    [[nodiscard]] PhotonReader *photons() const { return _photons.get(); }
    [[nodiscard]] JetReader *jets() const { return _jets.get(); }
    [[nodiscard]] TriggerReader *trigger() const { return _trigger.get(); }
    [[nodiscard]] TruthMETReader *truthMissingET() const { return _truthMet.get(); }
    [[nodiscard]] TruthElectronReader *truthElectrons() const { return _truthElectrons.get(); }
    [[nodiscard]] TruthMuonReader *truthMuons() const { return _truthMuons.get(); }
    [[nodiscard]] TruthJetReader *truthJets() const { return _truthJets.get(); }
    [[nodiscard]] TruthTopReader *truthTops() const { return _truthTops.get(); }
    [[nodiscard]] TruthBottomReader *truthBottoms() const { return _truthBottoms.get(); }
    [[nodiscard]] TruthWReader *truthWs() const { return _truthWs.get(); }
    [[nodiscard]] PreselectionReader *preselectionReader() const { return _preselectionReader.get(); }

protected:
    double getQuantityValue(Quantity::Type quantity,
                            const EventData *event,
                            bool *valid) override;

    bool validateJets(double *weight = nullptr);
    LeptonChannel::Type validateChannel(Fill::Mode mode,
                                        double *weight,
                                        double baseWeight = 1.0);

    bool initEvent(double weight);
    bool validateRange(const Quantity::Range &range,
                       const Variation &variation,
                       const EventData *event,
                       const double *weight = nullptr);
    bool validateRanges(const Variation &variation,
                        const EventData *event,
                        const double *weight = nullptr);
    bool validateTruthMatch(LeptonChannel::Type channel,
                            const Variation &variation,
                            const EventData *event,
                            const double *weight = nullptr);

    void truthSelection(EventData *event);
    void pairSelection(const EventData *event);

    void fillCommon(const Variation &variation,
                    double weight,
                    const std::string &suffix = "");
    void fillJetLabels(const Variation &variation,
                       const EventData *event,
                       double weight,
                       const std::string &suffix = "");
    void fillFakeLeptons(const Variation &variation,
                         const std::vector<IFF::Type> &el,
                         const std::vector<IFF::Type> &mu,
                         double weight,
                         const std::string &suffix = "");
    void fillMomentumResolution(const Variation &variation,
                                double weight,
                                const std::string &suffix = "");

    void setupBranches(TChain *chain,
                       std::vector<TBranch *> *branches) override;
    void setupPreselection();

    [[nodiscard]] Truth::Mode truthMode() const { return _truthMode; }
    [[nodiscard]] bool hasFakesManager() const { return _hasFakesManager; }
    [[nodiscard]] bool hasFakeLeptons() const { return _lep_tight != _lep_loose; }
    [[nodiscard]] static std::vector<LorentzChargeVector> calculateLeptonicW(const std::vector<LorentzChargeVector> &leptons,
                                                                             const LorentzChargeVector &met);
    [[nodiscard]] std::vector<std::vector<LorentzChargeVector>> calculateHadronicLeptonicTop(const std::vector<LorentzChargeVector> &leptons,
                                                                                             const std::vector<LorentzChargeVector> &lightJets,
                                                                                             const std::vector<LorentzChargeVector> &bJets,
                                                                                             const std::vector<LorentzChargeVector> &Whads);
    [[nodiscard]] std::vector<std::vector<LorentzChargeVector>> calculateTruthHadronicLeptonicTop(const std::vector<LorentzChargeVector> &truthLeptons,
                                                                                                  const std::vector<LorentzChargeVector> &truthBJets,
                                                                                                  const std::vector<LorentzChargeVector> &truthWhads);

private:
    Truth::Mode _truthMode;
    bool _hasFakesManager{false};

    size_t _lep_tight{};
    size_t _lep_loose{};
    size_t _lep_strictlyloose{};

    std::vector<ParticlePair> _pairs_OS;
    std::vector<ParticlePair> _pairs_SS;
    std::vector<ParticlePair> _pairs_SF;
    size_t _candidates_W{};
    size_t _candidates_Z_lep{};
    size_t _candidates_Z_had{};
    size_t _candidates_H{};
    size_t _candidates_WH{};

    std::unique_ptr<EventReader> _event;
    std::unique_ptr<METReader> _met;
    std::unique_ptr<ElectronReader> _electrons;
    std::unique_ptr<MuonReader> _muons;
    std::unique_ptr<TauReader> _taus;
    std::unique_ptr<PhotonReader> _photons;
    std::unique_ptr<JetReader> _jets;
    std::unique_ptr<TriggerReader> _trigger;
    std::unique_ptr<TruthMETReader> _truthMet;
    std::unique_ptr<TruthElectronReader> _truthElectrons;
    std::unique_ptr<TruthMuonReader> _truthMuons;
    std::unique_ptr<TruthJetReader> _truthJets;
    std::unique_ptr<TruthTopReader> _truthTops;
    std::unique_ptr<TruthBottomReader> _truthBottoms;
    std::unique_ptr<TruthWReader> _truthWs;
    std::unique_ptr<PreselectionReader> _preselectionReader;

    RandomManager *_randomManager{};

    BinaryClassifierMLManager *_mlBinaryClassifierManager{};
    FakesMLManager *_mlElectronFakesManager{};
};

} // namespace TNAnalysis

#endif // TN_FILLALGORITHM_
