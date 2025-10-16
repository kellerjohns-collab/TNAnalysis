#include "fill/EventData.h"

#include "common/Helpers.h"
#include "common/LorentzChargeVector.h"

#include <algorithm>
#include <utility>
#include <vector>

namespace TNAnalysis
{

EventData::EventData(const LorentzChargeVector *met_v,
                     std::vector<LorentzChargeVector> jet_v,
                     std::vector<LorentzChargeVector> el_v,
                     std::vector<LorentzChargeVector> mu_v)
    : _met(met_v),
      _electrons(std::move(el_v)),
      _muons(std::move(mu_v)),
      _lightJets(std::move(jet_v))
{
    postprocessLeptons();
    postprocessAllJets();
}

EventData::EventData(const LorentzChargeVector *met_v,
                     std::vector<LorentzChargeVector> jet_v)
    : _met(met_v),
      _lightJets(std::move(jet_v))
{
    postprocessAllJets();
}

void EventData::setMET(const LorentzChargeVector *vec)
{
    _met = vec;
}

void EventData::setElectrons(const std::vector<LorentzChargeVector> &vec)
{
    _electrons = vec;
    std::ranges::sort(_electrons, LorentzChargeVector::compareByPt);
    postprocessLeptons();
}

void EventData::setMuons(const std::vector<LorentzChargeVector> &vec)
{
    _muons = vec;
    std::ranges::sort(_muons, LorentzChargeVector::compareByPt);
    postprocessLeptons();
}

void EventData::setTaus(const std::vector<LorentzChargeVector> &vec)
{
    _taus = vec;
    std::ranges::sort(_taus, LorentzChargeVector::compareByPt);
    postprocessLeptons();
}

void EventData::setPhotons(const std::vector<LorentzChargeVector> &vec)
{
    _photons = vec;
    std::ranges::sort(_photons, LorentzChargeVector::compareByPt);
}

void EventData::setLightJets(const std::vector<LorentzChargeVector> &vec)
{
    _lightJets = vec;
    std::ranges::sort(_lightJets, LorentzChargeVector::compareByPt);
    postprocessAllJets();
}

void EventData::setBJets(const std::vector<LorentzChargeVector> &vec)
{
    _bJets = vec;
    std::ranges::sort(_bJets, LorentzChargeVector::compareByPt);
    postprocessAllJets();
}

void EventData::setCJets(const std::vector<LorentzChargeVector> &vec)
{
    _cJets = vec;
    std::ranges::sort(_cJets, LorentzChargeVector::compareByPt);
    postprocessAllJets();
}

void EventData::setHadronicW(const std::vector<LorentzChargeVector> &vec)
{
    _hadronicW = vec;
}

void EventData::setLeptonicW(const std::vector<LorentzChargeVector> &vec)
{
    _leptonicW = vec;
}

void EventData::setHadronicTops(const std::vector<LorentzChargeVector> &vec)
{
    _hadronicTops = vec;
}

void EventData::setLeptonicTops(const std::vector<LorentzChargeVector> &vec)
{
    _leptonicTops = vec;
}

void EventData::setHiggsCjets(const std::vector<LorentzChargeVector> &vec)
{
    _higgsCjets = vec;
}

  
void EventData::setTruthMET(const LorentzChargeVector *vec)
{
    _truthMet = vec;
}

void EventData::setTruthElectrons(const std::vector<LorentzChargeVector> &vec)
{
    _truthElectrons = vec;
    std::ranges::sort(_truthElectrons, LorentzChargeVector::compareByPt);
    postprocessTruthLeptons();
}

void EventData::setTruthMuons(const std::vector<LorentzChargeVector> &vec)
{
    _truthMuons = vec;
    std::ranges::sort(_truthMuons, LorentzChargeVector::compareByPt);
    postprocessTruthLeptons();
}

void EventData::setTruthLightJets(const std::vector<LorentzChargeVector> &vec)
{
    _truthLightJets = vec;
    std::ranges::sort(_truthLightJets, LorentzChargeVector::compareByPt);
    postprocessTruthAllJets();
}

void EventData::setTruthBJets(const std::vector<LorentzChargeVector> &vec)
{
    _truthBJets = vec;
    std::ranges::sort(_truthBJets, LorentzChargeVector::compareByPt);
    postprocessTruthAllJets();
}

void EventData::setTruthCJets(const std::vector<LorentzChargeVector> &vec)
{
    _truthCJets = vec;
    std::ranges::sort(_truthCJets, LorentzChargeVector::compareByPt);
    postprocessTruthAllJets();
}

void EventData::setTruthHadronicWs(const std::vector<LorentzChargeVector> &vec)
{
    _truthHadronicWs = vec;
    std::ranges::sort(_truthHadronicWs, LorentzChargeVector::compareByPt);
    postprocessTruthAllWs();
}

void EventData::setTruthHadronicParticleW(const std::vector<LorentzChargeVector> &vec)
{
    _truthHadronicParticleW = vec;
}

void EventData::setTruthLeptonicWs(const std::vector<LorentzChargeVector> &vec)
{
    _truthLeptonicWs = vec;
    std::ranges::sort(_truthLeptonicWs, LorentzChargeVector::compareByPt);
    postprocessTruthAllWs();
}

void EventData::setTruthLeptonicParticleW(const std::vector<LorentzChargeVector> &vec)
{
    _truthLeptonicParticleW = vec;
}

void EventData::setTruthHadronicTops(const std::vector<LorentzChargeVector> &vec)
{
    _truthHadronicTops = vec;
}

void EventData::setTruthLeptonicTops(const std::vector<LorentzChargeVector> &vec)
{
    _truthLeptonicTops = vec;
}

void EventData::setTruthBottoms(const std::vector<LorentzChargeVector> &vec)
{
    _truthBottoms = vec;
    std::ranges::sort(_truthBottoms, LorentzChargeVector::compareByPt);
}

void EventData::postprocessLeptons()
{
    _leptons = join<LorentzChargeVector>(_electrons, _muons);
    _leptons = join<LorentzChargeVector>(_leptons, _taus);
    std::ranges::sort(_leptons, LorentzChargeVector::compareByPt);
}

void EventData::postprocessAllJets()
{
    _allJets = join<LorentzChargeVector>(_lightJets, _bJets);
    _allJets = join<LorentzChargeVector>(_allJets, _cJets);
    std::ranges::sort(_allJets, LorentzChargeVector::compareByPt);
}

void EventData::postprocessAllTops()
{
    _allTops = join<LorentzChargeVector>(_hadronicTops, _leptonicTops);
    std::ranges::sort(_allTops, LorentzChargeVector::compareByPt);
}

void EventData::postprocessTruthLeptons()
{
    _truthLeptons = join<LorentzChargeVector>(_truthElectrons, _truthMuons);
    std::ranges::sort(_truthLeptons, LorentzChargeVector::compareByPt);
}

void EventData::postprocessTruthAllJets()
{
    _truthAllJets = join<LorentzChargeVector>(_truthLightJets, _truthBJets);
    _truthAllJets = join<LorentzChargeVector>(_truthAllJets, _truthCJets);
    std::ranges::sort(_truthAllJets, LorentzChargeVector::compareByPt);
}

void EventData::postprocessTruthAllWs()
{
    _truthAllWs = join<LorentzChargeVector>(_truthHadronicWs, _truthLeptonicWs);
    std::ranges::sort(_truthAllWs, LorentzChargeVector::compareByPt);
}

} // namespace TNAnalysis
