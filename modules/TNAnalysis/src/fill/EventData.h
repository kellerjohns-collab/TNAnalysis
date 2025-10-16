#ifndef TN_EVENTDATA_
#define TN_EVENTDATA_

#include "common/LorentzChargeVector.h"

#include <vector>

namespace TNAnalysis
{

class EventData
{
public:
    explicit EventData(const LorentzChargeVector *met_v,
                       std::vector<LorentzChargeVector> jet_v,
                       std::vector<LorentzChargeVector> el_v,
                       std::vector<LorentzChargeVector> mu_v);
    explicit EventData(const LorentzChargeVector *met_v,
                       std::vector<LorentzChargeVector> jet_v);

    [[nodiscard]] const LorentzChargeVector *MET() const { return _met; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &leptons() const { return _leptons; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &electrons() const { return _electrons; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &muons() const { return _muons; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &photons() const { return _photons; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &allJets() const { return _allJets; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &lightJets() const { return _lightJets; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &bJets() const { return _bJets; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &cJets() const { return _cJets; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &hadronicW() const { return _hadronicW; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &leptonicW() const { return _leptonicW; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &hadronicTops() const { return _hadronicTops; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &leptonicTops() const { return _leptonicTops; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &higgsCjets() const { return _higgsCjets; }

    [[nodiscard]] const LorentzChargeVector *truthMET() const { return _truthMet; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthLeptons() const { return _truthLeptons; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthElectrons() const { return _truthElectrons; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthMuons() const { return _truthMuons; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthAllJets() const { return _truthAllJets; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthLightJets() const { return _truthLightJets; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthBJets() const { return _truthBJets; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthCJets() const { return _truthCJets; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthHadronicWs() const { return _truthHadronicWs; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthHadronicParticleW() const { return _truthHadronicParticleW; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthLeptonicWs() const { return _truthLeptonicWs; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthLeptonicParticleW() const { return _truthLeptonicParticleW; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthHadronicTops() const { return _truthHadronicTops; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthLeptonicTops() const { return _truthLeptonicTops; }
    [[nodiscard]] const std::vector<LorentzChargeVector> &truthBottoms() const { return _truthBottoms; }

    void setMET(const LorentzChargeVector *vec);
    void setElectrons(const std::vector<LorentzChargeVector> &vec);
    void setMuons(const std::vector<LorentzChargeVector> &vec);
    void setTaus(const std::vector<LorentzChargeVector> &vec);
    void setPhotons(const std::vector<LorentzChargeVector> &vec);
    void setLightJets(const std::vector<LorentzChargeVector> &vec);
    void setBJets(const std::vector<LorentzChargeVector> &vec);
    void setCJets(const std::vector<LorentzChargeVector> &vec);
    void setHadronicW(const std::vector<LorentzChargeVector> &vec);
    void setLeptonicW(const std::vector<LorentzChargeVector> &vec);
    void setHadronicTops(const std::vector<LorentzChargeVector> &vec);
    void setLeptonicTops(const std::vector<LorentzChargeVector> &vec);
    void setHiggsCjets(const std::vector<LorentzChargeVector> &vec);

    void setTruthMET(const LorentzChargeVector *vec);
    void setTruthElectrons(const std::vector<LorentzChargeVector> &vec);
    void setTruthMuons(const std::vector<LorentzChargeVector> &vec);
    void setTruthLightJets(const std::vector<LorentzChargeVector> &vec);
    void setTruthBJets(const std::vector<LorentzChargeVector> &vec);
    void setTruthCJets(const std::vector<LorentzChargeVector> &vec);
    void setTruthHadronicWs(const std::vector<LorentzChargeVector> &vec);
    void setTruthHadronicParticleW(const std::vector<LorentzChargeVector> &vec);
    void setTruthLeptonicWs(const std::vector<LorentzChargeVector> &vec);
    void setTruthLeptonicParticleW(const std::vector<LorentzChargeVector> &vec);
    void setTruthHadronicTops(const std::vector<LorentzChargeVector> &vec);
    void setTruthLeptonicTops(const std::vector<LorentzChargeVector> &vec);
    void setTruthBottoms(const std::vector<LorentzChargeVector> &vec);

private:
    void postprocessLeptons();
    void postprocessAllJets();
    void postprocessAllTops();
    void postprocessTruthLeptons();
    void postprocessTruthAllJets();
    void postprocessTruthAllWs();

    const LorentzChargeVector *_met{};
    std::vector<LorentzChargeVector> _leptons;
    std::vector<LorentzChargeVector> _electrons;
    std::vector<LorentzChargeVector> _muons;
    std::vector<LorentzChargeVector> _taus;
    std::vector<LorentzChargeVector> _photons;
    std::vector<LorentzChargeVector> _allJets;
    std::vector<LorentzChargeVector> _lightJets;
    std::vector<LorentzChargeVector> _bJets;
    std::vector<LorentzChargeVector> _cJets;
    std::vector<LorentzChargeVector> _hadronicW;
    std::vector<LorentzChargeVector> _leptonicW;
    std::vector<LorentzChargeVector> _allTops;
    std::vector<LorentzChargeVector> _hadronicTops;
    std::vector<LorentzChargeVector> _leptonicTops;
    std::vector<LorentzChargeVector> _higgsCjets;

    const LorentzChargeVector *_truthMet{};
    std::vector<LorentzChargeVector> _truthLeptons;
    std::vector<LorentzChargeVector> _truthElectrons;
    std::vector<LorentzChargeVector> _truthMuons;
    std::vector<LorentzChargeVector> _truthAllJets;
    std::vector<LorentzChargeVector> _truthLightJets;
    std::vector<LorentzChargeVector> _truthBJets;
    std::vector<LorentzChargeVector> _truthCJets;
    std::vector<LorentzChargeVector> _truthAllWs;
    std::vector<LorentzChargeVector> _truthHadronicWs;
    std::vector<LorentzChargeVector> _truthHadronicParticleW;
    std::vector<LorentzChargeVector> _truthLeptonicWs;
    std::vector<LorentzChargeVector> _truthLeptonicParticleW;
    std::vector<LorentzChargeVector> _truthHadronicTops;
    std::vector<LorentzChargeVector> _truthLeptonicTops;
    std::vector<LorentzChargeVector> _truthBottoms;
};

}; // namespace TNAnalysis

#endif // TN_EVENTDATA_
