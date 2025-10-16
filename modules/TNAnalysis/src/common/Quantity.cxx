#include "common/Quantity.h"

#include "common/Helpers.h"
#include "common/enums/Config.h"
#include "common/errors/Exceptions.h"

#include <cstddef>
#include <string>

namespace TNAnalysis::Quantity
{

bool isSymmetric(Type q)
{
    return q == Eta2l || q == Eta3l || q == Eta4l
           || q == Etal1 || q == Etal2 || q == Etal3 || q == Etal4
           || q == Eta2j || q == Etaj1 || q == Etaj2 || q == Etaj3 || q == Etaj4
           || q == Eta2b || q == Etab1 || q == Etab2
           || q == EtablSelected || q == EtabWhadSelected || q == EtaWhadbbl
           || q == EtaWhad || q == EtaWhadForParticle || q == EtaWhadForParticleOneJet || q == EtaWhadForParticleTwoJet
           || q == EtaWlep || q == EtaWlepForParticle
           || q == EtaWj1 || q == EtaWj2 || q == Etaph1
           || q == EtaTight || q == EtaLoose || q == EtaStrictlyLoose
           || q == EtaCCTight || q == EtaCCLoose || q == EtaCCStrictlyLoose
           || q == Rapiditybl || q == RapiditybWhad || q == RapidityWhadbbl
           || q == RapidityWhad || q == RapidityWhadForParticle || q == RapidityWhadForParticleOneJet || q == RapidityWhadForParticleTwoJet
           || q == RapidityWlep || q == RapidityWlepForParticle
           || q == Phi2l || q == Phi3l || q == Phi4l
           || q == Phil1 || q == Phil2 || q == Phil3 || q == Phil4
           || q == Phi2j || q == Phij1 || q == Phij2 || q == Phij3 || q == Phij4
           || q == Phi2b || q == Phib1 || q == Phib2
           || q == PhiWhad || q == PhiWhadForParticle || q == PhiWlep || q == PhiWlepForParticle
           || q == PhiWj1 || q == PhiWj2 || q == Phiph1
           || q == TruthEta2l || q == TruthEta3l || q == TruthEta4l
           || q == TruthEtal1 || q == TruthEtal2 || q == TruthEtal3 || q == TruthEtal4
           || q == TruthEta2j || q == TruthEtaj1 || q == TruthEtaj2 || q == TruthEtaj3 || q == TruthEtaj4
           || q == TruthEta2b || q == TruthEtab1 || q == TruthEtab2
           || q == TruthEtaOWj1 || q == TruthEtaOWj2
           || q == TruthEtaParticleblSelected || q == TruthEtaParticlebWhadSelected || q == TruthEtaParticleWhadbbl
           || q == TruthEtaWhad || q == TruthEtaParticleWhad || q == TruthEtaParticleWhadOneJet || q == TruthEtaParticleWhadTwoJet
           || q == TruthEtaWlep || q == TruthEtaParticleWlep
           || q == TruthRapidityParticlebl || q == TruthRapidityParticlebWhad || q == TruthRapidityParticleWhadbbl
           || q == TruthRapidityWhad || q == TruthRapidityParticleWhad || q == TruthRapidityParticleWhadOneJet || q == TruthRapidityParticleWhadTwoJet
           || q == TruthRapidityWlep || q == TruthRapidityParticleWlep
           || q == TruthPhi2l || q == TruthPhi3l || q == TruthPhi4l
           || q == TruthPhil1 || q == TruthPhil2 || q == TruthPhil3 || q == TruthPhil4
           || q == TruthPhi2j || q == TruthPhij1 || q == TruthPhij2 || q == TruthPhij3 || q == TruthPhij4
           || q == TruthPhi2b || q == TruthPhib1 || q == TruthPhib2
           || q == TruthPhiOWj1 || q == TruthPhiOWj2
           || q == TruthPhiWhad || q == TruthPhiParticleWhad || q == TruthPhiWlep || q == TruthPhiParticleWlep
           || q == METPhi || q == TruthMETPhi;
}

bool isFloat(Type q)
{
    return q == EventWeight || q == TruthWeight || q == MCEventWeight
           || q == FakeRateSpecial || q == FakeFactorSpecial
           || q == METSig || q == METPhi || q == METPerpLep || q == METSigHT
           || q == Aplanarity
           || q == Eta2l || q == Eta3l || q == Eta4l
           || q == Etal1 || q == Etal2 || q == Etal3 || q == Etal4
           || q == Eta2j || q == Etaj1 || q == Etaj2 || q == Etaj3 || q == Etaj4
           || q == Eta2b || q == Etab1 || q == Etab2
           || q == EtaOWj1 || q == EtaOWj2
           || q == EtablSelected || q == EtabWhadSelected || q == EtaWhadbbl
           || q == EtaWhad || q == EtaWhadForParticle || q == EtaWhadForParticleOneJet || q == EtaWhadForParticleTwoJet
           || q == EtaWlep || q == EtaWlepForParticle
           || q == EtaWj1 || q == EtaWj2 || q == Etaph1
           || q == EtaTight || q == EtaLoose || q == EtaStrictlyLoose
           || q == EtaCCTight || q == EtaCCLoose || q == EtaCCStrictlyLoose
           || q == Rapiditybl || q == RapiditybWhad || q == RapidityWhadbbl
           || q == RapidityWhad || q == RapidityWhadForParticle || q == RapidityWhadForParticleOneJet || q == RapidityWhadForParticleTwoJet
           || q == RapidityWlep || q == RapidityWlepForParticle
           || q == Phi2l || q == Phi3l || q == Phi4l
           || q == Phil1 || q == Phil2 || q == Phil3 || q == Phil4
           || q == Phi2j || q == Phij1 || q == Phij2 || q == Phij3 || q == Phij4
           || q == Phi2b || q == Phib1 || q == Phib2
           || q == PhiOWj1 || q == PhiOWj2
           || q == PhiWhad || q == PhiWhadForParticle || q == PhiWlep || q == PhiWlepForParticle
           || q == PhiWj1 || q == PhiWj2 || q == Phiph1 || q == Ptb1b2Asymmetry || q == Ptb1b2Fraction
           || q == DeltaEta2l12 || q == DeltaEta2l13 || q == DeltaEta2l23
           || q == DeltaPhi2l12 || q == DeltaPhi2l13 || q == DeltaPhi2l23
           || q == DeltaEta2j || q == DeltaPhi2j || q == DeltaPhij1l1
           || q == DeltaPhiMET2l || q == DeltaPhiMET3l || q == DeltaPhiMET4l
           || q == DeltaPhiMETl1 || q == DeltaPhiMETl2 || q == DeltaPhiMETl3 || q == DeltaPhiMETl4
           || q == DeltaPhiMET2j || q == DeltaPhiMETa1 || q == DeltaPhiMETa2 || q == DeltaPhiMETa3 || q == DeltaPhiMETa4 || q == DeltaPhiMETCl
           || q == DeltaR2l12 || q == DeltaR2l13 || q == DeltaR2l23
           || q == DeltaR2j || q == DeltaR2jCl || q == DeltaRj1Cl || q == DeltaRj2Cl || q == DeltaR2jW || q == DeltaR2jH
           || q == DeltaR2b || q == DeltaR2bl1 || q == DeltaRb1l1 || q == DeltaRb2l1 || q == DeltaRblC || q == DeltaRbjj
           || q == DeltaR2lOS1 || q == DeltaR2lOS2 || q == DeltaR2lSS1 || q == DeltaR2lSS2
           || q == DeltaRblSelected || q == DeltaRbWhadSelected
           || q == PtResMuon
           || q == TruthEta2l || q == TruthEta3l || q == TruthEta4l
           || q == TruthEtal1 || q == TruthEtal2 || q == TruthEtal3 || q == TruthEtal4
           || q == TruthEta2j || q == TruthEtaj1 || q == TruthEtaj2 || q == TruthEtaj3 || q == TruthEtaj4
           || q == TruthEta2b || q == TruthEtab1 || q == TruthEtab2
           || q == TruthEtaOWj1 || q == TruthEtaOWj2
           || q == TruthEtaParticleblSelected || q == TruthEtaParticlebWhadSelected || q == TruthEtaParticleWhadbbl
           || q == TruthEtaWhad || q == TruthEtaParticleWhad || q == TruthEtaParticleWhadOneJet || q == TruthEtaParticleWhadTwoJet
           || q == TruthEtaWlep || q == TruthEtaParticleWlep
           || q == TruthRapidityParticlebl || q == TruthRapidityParticlebWhad || q == TruthRapidityParticleWhadbbl
           || q == TruthRapidityWhad || q == TruthRapidityParticleWhad || q == TruthRapidityParticleWhadOneJet || q == TruthRapidityParticleWhadTwoJet
           || q == TruthRapidityWlep || q == TruthRapidityParticleWlep
           || q == TruthPhi2l || q == TruthPhi3l || q == TruthPhi4l
           || q == TruthPhil1 || q == TruthPhil2 || q == TruthPhil3 || q == TruthPhil4
           || q == TruthPhi2j || q == TruthPhij1 || q == TruthPhij2 || q == TruthPhij3 || q == TruthPhij4
           || q == TruthPhi2b || q == TruthPhib1 || q == TruthPhib2
           || q == TruthPhiOWj1 || q == TruthPhiOWj2 || q == TruthPtb1b2Asymmetry || q == TruthPtb1b2Fraction
           || q == TruthPhiWhad || q == TruthPhiParticleWhad || q == TruthPhiWlep || q == TruthPhiParticleWlep
           || q == TruthMETPhi
           || q == TruthDeltaRParticleblSelected || q == TruthDeltaRParticlebWhadSelected
           || q == TruthDeltaR2b || q == TruthDeltaR2bl1
           || q == Pba1 || q == Pba2 || q == Pba3 || q == Pba4 || q == Pba5 || q == Pba6 || q == Pba7 || q == Pba8 || q == Pba9 || q == Pba10
           || q == Pca1 || q == Pca2 || q == Pca3 || q == Pca4 || q == Pca5 || q == Pca6 || q == Pca7 || q == Pca8 || q == Pca9 || q == Pca10
           || q == Pua1 || q == Pua2 || q == Pua3 || q == Pua4 || q == Pua5 || q == Pua6 || q == Pua7 || q == Pua8 || q == Pua9 || q == Pua10
           || q == Ptaua1 || q == Ptaua2 || q == Ptaua3 || q == Ptaua4 || q == Ptaua5 || q == Ptaua6 || q == Ptaua7 || q == Ptaua8 || q == Ptaua9 || q == Ptaua10
           || q == TruthFlava1 || q == TruthFlava2 || q == TruthFlava3 || q == TruthFlava4 || q == TruthFlava5 || q == TruthFlava6 || q == TruthFlava7 || q == TruthFlava8 || q == TruthFlava9 || q == TruthFlava10
           || q == MLScore;
}

bool isInteger(Type q)
{
    return q == NLeptons || q == NElectrons || q == NMuons || q == NPhotons
           || q == NJets || q == NLightJets || q == NBJets || q == NCJets || q == NBCJets || q == NJetsOutsideW || q == NTopHad
           || q == NWBosons || q == NZBosonsLep || q == NZBosonsHad || q == NHBosons || q == NWHBosons
           || q == NTruthLeptons || q == NTruthElectrons || q == NTruthMuons
           || q == NTruthJets || q == NTruthLightJets || q == NTruthBJets || q == NTruthBJetsHF || q == NTruthCJetsHF
           || q == Event || q == MCChannelNumber || q == Run || q == MCRun
           || q == TruthWCandidate
           || q == MassblMinJetIndex || q == MassblMinJetIndexDR
           || q == CharmQuantileHj1 || q == CharmQuantileHj2;
}

bool isTruth(Type q)
{
    return q == TruthPtWhad || q == TruthPtParticleWhad || q == TruthPtParticleWhadOneJet || q == TruthPtParticleWhadTwoJet
           || q == TruthPtWlep || q == TruthPtParticleWlep
           || q == TruthPt2l || q == TruthPt3l || q == TruthPt4l
           || q == TruthPtl1 || q == TruthPtl2 || q == TruthPtl3 || q == TruthPtl4
           || q == TruthPt2j || q == TruthPtj1 || q == TruthPtj2 || q == TruthPtj3 || q == TruthPtj4
           || q == TruthPta1 || q == TruthPta2 || q == TruthPta3 || q == TruthPta4 || q == TruthPta5 || q == TruthPta6
           || q == TruthPt2b || q == TruthPtb1 || q == TruthPtb2 || q == TruthPtb1b2Asymmetry || q == TruthPtb1b2Fraction
           || q == TruthPtOWj1 || q == TruthPtOWj2
           || q == TruthPtParticleblSelected || q == TruthPtParticlebWhadSelected || q == TruthPtParticleWhadbbl
           || q == TruthEtaWhad || q == TruthEtaParticleWhad || q == TruthEtaParticleWhadOneJet || q == TruthEtaParticleWhadTwoJet
           || q == TruthEtaWlep || q == TruthEtaParticleWlep
           || q == TruthEta2l || q == TruthEta3l || q == TruthEta4l
           || q == TruthEtal1 || q == TruthEtal2 || q == TruthEtal3 || q == TruthEtal4
           || q == TruthEta2j || q == TruthEtaj1 || q == TruthEtaj2 || q == TruthEtaj3 || q == TruthEtaj4
           || q == TruthEta2b || q == TruthEtab1 || q == TruthEtab2
           || q == TruthEtaOWj1 || q == TruthEtaOWj2
           || q == TruthEtaParticleblSelected || q == TruthEtaParticlebWhadSelected || q == TruthEtaParticleWhadbbl
           || q == TruthRapidityWhad || q == TruthRapidityParticleWhad || q == TruthRapidityParticleWhadOneJet || q == TruthRapidityParticleWhadTwoJet
           || q == TruthRapidityWlep || q == TruthRapidityParticleWlep
           || q == TruthRapidityParticlebl || q == TruthRapidityParticlebWhad || q == TruthRapidityParticleWhadbbl
           || q == TruthPhiWhad || q == TruthPhiParticleWhad || q == TruthPhiWlep || q == TruthPhiParticleWlep
           || q == TruthPhi2l || q == TruthPhi3l || q == TruthPhi4l
           || q == TruthPhil1 || q == TruthPhil2 || q == TruthPhil3 || q == TruthPhil4
           || q == TruthPhi2j || q == TruthPhij1 || q == TruthPhij2 || q == TruthPhij3 || q == TruthPhij4
           || q == TruthPhi2b || q == TruthPhib1 || q == TruthPhib2
           || q == TruthPhiOWj1 || q == TruthPhiOWj2
           || q == TruthMET || q == TruthMETPhi
           || q == TruthMass2b || q == TruthMassb1l1 || q == TruthMassb2l1 || q == TruthMassalMax || q == TruthMassalMin || q == TruthMassblMax || q == TruthMassblMin
           || q == TruthMassblMinJetIndex || q == TruthMassblMinJetIndexDR
           || q == TruthMassParticleWhad || q == TruthMassParticleWhadOneJet || q == TruthMassParticleWhadTwoJet || q == TruthMassParticleWlep
           || q == TruthTransverseMass || q == TruthTransverseMassMET || q == TruthTransverseMassLep || q == TruthTransverseMassLepMET
           || q == TruthTransverseMassb1l1 || q == TruthTransverseMassb2l1 || q == TruthTransverseMassblMax || q == TruthTransverseMassblMin
           || q == TruthMassParticleblSelected || q == TruthMassParticlebWhadSelected
           || q == TruthMassParticleWhadbbl || q == TruthMinimaxParticleWhadbbl
           || q == TruthAMT2_2t
           || q == TruthDeltaR2b || q == TruthDeltaR2bl1
           || q == TruthDeltaRParticleblSelected || q == TruthDeltaRParticlebWhadSelected
           || q == NTruthLeptons || q == NTruthElectrons || q == NTruthMuons
           || q == NTruthJets || q == NTruthLightJets || q == NTruthBJets || q == NTruthBJetsHF || q == NTruthCJetsHF
           || q == TruthLabelj1 || q == TruthLabelj2 || q == TruthLabelb1 || q == TruthLabelb2 || q == TruthLabelWj1 || q == TruthLabelWj2
           || q == TruthLabelMassblMax || q == TruthLabelMassblMin || q == TruthLabelTransverseMassblMax || q == TruthLabelTransverseMassblMin
           || q == FlavourLabelj1 || q == FlavourLabelj2 || q == FlavourLabelb1 || q == FlavourLabelb2
           || q == FlavourLabelMassblMax || q == FlavourLabelMassblMin || q == FlavourLabelTransverseMassblMax || q == FlavourLabelTransverseMassblMin
           || q == TruthLabelTruthMassblMin || q == FlavourLabelTruthMassblMin
           || q == TruthWCandidate
           || q == TruthWeight || q == MCEventWeight || q == MCChannelNumber || q == MCRun
           || q == WWClassification || q == JetTruthClassification || q == BJetTruthClassification || q == JetFlavourClassification || q == BJetFlavourClassification
           || q == LeptonClassification || q == ElectronClassification || q == MuonClassification
           || q == TruthFlava1 || q == TruthFlava2 || q == TruthFlava3 || q == TruthFlava4 || q == TruthFlava5 || q == TruthFlava6 || q == TruthFlava7 || q == TruthFlava8 || q == TruthFlava9 || q == TruthFlava10
           || q == Pthc1 || q == Pthc2 
           || q == Etahc1 || q == Etahc2
           || q == Phihc1 || q == Phihc2 
           || q == Ehc1 || q == Ehc2 
           || q == GenFiltHT || q == GenFiltMET;
}

bool isLabelled(Type q)
{
    return q == WWClassification || q == JetTruthClassification || q == BJetTruthClassification || q == JetFlavourClassification || q == BJetFlavourClassification
           || q == TruthLabelj1 || q == TruthLabelj2 || q == TruthLabelb1 || q == TruthLabelb2 || q == TruthLabelWj1 || q == TruthLabelWj2
           || q == TruthLabelMassblMax || q == TruthLabelMassblMin || q == TruthLabelTransverseMassblMax || q == TruthLabelTransverseMassblMin
           || q == FlavourLabelj1 || q == FlavourLabelj2 || q == FlavourLabelb1 || q == FlavourLabelb2
           || q == FlavourLabelMassblMax || q == FlavourLabelMassblMin || q == FlavourLabelTransverseMassblMax || q == FlavourLabelTransverseMassblMin
           || q == TruthLabelTruthMassblMin || q == FlavourLabelTruthMassblMin
           || q == TruthFlava1 || q == TruthFlava2 || q == TruthFlava3 || q == TruthFlava4 || q == TruthFlava5 || q == TruthFlava6 || q == TruthFlava7 || q == TruthFlava8 || q == TruthFlava9 || q == TruthFlava10
           || q == LeptonClassification || q == ElectronClassification || q == MuonClassification;
}

Type toTruth(Type q)
{
    if (isTruth(q)) {
        return q;
    }

    switch (q) {
    case MET:
        return TruthMET;
    case Mass2b:
        return TruthMass2b;
    case Massb1l1:
        return TruthMassb1l1;
    case Massb2l1:
        return TruthMassb2l1;
    case MassalMax:
        return TruthMassalMax;
    case MassalMin:
        return TruthMassalMin;
    case MassblMax:
        return TruthMassblMax;
    case MassblMin:
        return TruthMassblMin;
    case MassblMinJetIndex:
        return TruthMassblMinJetIndex;
    case MassblMinJetIndexDR:
        return TruthMassblMinJetIndexDR;
    case MassblSelected:
        return TruthMassParticleblSelected;
    case MassbWhadSelected:
        return TruthMassParticlebWhadSelected;
    case MassWhadbbl:
        return TruthMassParticleWhadbbl;
    case MinimaxWhadbbl:
        return TruthMinimaxParticleWhadbbl;
    case MassWhad:
        return TruthMassWhad;
    case MassWhadForParticle:
        return TruthMassParticleWhad;
    case MassWhadForParticleOneJet:
        return TruthMassParticleWhadOneJet;
    case MassWhadForParticleTwoJet:
        return TruthMassParticleWhadTwoJet;
    case MassWlep:
        return TruthMassWlep;
    case MassWlepForParticle:
        return TruthMassParticleWlep;
    case TransverseMass:
        return TruthTransverseMass;
    case TransverseMassMET:
        return TruthTransverseMassMET;
    case TransverseMassLep:
        return TruthTransverseMassLep;
    case TransverseMassLepMET:
        return TruthTransverseMassLepMET;
    case TransverseMassb1l1:
        return TruthTransverseMassb1l1;
    case TransverseMassb2l1:
        return TruthTransverseMassb2l1;
    case TransverseMassblMax:
        return TruthTransverseMassblMax;
    case TransverseMassblMin:
        return TruthTransverseMassblMin;
    case aMT2_2t:
        return TruthAMT2_2t;
    case PtWhad:
        return TruthPtWhad;
    case PtWhadForParticle:
        return TruthPtParticleWhad;
    case PtWhadForParticleOneJet:
        return TruthPtParticleWhadOneJet;
    case PtWhadForParticleTwoJet:
        return TruthPtParticleWhadTwoJet;
    case PtWlep:
        return TruthPtWlep;
    case PtWlepForParticle:
        return TruthPtParticleWlep;
    case Pt2l:
        return TruthPt2l;
    case Pt3l:
        return TruthPt3l;
    case Pt4l:
        return TruthPt4l;
    case Ptl1:
        return TruthPtl1;
    case Ptl2:
        return TruthPtl2;
    case Ptl3:
        return TruthPtl3;
    case Ptl4:
        return TruthPtl4;
    case Pt2j:
        return TruthPt2j;
    case Pta1:
        return TruthPta1;
    case Pta2:
        return TruthPta2;
    case Pta3:
        return TruthPta3;
    case Pta4:
        return TruthPta4;
    case Pta5:
        return TruthPta5;
    case Pta6:
        return TruthPta6;
    case Ptj1:
        return TruthPtj1;
    case Ptj2:
        return TruthPtj2;
    case Ptj3:
        return TruthPtj3;
    case Ptj4:
        return TruthPtj4;
    case Pt2b:
        return TruthPt2b;
    case Ptb1:
        return TruthPtb1;
    case Ptb2:
        return TruthPtb2;
    case Ptb1b2Asymmetry:
        return TruthPtb1b2Asymmetry;
    case Ptb1b2Fraction:
        return TruthPtb1b2Fraction;
    case PtOWj1:
        return TruthPtOWj1;
    case PtOWj2:
        return TruthPtOWj2;
    case PtblSelected:
        return TruthPtParticleblSelected;
    case PtbWhadSelected:
        return TruthPtParticlebWhadSelected;
    case PtWhadbbl:
        return TruthPtParticleWhadbbl;
    case Etal1:
        return TruthEtal1;
    case EtaOWj1:
        return TruthEtaOWj1;
    case EtaOWj2:
        return TruthEtaOWj2;
    case EtablSelected:
        return TruthEtaParticleblSelected;
    case EtabWhadSelected:
        return TruthEtaParticlebWhadSelected;
    case EtaWhad:
        return TruthEtaWhad;
    case EtaWhadForParticle:
        return TruthEtaParticleWhad;
    case EtaWhadForParticleOneJet:
        return TruthEtaParticleWhadOneJet;
    case EtaWhadForParticleTwoJet:
        return TruthEtaParticleWhadTwoJet;
    case EtaWhadbbl:
        return TruthEtaParticleWhadbbl;
    case EtaWlep:
        return TruthEtaWlep;
    case EtaWlepForParticle:
        return TruthEtaParticleWlep;
    case Rapiditybl:
        return TruthRapidityParticlebl;
    case RapiditybWhad:
        return TruthRapidityParticlebWhad;
    case RapidityWhad:
        return TruthRapidityWhad;
    case RapidityWhadForParticle:
        return TruthRapidityParticleWhad;
    case RapidityWhadForParticleOneJet:
        return TruthRapidityParticleWhadOneJet;
    case RapidityWhadForParticleTwoJet:
        return TruthRapidityParticleWhadTwoJet;
    case RapidityWhadbbl:
        return TruthRapidityParticleWhadbbl;
    case RapidityWlep:
        return TruthRapidityWlep;
    case RapidityWlepForParticle:
        return TruthRapidityParticleWlep;
    case PhiOWj1:
        return TruthPhiOWj1;
    case PhiOWj2:
        return TruthPhiOWj2;
    case PhiWhad:
        return TruthPhiWhad;
    case PhiWhadForParticle:
        return TruthPhiParticleWhad;
    case PhiWlep:
        return TruthPhiWlep;
    case PhiWlepForParticle:
        return TruthPhiParticleWlep;
    case DeltaR2b:
        return TruthDeltaR2b;
    case DeltaR2bl1:
        return TruthDeltaR2bl1;
    case DeltaRblSelected:
        return TruthDeltaRParticleblSelected;
    case DeltaRbWhadSelected:
        return TruthDeltaRParticlebWhadSelected;
    case NLeptons:
        return NTruthLeptons;
    case NElectrons:
        return NTruthElectrons;
    case NMuons:
        return NTruthMuons;
    case NJets:
        return NTruthJets;
    case NLightJets:
        return NTruthLightJets;
    case NBJets:
        return NTruthBJets;
    case NJetsOutsideW:
        return TruthIgnored;
    default:
        break;
    }

    throw QuantityError("unknown truth " + name(q));
}

// NOLINTNEXTLINE(google-readability-function-size,readability-function-size)
Type type(const std::string &q)
{
    if (q == "Run" || q == "run") {
        return Run;
    }
    if (q == "Event" || q == "event") {
        return Event;
    }
    if (q == "EventWeight" || q == "eventWeight") {
        return EventWeight;
    }
    if (q == "TruthWeight" || q == "truthWeight") {
        return TruthWeight;
    }
    if (q == "MCEventWeight" || q == "mcEventWeight") {
        return MCEventWeight;
    }
    if (q == "MCChannelNumber" || q == "mcChannelNumber") {
        return MCChannelNumber;
    }
    if (q == "MCRun" || q == "mcRun") {
        return MCRun;
    }
    if (q == "Mass2l" || q == "mll") {
        return Mass2l;
    }
    if (q == "Mass2lOS1" || q == "mllOS1") {
        return Mass2lOS1;
    }
    if (q == "Mass2lOS2" || q == "mllOS2") {
        return Mass2lOS2;
    }
    if (q == "Mass2lOS3" || q == "mllOS3") {
        return Mass2lOS3;
    }
    if (q == "Mass2lOS4" || q == "mllOS4") {
        return Mass2lOS4;
    }
    if (q == "Mass2lSS1" || q == "mllSS1") {
        return Mass2lSS1;
    }
    if (q == "Mass2lSS2" || q == "mllSS2") {
        return Mass2lSS2;
    }
    if (q == "Mass2lSS3" || q == "mllSS3") {
        return Mass2lSS3;
    }
    if (q == "Mass2lSS4" || q == "mllSS4") {
        return Mass2lSS4;
    }
    if (q == "Mass3l" || q == "mlll") {
        return Mass3l;
    }
    if (q == "Mass4l" || q == "mllll") {
        return Mass4l;
    }
    if (q == "Mass5l" || q == "mlllll") {
        return Mass5l;
    }
    if (q == "Mass2j" || q == "mjj") {
        return Mass2j;
    }
    if (q == "Mass2b" || q == "mbb") {
        return Mass2b;
    }
    if (q == "Mass2a" || q == "maa") {
        return Mass2a;
    }
    if (q == "Mass2j2b" || q == "m2j2b") {
        return Mass2j2b;
    }
    if (q == "Mass2j2l" || q == "m2j2l") {
        return Mass2j2l;
    }
    if (q == "Mass2j1lMax" || q == "m2j1lmax") {
        return Mass2j1lMax;
    }
    if (q == "Mass2jl1" || q == "m2jl1" || q == "m2jll") {
        return Mass2jl1;
    }
    if (q == "Mass2jl2" || q == "m2jl2" || q == "m2jsl") {
        return Mass2jl2;
    }
    if (q == "Massb1l1" || q == "mb1l1") {
        return Massb1l1;
    }
    if (q == "Massb2l1" || q == "mb2l1") {
        return Massb2l1;
    }
    if (q == "MassalMax" || q == "malmax") {
        return MassalMax;
    }
    if (q == "MassalMin" || q == "malmin") {
        return MassalMin;
    }
    if (q == "MassblMax" || q == "mblmax") {
        return MassblMax;
    }
    if (q == "MassblMin" || q == "mblmin") {
        return MassblMin;
    }
    if (q == "MassblMinJetIndex" || q == "mblmin_jetindex") {
        return MassblMinJetIndex;
    }
    if (q == "MassblMinJetIndexDR" || q == "mblmin_jetindexdr") {
        return MassblMinJetIndexDR;
    }
    if (q == "Massbjj" || q == "mbjj") {
        return Massbjj;
    }
    if (q == "MassblSelected" || q == "mbl_selected") {
        return MassblSelected;
    }
    if (q == "MassbWhadSelected" || q == "mbwhad_selected") {
        return MassbWhadSelected;
    }
    if (q == "MassWhadbbl" || q == "mwhadbbl") {
        return MassWhadbbl;
    }
    if (q == "MinimaxWhadbbl" || q == "minimax_whadbbl") {
        return MinimaxWhadbbl;
    }
    if (q == "MassAvgOS" || q == "mavgOS") {
        return MassAvgOS;
    }
    if (q == "MassAvgSS" || q == "mavgSS") {
        return MassAvgSS;
    }
    if (q == "MassWhad" || q == "MassWhadForParticle" || q == "mwhad") {
        return MassWhadForParticle;
    }
    if (q == "MassWhadForParticleOneJet" || q == "mwhadonejet") {
        return MassWhadForParticleOneJet;
    }
    if (q == "MassWhadForParticleTwoJet" || q == "mwhadtwojet") {
        return MassWhadForParticleTwoJet;
    }
    if (q == "MassWlep" || q == "MassWlepForParticle" || q == "mwlep") {
        return MassWlepForParticle;
    }
    if (q == "MassTop" || q == "mtop") {
        return MassTop;
    }
    if (q == "MassH" || q == "massh") {
        return MassH;
    }
    if (q == "TransverseMass" || q == "mt") {
        return TransverseMass;
    }
    if (q == "TransverseMassMET" || q == "mtmet") {
        return TransverseMassMET;
    }
    if (q == "TransverseMassLep" || q == "mtlep") {
        return TransverseMassLep;
    }
    if (q == "TransverseMassLepMET" || q == "mtlepmet") {
        return TransverseMassLepMET;
    }
    if (q == "TransverseMassl1" || q == "mtl1") {
        return TransverseMassl1;
    }
    if (q == "TransverseMassl2" || q == "mtl2") {
        return TransverseMassl2;
    }
    if (q == "TransverseMassl3" || q == "mtl3") {
        return TransverseMassl3;
    }
    if (q == "TransverseMassl4" || q == "mtl4") {
        return TransverseMassl4;
    }
    if (q == "TransverseMassb1l1" || q == "mtb1l1") {
        return TransverseMassb1l1;
    }
    if (q == "TransverseMassb2l1" || q == "mtb2l1") {
        return TransverseMassb2l1;
    }
    if (q == "TransverseMassblMax" || q == "mtblmax") {
        return TransverseMassblMax;
    }
    if (q == "TransverseMassblMin" || q == "mtblmin") {
        return TransverseMassblMin;
    }
    if (q == "MT2_2l" || q == "mt2_2l") {
        return MT2_2l;
    }
    if (q == "aMT2_2t" || q == "amt2_2t") {
        return aMT2_2t;
    }
    if (q == "aplanarity" || q == "Aplanarity") {
        return Aplanarity;
    }
    if (q == "MassMinimax" || q == "minimax") {
        return MassMinimax;
    }
    if (q == "Mass2lMET" || q == "m2lmet") {
        return Mass2lMET;
    }
    if (q == "Mass3lMET" || q == "m3lmet") {
        return Mass3lMET;
    }
    if (q == "Mass4lMET" || q == "m4lmet") {
        return Mass4lMET;
    }
    if (q == "Mass5lMET" || q == "m5lmet") {
        return Mass5lMET;
    }
    if (q == "MET" || q == "met") {
        return MET;
    }
    if (q == "METPhi" || q == "metphi") {
        return METPhi;
    }
    if (q == "METPerpLep" || q == "metperplep") {
        return METPerpLep;
    }
    if (q == "METSigHT" || q == "metsight") {
        return METSigHT;
    }
    if (q == "METSig" || q == "metsig") {
        return METSig;
    }
    if (q == "METTermEl" || q == "mettermel") {
        return METTermEl;
    }
    if (q == "METTermMu" || q == "mettermmu") {
        return METTermMu;
    }
    if (q == "METTermPh" || q == "mettermph") {
        return METTermPh;
    }
    if (q == "MEMETTermJetT" || q == "mettermjet") {
        return METTermJet;
    }
    if (q == "METTermSoft" || q == "mettermsoft") {
        return METTermSoft;
    }
    if (q == "METTight" || q == "mettight") {
        return METTight;
    }
    if (q == "METLoose" || q == "metloose") {
        return METLoose;
    }
    if (q == "METStrictlyLoose" || q == "metstrictlyloose") {
        return METStrictlyLoose;
    }
    if (q == "Ht" || q == "ht") {
        return Ht;
    }
    if (q == "HtMET" || q == "htmet") {
        return HtMET;
    }
    if (q == "HtLep" || q == "htlep") {
        return HtLep;
    }
    if (q == "HtLepMET" || q == "htlepmet") {
        return HtLepMET;
    }
    if (q == "HtLep2j" || q == "htlep2j") {
        return HtLep2j;
    }
    if (q == "HtLep2jMET" || q == "htlep2jmet") {
        return HtLep2jMET;
    }
    if (q == "HtLep2b" || q == "htlep2b") {
        return HtLep2b;
    }
    if (q == "HtLep2bMET" || q == "htlep2bmet") {
        return HtLep2bMET;
    }
    if (q == "HtJets" || q == "htjets") {
        return HtJets;
    }
    if (q == "HtLightJets" || q == "htlightjets") {
        return HtLightJets;
    }
    if (q == "HtBJets" || q == "htbjets") {
        return HtBJets;
    }
    if (q == "Ht2l" || q == "ht2l") {
        return Ht2l;
    }
    if (q == "Ht2lOS1" || q == "ht2lOS1") {
        return Ht2lOS1;
    }
    if (q == "Ht2lOS2" || q == "ht2lOS2") {
        return Ht2lOS2;
    }
    if (q == "Ht2lSS1" || q == "ht2lSS1") {
        return Ht2lSS1;
    }
    if (q == "Ht2lSS2" || q == "ht2lSS2") {
        return Ht2lSS2;
    }
    if (q == "Ht2j" || q == "ht2j") {
        return Ht2j;
    }
    if (q == "Ht2b" || q == "ht2b") {
        return Ht2b;
    }
    if (q == "PtWbWb" || q == "ptWbWb") {
        return PtWbWb;
    }
    if (q == "PtWbWbNoMET" || q == "ptWbWbNoMET") {
        return PtWbWbNoMET;
    }
    if (q == "Pt2l" || q == "pt2l") {
        return Pt2l;
    }
    if (q == "Pt3l" || q == "pt3l") {
        return Pt3l;
    }
    if (q == "Pt4l" || q == "pt4l") {
        return Pt4l;
    }
    if (q == "Ptl1" || q == "ptl1") {
        return Ptl1;
    }
    if (q == "Ptl2" || q == "ptl2") {
        return Ptl2;
    }
    if (q == "Ptl3" || q == "ptl3") {
        return Ptl3;
    }
    if (q == "Ptl4" || q == "ptl4") {
        return Ptl4;
    }
    if (q == "Pt2lOS1" || q == "pt2lOS1") {
        return Pt2lOS1;
    }
    if (q == "Pt2lOS2" || q == "pt2lOS2") {
        return Pt2lOS2;
    }
    if (q == "Pt2lSS1" || q == "pt2lSS1") {
        return Pt2lSS1;
    }
    if (q == "Pt2lSS2" || q == "pt2lSS2") {
        return Pt2lSS2;
    }
    if (q == "Pt2j" || q == "pt2j") {
        return Pt2j;
    }    
    if (q == "Pta1" || q == "pta1") {
        return Pta1;
    }
    if (q == "Pta2" || q == "pta2") {
        return Pta2;
    }
    if (q == "Pta3" || q == "pta3") {
        return Pta3;
    }
    if (q == "Pta4" || q == "pta4") {
        return Pta4;
    }
    if (q == "Pta5" || q == "pta5") {
        return Pta5;
    }
    if (q == "Pta6" || q == "pta6") {
        return Pta6;
    }
    if (q == "Pta7" || q == "pta7") {
        return Pta7;
    }
    if (q == "Pta8" || q == "pta8") {
        return Pta8;
    }
    if (q == "Pta9" || q == "pta9") {
        return Pta9;
    }
    if (q == "Pta10" || q == "pta10") {
        return Pta10;
    }
    if (q == "Etaa1" || q == "etaa1") {
        return Etaa1;
    }
    if (q == "Etaa2" || q == "etaa2") {
        return Etaa2;
    }
    if (q == "Etaa3" || q == "etaa3") {
        return Etaa3;
    }
    if (q == "Etaa4" || q == "etaa4") {
        return Etaa4;
    }
    if (q == "Etaa5" || q == "etaa5") {
        return Etaa5;
    }
    if (q == "Etaa6" || q == "etaa6") {
        return Etaa6;
    }
    if (q == "Etaa7" || q == "etaa7") {
        return Etaa7;
    }
    if (q == "Etaa8" || q == "etaa8") {
        return Etaa8;
    }
    if (q == "Etaa9" || q == "etaa9") {
        return Etaa9;
    }
    if (q == "Etaa10" || q == "etaa10") {
        return Etaa10;
    }
    if (q == "Phia1" || q == "phia1") {
        return Phia1;
    }
    if (q == "Phia2" || q == "phia2") {
        return Phia2;
    }
    if (q == "Phia3" || q == "phia3") {
        return Phia3;
    }
    if (q == "Phia4" || q == "phia4") {
        return Phia4;
    }
    if (q == "Phia5" || q == "phia5") {
        return Phia5;
    }
    if (q == "Phia6" || q == "phia6") {
        return Phia6;
    }
    if (q == "Phia7" || q == "phia7") {
        return Phia7;
    }
    if (q == "Phia8" || q == "phia8") {
        return Phia8;
    }
    if (q == "Phia9" || q == "phia9") {
        return Phia9;
    }
    if (q == "Phia10" || q == "phia10") {
        return Phia10;
    }
    if (q == "Ea1" || q == "ea1") {
        return Ea1;
    }
    if (q == "Ea2" || q == "ea2") {
        return Ea2;
    }
    if (q == "Ea3" || q == "ea3") {
        return Ea3;
    }
    if (q == "Ea4" || q == "ea4") {
        return Ea4;
    }
    if (q == "Ea5" || q == "ea5") {
        return Ea5;
    }
    if (q == "Ea6" || q == "ea6") {
        return Ea6;
    }
    if (q == "Ea7" || q == "ea7") {
        return Ea7;
    }
    if (q == "Ea8" || q == "ea8") {
        return Ea8;
    }
    if (q == "Ea9" || q == "ea9") {
        return Ea9;
    }
    if (q == "Ea10" || q == "ea10") {
        return Ea10;
    } 
    if (q == "Pthc1" || q == "pthc1") {
        return Pthc1;
    }
    if (q == "Pthc2" || q == "pthc2") {
        return Pthc2;
    }     
    if (q == "Etahc1" || q == "etahc1") {
        return Etahc1;
    }
    if (q == "Etahc2" || q == "etahc2") {
        return Etahc2;
    }    
    if (q == "Phihc1" || q == "phihc1") {
        return Phihc1;
    }
    if (q == "Phihc2" || q == "phihc2") {
        return Phihc2;
    }    
    if (q == "Ehc1" || q == "ehc1") {
        return Ehc1;
    }
    if (q == "Ehc2" || q == "ehc2") {
        return Ehc2;
    }    
    if (q == "Ptj1" || q == "ptj1") {
        return Ptj1;
    }
    if (q == "Ptj2" || q == "ptj2") {
        return Ptj2;
    }
    if (q == "Ptj3" || q == "ptj3") {
        return Ptj3;
    }
    if (q == "Ptj4" || q == "ptj4") {
        return Ptj4;
    }
    if (q == "Pt2b" || q == "pt2b") {
        return Pt2b;
    }
    if (q == "Ptb1" || q == "ptb1") {
        return Ptb1;
    }
    if (q == "Ptb2" || q == "ptb2") {
        return Ptb2;
    }
    if (q == "Ptb1b2Asymmetry" || q == "ptb1b2asymmetry") {
        return Ptb1b2Asymmetry;
    }
    if (q == "Ptb1b2Fraction" || q == "ptb1b2fraction") {
        return Ptb1b2Fraction;
    }
    if (q == "PtOWj1" || q == "ptOWj1") {
        return PtOWj1;
    }
    if (q == "PtOWj2" || q == "ptOWj2") {
        return PtOWj2;
    }
    if (q == "Ptbjj" || q == "ptbjj") {
        return Ptbjj;
    }
    if (q == "PtblSelected" || q == "ptbl_selected") {
        return PtblSelected;
    }
    if (q == "PtbWhadSelected" || q == "ptbwhad_selected") {
        return PtbWhadSelected;
    }
    if (q == "PtWhadbbl" || q == "ptwhadbbl") {
        return PtWhadbbl;
    }
    if (q == "PtWhad" || q == "ptwhad") {
        return PtWhad;
    }
    if (q == "PtWlep" || q == "ptwlep") {
        return PtWlep;
    }
    if (q == "PtWj1" || q == "ptwj1") {
        return PtWj1;
    }
    if (q == "PtWj2" || q == "ptwj2") {
        return PtWj2;
    }
    if (q == "PtTop" || q == "pttop") {
        return PtTop;
    }
    if (q == "PtH" || q == "pth") {
        return PtH;
    }
    if (q == "PtHj1" || q == "pthj1") {
        return PtHj1;
    }
    if (q == "PtHj2" || q == "pthj2") {
        return PtHj2;
    }
    if (q == "Ptph1" || q == "ptph1") {
        return Ptph1;
    }
    if (q == "PtTight" || q == "pt_tight") {
        return PtTight;
    }
    if (q == "PtLoose" || q == "pt_loose") {
        return PtLoose;
    }
    if (q == "PtStrictlyLoose" || q == "pt_strictlyloose") {
        return PtStrictlyLoose;
    }
    if (q == "PtResMuon" || q == "ptresmuon") {
        return PtResMuon;
    }
    if (q == "PtLep" || q == "ptlep") {
        return PtLep;
    }
    if (q == "Eta2l" || q == "eta2l") {
        return Eta2l;
    }
    if (q == "Eta3l" || q == "eta3l") {
        return Eta3l;
    }
    if (q == "Eta4l" || q == "eta4l") {
        return Eta4l;
    }
    if (q == "Etal1" || q == "etal1") {
        return Etal1;
    }
    if (q == "Etal2" || q == "etal2") {
        return Etal2;
    }
    if (q == "Etal3" || q == "etal3") {
        return Etal3;
    }
    if (q == "Etal4" || q == "etal4") {
        return Etal4;
    }
    if (q == "Eta2j" || q == "eta2j") {
        return Eta2j;
    }
    if (q == "Etaj1" || q == "etaj1") {
        return Etaj1;
    }
    if (q == "Etaj2" || q == "etaj2") {
        return Etaj2;
    }
    if (q == "Etaj3" || q == "etaj3") {
        return Etaj3;
    }
    if (q == "Etaj4" || q == "etaj4") {
        return Etaj4;
    }
    if (q == "Eta2b" || q == "eta2b") {
        return Eta2b;
    }
    if (q == "Etab1" || q == "etab1") {
        return Etab1;
    }
    if (q == "Etab2" || q == "etab2") {
        return Etab2;
    }
    if (q == "EtaOWj1" || q == "etaOWj1") {
        return EtaOWj1;
    }
    if (q == "EtaOWj2" || q == "etaOWj2") {
        return EtaOWj2;
    }
    if (q == "EtablSelected" || q == "etabl_selected") {
        return EtablSelected;
    }
    if (q == "EtabWhadSelected" || q == "etabwhad_selected") {
        return EtabWhadSelected;
    }
    if (q == "EtaWhadbbl" || q == "etawhadbbl") {
        return EtaWhadbbl;
    }
    if (q == "EtaWhad" || q == "etawhad") {
        return EtaWhad;
    }
    if (q == "EtaWlep" || q == "etawlep") {
        return EtaWlep;
    }
    if (q == "EtaWj1" || q == "etawj1") {
        return EtaWj1;
    }
    if (q == "EtaWj2" || q == "etawj2") {
        return EtaWj2;
    }
    if (q == "EtaTop" || q == "etatop") {
        return EtaTop;
    }
    if (q == "Etaph1" || q == "etaph1") {
        return Etaph1;
    }
    if (q == "EtaTight" || q == "eta_tight") {
        return EtaTight;
    }
    if (q == "EtaLoose" || q == "eta_loose") {
        return EtaLoose;
    }
    if (q == "EtaStrictlyLoose" || q == "eta_strictlyloose") {
        return EtaStrictlyLoose;
    }
    if (q == "EtaCCTight" || q == "eta_caloCluster_tight") {
        return EtaCCTight;
    }
    if (q == "EtaCCLoose" || q == "eta_caloCluster_loose") {
        return EtaCCLoose;
    }
    if (q == "EtaCCStrictlyLoose" || q == "eta_caloCluster_strictlyloose") {
        return EtaCCStrictlyLoose;
    }
    if (q == "Rapiditybl" || q == "rapidityabl") {
        return Rapiditybl;
    }
    if (q == "RapiditybWhad" || q == "rapiditybwhad") {
        return RapiditybWhad;
    }
    if (q == "RapidityWhadbbl" || q == "rapiditywhadbbl") {
        return RapidityWhadbbl;
    }
    if (q == "RapidityWhad" || q == "rapiditywhad") {
        return RapidityWhad;
    }
    if (q == "RapidityWlep" || q == "rapiditywlep") {
        return RapidityWlep;
    }
    if (q == "Phi2l" || q == "phi2l") {
        return Phi2l;
    }
    if (q == "Phi3l" || q == "phi3l") {
        return Phi3l;
    }
    if (q == "Phi4l" || q == "phi4l") {
        return Phi4l;
    }
    if (q == "Phil1" || q == "phil1") {
        return Phil1;
    }
    if (q == "Phil2" || q == "phil2") {
        return Phil2;
    }
    if (q == "Phil3" || q == "phil3") {
        return Phil3;
    }
    if (q == "Phil4" || q == "phil4") {
        return Phil4;
    }
    if (q == "Phi2j" || q == "phi2j") {
        return Phi2j;
    }
    if (q == "Phij1" || q == "phij1") {
        return Phij1;
    }
    if (q == "Phij2" || q == "phij2") {
        return Phij2;
    }
    if (q == "Phij3" || q == "phij3") {
        return Phij4;
    }
    if (q == "Phij4" || q == "phij4") {
        return Phij4;
    }
    if (q == "Phi2b" || q == "phi2b") {
        return Phi2b;
    }
    if (q == "Phib1" || q == "phib1") {
        return Phib1;
    }
    if (q == "Phib2" || q == "phib2") {
        return Phib2;
    }
    if (q == "PhiOWj1" || q == "phiOWj1") {
        return PhiOWj1;
    }
    if (q == "PhiOWj2" || q == "phiOWj2") {
        return PhiOWj2;
    }
    if (q == "PhiWhad" || q == "phiwhad") {
        return PhiWhad;
    }
    if (q == "PhiWlep" || q == "phiwlep") {
        return PhiWlep;
    }
    if (q == "PhiWj1" || q == "phiwj1") {
        return PhiWj1;
    }
    if (q == "PhiWj2" || q == "phiwj2") {
        return PhiWj2;
    }
    if (q == "PhiTop" || q == "phitop") {
        return PhiTop;
    }
    if (q == "Phiph1" || q == "phiph1") {
        return Phiph1;
    }
    if (q == "DeltaEta2l12" || q == "deta2l12") {
        return DeltaEta2l12;
    }
    if (q == "DeltaEta2l13" || q == "deta2l13") {
        return DeltaEta2l13;
    }
    if (q == "DeltaEta2l23" || q == "deta2l23") {
        return DeltaEta2l23;
    }
    if (q == "DeltaPhi2l12" || q == "dphi2l12") {
        return DeltaPhi2l12;
    }
    if (q == "DeltaPhi2l13" || q == "dphi2l13") {
        return DeltaPhi2l13;
    }
    if (q == "DeltaPhi2l23" || q == "dphi2l23") {
        return DeltaPhi2l23;
    }
    if (q == "DeltaEta2j" || q == "deta2j") {
        return DeltaEta2j;
    }
    if (q == "DeltaPhi2j" || q == "dphi2j") {
        return DeltaPhi2j;
    }
    if (q == "DeltaPhij1l1" || q == "dphij1l1") {
        return DeltaPhij1l1;
    }
    if (q == "DeltaR2l12" || q == "dR2l12") {
        return DeltaR2l12;
    }
    if (q == "DeltaR2l13" || q == "dR2l13") {
        return DeltaR2l13;
    }
    if (q == "DeltaR2l23" || q == "dR2l23") {
        return DeltaR2l23;
    }
    if (q == "DeltaR2j" || q == "dR2j") {
        return DeltaR2j;
    }
    if (q == "DeltaR2jCl" || q == "dR2jcl") {
        return DeltaR2jCl;
    }
    if (q == "DeltaRj1Cl" || q == "dRj1cl") {
        return DeltaRj1Cl;
    }
    if (q == "DeltaRj2Cl" || q == "dRj2cl") {
        return DeltaRj2Cl;
    }
    if (q == "DeltaR2jW" || q == "dR2jW") {
        return DeltaR2jW;
    }
    if (q == "DeltaR2jTop" || q == "dR2jtop") {
        return DeltaR2jTop;
    }
    if (q == "DeltaR2jH" || q == "dR2jh") {
        return DeltaR2jH;
    }
    if (q == "DeltaR2b" || q == "dR2b") {
        return DeltaR2b;
    }
    if (q == "DeltaR2bl1" || q == "dR2bl1") {
        return DeltaR2bl1;
    }
    if (q == "DeltaRb1l1" || q == "dRb1l1") {
        return DeltaRb1l1;
    }
    if (q == "DeltaRb2l1" || q == "dRb2l1") {
        return DeltaRb2l1;
    }
    if (q == "DeltaRblC" || q == "dRblC") {
        return DeltaRblC;
    }
    if (q == "DeltaRbjj" || q == "dRbjj") {
        return DeltaRbjj;
    }
    if (q == "DeltaRblSelected" || q == "dRbl_selected") {
        return DeltaRblSelected;
    }
    if (q == "DeltaRbWhadSelected" || q == "dRbwhad_selected") {
        return DeltaRbWhadSelected;
    }
    if (q == "DeltaR2lOS1" || q == "dR2lOS1") {
        return DeltaR2lOS1;
    }
    if (q == "DeltaR2lOS2" || q == "dR2lOS2") {
        return DeltaR2lOS2;
    }
    if (q == "DeltaR2lSS1" || q == "dR2lSS1") {
        return DeltaR2lSS1;
    }
    if (q == "DeltaR2lSS2" || q == "dR2lSS2") {
        return DeltaR2lSS2;
    }
    if (q == "DeltaPhiMET2l" || q == "dphimet2l") {
        return DeltaPhiMET2l;
    }
    if (q == "DeltaPhiMET3l" || q == "dphimet3l") {
        return DeltaPhiMET3l;
    }
    if (q == "DeltaPhiMET4l" || q == "dphimet4l") {
        return DeltaPhiMET4l;
    }
    if (q == "DeltaPhiMETl1" || q == "dphimetl1") {
        return DeltaPhiMETl1;
    }
    if (q == "DeltaPhiMETl2" || q == "dphimetl2") {
        return DeltaPhiMETl2;
    }
    if (q == "DeltaPhiMETl3" || q == "dphimetl3") {
        return DeltaPhiMETl3;
    }
    if (q == "DeltaPhiMETl4" || q == "dphimetl4") {
        return DeltaPhiMETl4;
    }
    if (q == "DeltaPhiMETCl" || q == "dphimetcl") {
        return DeltaPhiMETCl;
    }
    if (q == "DeltaPhiMET2j" || q == "dphimet2j") {
        return DeltaPhiMET2j;
    }
    if (q == "DeltaPhiMETa1" || q == "dphimeta1") {
        return DeltaPhiMETa1;
    }
    if (q == "DeltaPhiMETa2" || q == "dphimeta2") {
        return DeltaPhiMETa2;
    }
    if (q == "DeltaPhiMETa3" || q == "dphimeta3") {
        return DeltaPhiMETa3;
    }
    if (q == "DeltaPhiMETa4" || q == "dphimeta4") {
        return DeltaPhiMETa4;
    }
    if (q == "CharmQuantileHj1" || q == "charmQuantileHj1") {
        return CharmQuantileHj1;
    }
    if (q == "CharmQuantileHj2" || q == "charmQuantileHj2") {
        return CharmQuantileHj2;
    }
    if (q == "FlavourLabelj1" || q == "flavour_label_j1") {
        return FlavourLabelj1;
    }
    if (q == "FlavourLabelj2" || q == "flavour_label_j2") {
        return FlavourLabelj2;
    }
    if (q == "FlavourLabelb1" || q == "flavour_label_b1") {
        return FlavourLabelb1;
    }
    if (q == "FlavourLabelb2" || q == "flavour_label_b2") {
        return FlavourLabelb2;
    }
    if (q == "FlavourLabelMassblMax" || q == "flavour_label_mblmax") {
        return FlavourLabelMassblMax;
    }
    if (q == "FlavourLabelMassblMin" || q == "flavour_label_mblmin") {
        return FlavourLabelMassblMin;
    }
    if (q == "FlavourLabelTransverseMassblMax" || q == "flavour_label_mtblmax") {
        return FlavourLabelTransverseMassblMax;
    }
    if (q == "FlavourLabelTransverseMassblMin" || q == "flavour_label_mtblmin") {
        return FlavourLabelTransverseMassblMin;
    }
    if (q == "TruthLabelj1" || q == "truth_label_j1") {
        return TruthLabelj1;
    }
    if (q == "TruthLabelj2" || q == "truth_label_j2") {
        return TruthLabelj2;
    }
    if (q == "TruthLabelb1" || q == "truth_label_b1") {
        return TruthLabelb1;
    }
    if (q == "TruthLabelb2" || q == "truth_label_b2") {
        return TruthLabelb2;
    }
    if (q == "TruthLabelWj1" || q == "truth_label_wj1") {
        return TruthLabelWj1;
    }
    if (q == "TruthLabelWj2" || q == "truth_label_wj2") {
        return TruthLabelWj2;
    }
    if (q == "TruthLabelMassblMax" || q == "truth_label_mblmax") {
        return TruthLabelMassblMax;
    }
    if (q == "TruthLabelMassblMin" || q == "truth_label_mblmin") {
        return TruthLabelMassblMin;
    }
    if (q == "TruthLabelTruthMassblMin" || q == "truth_label_truth_mblmin") {
        return TruthLabelTruthMassblMin;
    }
    if (q == "FlavourLabelTruthMassblMin" || q == "flavour_label_truth_mblmin") {
        return FlavourLabelTruthMassblMin;
    }
    if (q == "TruthLabelTransverseMassblMax" || q == "truth_label_mtblmax") {
        return TruthLabelTransverseMassblMax;
    }
    if (q == "TruthLabelTransverseMassblMin" || q == "truth_label_mtblmin") {
        return TruthLabelTransverseMassblMin;
    }
    if (q == "TruthWCandidate" || q == "truthwcandidate") {
        return TruthWCandidate;
    }
    if (q == "TruthPtWhad" || q == "truth_ptwhad") {
        return TruthPtWhad;
    }
    if (q == "TruthPtParticleWhad" || q == "truth_pt_particlewhad") {
        return TruthPtParticleWhad;
    }
    if (q == "TruthPtParticleWhadOneJet" || q == "truth_pt_particlewhadonejet") {
        return TruthPtParticleWhadOneJet;
    }
    if (q == "TruthPtParticleWhadTwoJet" || q == "truth_pt_particlewhadtwojet") {
        return TruthPtParticleWhadTwoJet;
    }
    if (q == "TruthPtWlep" || q == "truth_ptwlep") {
        return TruthPtWlep;
    }
    if (q == "TruthPtParticleWlep" || q == "truth_pt_particlewlep") {
        return TruthPtParticleWlep;
    }
    if (q == "TruthPt2l" || q == "truth_pt2l") {
        return TruthPt2l;
    }
    if (q == "TruthPt3l" || q == "truth_pt3l") {
        return TruthPt3l;
    }
    if (q == "TruthPt4l" || q == "truth_pt4l") {
        return TruthPt4l;
    }
    if (q == "TruthPtl1" || q == "truth_ptl1") {
        return TruthPtl1;
    }
    if (q == "TruthPtl2" || q == "truth_ptl2") {
        return TruthPtl2;
    }
    if (q == "TruthPtl3" || q == "truth_ptl3") {
        return TruthPtl3;
    }
    if (q == "TruthPtl4" || q == "truth_ptl4") {
        return TruthPtl4;
    }
    if (q == "TruthPt2j" || q == "truth_pt2j") {
        return TruthPt2j;
    }
    if (q == "TruthPta1" || q == "truth_pta1") {
        return TruthPta1;
    }
    if (q == "TruthPta2" || q == "truth_pta2") {
        return TruthPta2;
    }
    if (q == "TruthPta3" || q == "truth_pta3") {
        return TruthPta3;
    }
    if (q == "TruthPta4" || q == "truth_pta4") {
        return TruthPta4;
    }
    if (q == "TruthPta5" || q == "truth_pta5") {
        return TruthPta5;
    }
    if (q == "TruthPta6" || q == "truth_pta6") {
        return TruthPta6;
    }
    if (q == "TruthPtj1" || q == "truth_ptj1") {
        return TruthPtj1;
    }
    if (q == "TruthPtj2" || q == "truth_ptj2") {
        return TruthPtj2;
    }
    if (q == "TruthPtj3" || q == "truth_ptj3") {
        return TruthPtj3;
    }
    if (q == "TruthPtj4" || q == "truth_ptj4") {
        return TruthPtj4;
    }
    if (q == "TruthPt2b" || q == "truth_pt2b") {
        return TruthPt2b;
    }
    if (q == "TruthPtb1" || q == "truth_ptb1") {
        return TruthPtb1;
    }
    if (q == "TruthPtb2" || q == "truth_ptb2") {
        return TruthPtb2;
    }
    if (q == "TruthPtOWj1" || q == "truth_ptOWj1") {
        return TruthPtOWj1;
    }
    if (q == "TruthPtOWj2" || q == "truth_ptOWj2") {
        return TruthPtOWj2;
    }
    if (q == "TruthPtb1b2Asymmetry" || q == "truth_ptb1b2asymmetry") {
        return TruthPtb1b2Asymmetry;
    }
    if (q == "TruthPtb1b2Fraction" || q == "truth_ptb1b2fraction") {
        return TruthPtb1b2Fraction;
    }
    if (q == "TruthPtParticleblSelected" || q == "truth_pt_particlebl") {
        return TruthPtParticleblSelected;
    }
    if (q == "TruthPtParticlebWhadSelected" || q == "truth_pt_particlebwhad") {
        return TruthPtParticlebWhadSelected;
    }
    if (q == "TruthPtParticleWhadbbl" || q == "truth_pt_particlewhadbbl") {
        return TruthPtParticleWhadbbl;
    }
    if (q == "TruthEtaWhad" || q == "truth_etawhad") {
        return TruthEtaWhad;
    }
    if (q == "TruthEtaParticleWhad" || q == "truth_eta_particlewhad") {
        return TruthEtaParticleWhad;
    }
    if (q == "TruthEtaParticleWhadOneJet" || q == "truth_eta_particlewhadonejet") {
        return TruthEtaParticleWhadOneJet;
    }
    if (q == "TruthEtaParticleWhadTwoJet" || q == "truth_eta_particlewhadtwojet") {
        return TruthEtaParticleWhadTwoJet;
    }
    if (q == "TruthEtaWlep" || q == "truth_etawlep") {
        return TruthEtaWlep;
    }
    if (q == "TruthEtaParticleWlep" || q == "truth_eta_particlewlep") {
        return TruthEtaParticleWlep;
    }
    if (q == "TruthEta2l" || q == "truth_eta2l") {
        return TruthEta2l;
    }
    if (q == "TruthEta3l" || q == "truth_eta3l") {
        return TruthEta3l;
    }
    if (q == "TruthEta4l" || q == "truth_eta4l") {
        return TruthEta4l;
    }
    if (q == "TruthEtal1" || q == "truth_etal1") {
        return TruthEtal1;
    }
    if (q == "TruthEtal2" || q == "truth_etal2") {
        return TruthEtal2;
    }
    if (q == "TruthEtal3" || q == "truth_etal3") {
        return TruthEtal3;
    }
    if (q == "TruthEtal4" || q == "truth_etal4") {
        return TruthEtal4;
    }
    if (q == "TruthEta2j" || q == "truth_eta2j") {
        return TruthEta2j;
    }
    if (q == "TruthEtaj1" || q == "truth_etaj1") {
        return TruthEtaj1;
    }
    if (q == "TruthEtaj2" || q == "truth_etaj2") {
        return TruthEtaj2;
    }
    if (q == "TruthEtaj3" || q == "truth_etaj3") {
        return TruthEtaj3;
    }
    if (q == "TruthEtaj4" || q == "truth_etaj4") {
        return TruthEtaj4;
    }
    if (q == "TruthEta2b" || q == "truth_eta2b") {
        return TruthEta2b;
    }
    if (q == "TruthEtab1" || q == "truth_etab1") {
        return TruthEtab1;
    }
    if (q == "TruthEtab2" || q == "truth_etab2") {
        return TruthEtab2;
    }
    if (q == "TruthEtaOWj1" || q == "truth_etaOWj1") {
        return TruthEtaOWj1;
    }
    if (q == "TruthEtaOWj2" || q == "truth_etaOWj2") {
        return TruthEtaOWj2;
    }
    if (q == "TruthEtaParticleblSelected" || q == "truth_eta_particlebl") {
        return TruthEtaParticleblSelected;
    }
    if (q == "TruthEtaParticlebWhadSelected" || q == "truth_eta_particlebwhad") {
        return TruthEtaParticlebWhadSelected;
    }
    if (q == "TruthEtaParticleWhadbbl" || q == "truth_eta_particlewhadbbl") {
        return TruthEtaParticleWhadbbl;
    }
    if (q == "TruthRapidityWhad" || q == "truth_rapiditywhad") {
        return TruthRapidityWhad;
    }
    if (q == "TruthRapidityParticleWhad" || q == "truth_rapidity_particlewhad") {
        return TruthRapidityParticleWhad;
    }
    if (q == "TruthRapidityParticleWhadOneJet" || q == "truth_rapidity_particlewhadonejet") {
        return TruthRapidityParticleWhadOneJet;
    }
    if (q == "TruthRapidityParticleWhadTwoJet" || q == "truth_rapidity_particlewhadtwojet") {
        return TruthRapidityParticleWhadTwoJet;
    }
    if (q == "TruthRapidityWlep" || q == "truth_rapiditywlep") {
        return TruthRapidityWlep;
    }
    if (q == "TruthRapidityParticleWlep" || q == "truth_rapidity_particlewlep") {
        return TruthRapidityParticleWlep;
    }
    if (q == "TruthRapidityParticlebl" || q == "truth_rapidity_particlebl") {
        return TruthRapidityParticlebl;
    }
    if (q == "TruthRapidityParticlebWhad" || q == "truth_rapidity_particlebwhad") {
        return TruthRapidityParticlebWhad;
    }
    if (q == "TruthRapidityParticleWhadbbl" || q == "truth_rapidity_particlewhadbbl") {
        return TruthRapidityParticleWhadbbl;
    }
    if (q == "TruthPhiWhad" || q == "truth_phiwhad") {
        return TruthPhiWhad;
    }
    if (q == "TruthPhiParticleWhad" || q == "truth_phi_particlewhad") {
        return TruthPhiParticleWhad;
    }
    if (q == "TruthPhiWlep" || q == "truth_phiwlep") {
        return TruthPhiWlep;
    }
    if (q == "TruthPhiParticleWlep" || q == "truth_phi_particlewlep") {
        return TruthPhiParticleWlep;
    }
    if (q == "TruthPhi2l" || q == "truth_phi2l") {
        return TruthPhi2l;
    }
    if (q == "TruthPhi3l" || q == "truth_phi3l") {
        return TruthPhi3l;
    }
    if (q == "TruthPhi4l" || q == "truth_phi4l") {
        return TruthPhi4l;
    }
    if (q == "TruthPhil1" || q == "truth_phil1") {
        return TruthPhil1;
    }
    if (q == "TruthPhil2" || q == "truth_phil2") {
        return TruthPhil2;
    }
    if (q == "TruthPhil3" || q == "truth_phil3") {
        return TruthPhil3;
    }
    if (q == "TruthPhil4" || q == "truth_phil4") {
        return TruthPhil4;
    }
    if (q == "TruthPhi2j" || q == "truth_phi2j") {
        return TruthPhi2j;
    }
    if (q == "TruthPhij1" || q == "truth_phij1") {
        return TruthPhij1;
    }
    if (q == "TruthPhij2" || q == "truth_phij2") {
        return TruthPhij2;
    }
    if (q == "TruthPhij3" || q == "truth_phij3") {
        return TruthPhij4;
    }
    if (q == "TruthPhij4" || q == "truth_phij4") {
        return TruthPhij4;
    }
    if (q == "TruthPhi2b" || q == "truth_phi2b") {
        return TruthPhi2b;
    }
    if (q == "TruthPhib1" || q == "truth_phib1") {
        return TruthPhib1;
    }
    if (q == "TruthPhib2" || q == "truth_phib2") {
        return TruthPhib2;
    }
    if (q == "TruthPhiOWj1" || q == "truth_phiOWj1") {
        return TruthPhiOWj1;
    }
    if (q == "TruthPhiOWj2" || q == "truth_phiOWj2") {
        return TruthPhiOWj2;
    }
    if (q == "TruthMET" || q == "truth_met") {
        return TruthMET;
    }
    if (q == "TruthMETPhi" || q == "truth_metphi") {
        return TruthMETPhi;
    }
    if (q == "TruthMass2b" || q == "truth_mbb") {
        return TruthMass2b;
    }
    if (q == "TruthMassb1l1" || q == "truth_mb1l1") {
        return TruthMassb1l1;
    }
    if (q == "TruthMassb2l1" || q == "truth_mb2l1") {
        return TruthMassb2l1;
    }
    if (q == "TruthMassalMax" || q == "truth_malmax") {
        return TruthMassalMax;
    }
    if (q == "TruthMassalMin" || q == "truth_malmin") {
        return TruthMassalMin;
    }
    if (q == "TruthMassblMax" || q == "truth_mblmax") {
        return TruthMassblMax;
    }
    if (q == "TruthMassblMin" || q == "truth_mblmin") {
        return TruthMassblMin;
    }
    if (q == "TruthMassblMinJetIndex" || q == "truth_mblmin_jetindex") {
        return TruthMassblMinJetIndex;
    }
    if (q == "TruthMassblMinJetIndexDR" || q == "truth_mblmin_jetindexdr") {
        return TruthMassblMinJetIndexDR;
    }
    if (q == "TruthMassParticleblSelected" || q == "truth_m_particlebl") {
        return TruthMassParticleblSelected;
    }
    if (q == "TruthMassParticlebWhadSelected" || q == "truth_m_particlebwhad") {
        return TruthMassParticlebWhadSelected;
    }
    if (q == "TruthMassParticleWhadbbl" || q == "truth_m_particlewhadbbl") {
        return TruthMassParticleWhadbbl;
    }
    if (q == "TruthMinimaxParticleWhadbbl" || q == "truth_minimax_particlewhadbbl") {
        return TruthMinimaxParticleWhadbbl;
    }
    if (q == "TruthMassWhad" || q == "truth_mwhad") {
        return TruthMassWhad;
    }
    if (q == "TruthMassParticleWhad" || q == "truth_m_particlewhad") {
        return TruthMassParticleWhad;
    }
    if (q == "TruthMassParticleWhadOneJet" || q == "truth_m_particlewhadonejet") {
        return TruthMassParticleWhadOneJet;
    }
    if (q == "TruthMassParticleWhadTwoJet" || q == "truth_m_particlewhadtwojet") {
        return TruthMassParticleWhadTwoJet;
    }
    if (q == "TruthMassWlep" || q == "truth_mwlep") {
        return TruthMassWlep;
    }
    if (q == "TruthMassParticleWlep" || q == "truth_m_particlewlep") {
        return TruthMassParticleWlep;
    }
    if (q == "TruthTransverseMass" || q == "truth_mt") {
        return TruthTransverseMass;
    }
    if (q == "TruthTransverseMassMET" || q == "truth_mtmet") {
        return TruthTransverseMassMET;
    }
    if (q == "TruthTransverseMassLep" || q == "truth_mtlep") {
        return TruthTransverseMassLep;
    }
    if (q == "TruthTransverseMassLepMET" || q == "truth_mtlepmet") {
        return TruthTransverseMassLepMET;
    }
    if (q == "TruthTransverseMassb1l1" || q == "truth_mtb1l1") {
        return TruthTransverseMassb1l1;
    }
    if (q == "TruthTransverseMassb2l1" || q == "truth_mtb2l1") {
        return TruthTransverseMassb2l1;
    }
    if (q == "TruthTransverseMassblMax" || q == "truth_mtblmax") {
        return TruthTransverseMassblMax;
    }
    if (q == "TruthTransverseMassblMin" || q == "truth_mtblmin") {
        return TruthTransverseMassblMin;
    }
    if (q == "TruthAMT2_2t" || q == "truth_amt2_2t") {
        return TruthAMT2_2t;
    }
    if (q == "TruthDeltaR2b" || q == "truth_dR2b") {
        return TruthDeltaR2b;
    }
    if (q == "TruthDeltaR2bl1" || q == "truth_dR2bl1") {
        return TruthDeltaR2bl1;
    }
    if (q == "TruthDeltaRParticleblSelected" || q == "truth_dR_particlebl") {
        return TruthDeltaRParticleblSelected;
    }
    if (q == "TruthDeltaRParticlebWhadSelected" || q == "truth_dR_particlebwhad") {
        return TruthDeltaRParticlebWhadSelected;
    }
    if (q == "GenFiltHT") {
        return GenFiltHT;
    }
    if (q == "GenFiltMET") {
        return GenFiltMET;
    }
    if (q == "NLeptons" || q == "nleptons") {
        return NLeptons;
    }
    if (q == "NElectrons" || q == "nelectrons") {
        return NElectrons;
    }
    if (q == "NMuons" || q == "nmuons") {
        return NMuons;
    }
    if (q == "NPhotons" || q == "nphotons") {
        return NPhotons;
    }
    if (q == "NJets" || q == "njets") {
        return NJets;
    }
    if (q == "NLightJets" || q == "nlightjets") {
        return NLightJets;
    }
    if (q == "NBJets" || q == "nbjets") {
        return NBJets;
    }
    if (q == "NCJets" || q == "ncjets") {
        return NCJets;
    }
    if (q == "NBCJets" || q == "nbcjets") {
        return NBCJets;
    }
    if (q == "NJetsOutsideW" || q == "njetsoutsidew") {
        return NJetsOutsideW;
    }
    if (q == "NTopHad" || q == "ntophad") {
        return NTopHad;
    }
    if (q == "NWBosons" || q == "nwbosons") {
        return NWBosons;
    }
    if (q == "NZBosonsLep" || q == "nzbosonslep") {
        return NZBosonsLep;
    }
    if (q == "NZBosonsHad" || q == "nzbosonshad") {
        return NZBosonsHad;
    }
    if (q == "NHBosons" || q == "nhbosons") {
        return NHBosons;
    }
    if (q == "NWHBosons" || q == "nwhbosons") {
        return NWHBosons;
    }
    if (q == "NTruthLeptons" || q == "truth_nleptons") {
        return NTruthLeptons;
    }
    if (q == "NTruthElectrons" || q == "truth_nelectrons") {
        return NTruthElectrons;
    }
    if (q == "NTruthMuons" || q == "truth_nmuons") {
        return NTruthMuons;
    }
    if (q == "NTruthJets" || q == "truth_njets") {
        return NTruthJets;
    }
    if (q == "NTruthLightJets" || q == "truth_nlightjets") {
        return NTruthLightJets;
    }
    if (q == "NTruthBJets" || q == "truth_nbjets") {
        return NTruthBJets;
    }
    if (q == "NTruthBJetsHF" || q == "truth_nbjets_hf") {
        return NTruthBJetsHF;
    }
    if (q == "NTruthCJetsHF" || q == "truth_ncjets_hf") {
        return NTruthCJetsHF;
    }
    if (q == "Mu" || q == "mu") {
        return Mu;
    }
    if (q == "MLScore" || q == "mlscore" || q == "score") {
        return MLScore;
    }
    if (q == "MLMass" || q == "mlmass") {
        return MLMass;
    }
    if (q == "SecondaryMLMass" || q == "secondary_mlmass") {
        return SecondaryMLMass;
    }
    if (q == "FakeRateSpecial" || q == "fr") {
        return FakeRateSpecial;
    }
    if (q == "FakeFactorSpecial" || q == "ff") {
        return FakeFactorSpecial;
    }
    if (q == "WWClassification" || q == "WW_classification") {
        return WWClassification;
    }
    if (q == "JetTruthClassification" || q == "jet_truth_classification") {
        return JetTruthClassification;
    }
    if (q == "BJetTruthClassification" || q == "bjet_truth_classification") {
        return BJetTruthClassification;
    }
    if (q == "JetFlavourClassification" || q == "jet_flavour_classification") {
        return JetFlavourClassification;
    }
    if (q == "BJetFlavourClassification" || q == "bjet_flavour_classification") {
        return BJetFlavourClassification;
    }
    if (q == "LeptonClassification" || q == "lepton_classification") {
        return LeptonClassification;
    }
    if (q == "ElectronClassification" || q == "electron_classification") {
        return ElectronClassification;
    }
    if (q == "MuonClassification" || q == "muon_classification") {
        return MuonClassification;
    }
    if (q == "YieldSpecial") {
        return YieldSpecial;
    }
    if (q == "SysSpecial") {
        return SysSpecial;
    }

    throw QuantityError(q);
}

// NOLINTNEXTLINE(google-readability-function-size,readability-function-size)
std::string name(Type q,
                 const std::string &suffix,
                 const std::string &prefix)
{
    std::string name;
    switch (q) {
    case Run:
        name = "run";
        break;
    case Event:
        name = "event";
        break;
    case EventWeight:
        name = "eventWeight";
        break;
    case TruthWeight:
        name = "truthWeight";
        break;
    case MCEventWeight:
        name = "mcEventWeight";
        break;
    case MCChannelNumber:
        name = "mcChannelNumber";
        break;
    case MCRun:
        name = "mcRun";
        break;
    case Mass2l:
        name = "mll";
        break;
    case Mass2lOS1:
        name = "mllOS1";
        break;
    case Mass2lOS2:
        name = "mllOS2";
        break;
    case Mass2lOS3:
        name = "mllOS3";
        break;
    case Mass2lOS4:
        name = "mllOS4";
        break;
    case Mass2lSS1:
        name = "mllSS1";
        break;
    case Mass2lSS2:
        name = "mllSS2";
        break;
    case Mass2lSS3:
        name = "mllSS3";
        break;
    case Mass2lSS4:
        name = "mllSS4";
        break;
    case Mass3l:
        name = "mlll";
        break;
    case Mass4l:
        name = "mllll";
        break;
    case Mass5l:
        name = "mlllll";
        break;
    case Mass2j:
        name = "mjj";
        break;
    case Mass2b:
        name = "mbb";
        break;
    case Mass2a:
        name = "maa";
        break;
    case Mass2j2b:
        name = "m2j2b";
        break;
    case Mass2j2l:
        name = "m2j2l";
        break;
    case Mass2j1lMax:
        name = "m2j1lmax";
        break;
    case Mass2jl1:
        name = "m2jll";
        break;
    case Mass2jl2:
        name = "m2jsl";
        break;
    case Massb1l1:
        name = "mb1l1";
        break;
    case Massb2l1:
        name = "mb2l1";
        break;
    case MassalMax:
        name = "malmax";
        break;
    case MassalMin:
        name = "malmin";
        break;
    case MassblMax:
        name = "mblmax";
        break;
    case MassblMin:
        name = "mblmin";
        break;
    case MassblMinJetIndex:
        name = "mblmin_jetindex";
        break;
    case MassblMinJetIndexDR:
        name = "mblmin_jetindexdr";
        break;
    case Massbjj:
        name = "mbjj";
        break;
    case MassblSelected:
        name = "mbl_selected";
        break;
    case MassbWhadSelected:
        name = "mbwhad_selected";
        break;
    case MassWhadbbl:
        name = "mwhadbbl";
        break;
    case MinimaxWhadbbl:
        name = "minimax_whadbbl";
        break;
    case MassAvgOS:
        name = "mavgOS";
        break;
    case MassAvgSS:
        name = "mavgSS";
        break;
    case MassWhad:
    case MassWhadForParticle:
        name = "mwhad";
        break;
    case MassWhadForParticleOneJet:
        name = "mwhad_onejet";
        break;
    case MassWhadForParticleTwoJet:
        name = "mwhad_twojet";
        break;
    case MassWlep:
    case MassWlepForParticle:
        name = "mwlep";
        break;
    case MassTop:
        name = "mtop";
        break;
    case MassH:
        name = "massh";
        break;
    case TransverseMass:
        name = "mt";
        break;
    case TransverseMassMET:
        name = "mtmet";
        break;
    case TransverseMassLep:
        name = "mtlep";
        break;
    case TransverseMassLepMET:
        name = "mtlepmet";
        break;
    case TransverseMassl1:
        name = "mtl1";
        break;
    case TransverseMassl2:
        name = "mtl2";
        break;
    case TransverseMassl3:
        name = "mtl3";
        break;
    case TransverseMassl4:
        name = "mtl4";
        break;
    case TransverseMassb1l1:
        name = "mtb1l1";
        break;
    case TransverseMassb2l1:
        name = "mtb2l1";
        break;
    case TransverseMassblMax:
        name = "mtblmax";
        break;
    case TransverseMassblMin:
        name = "mtblmin";
        break;
    case MT2_2l:
        name = "mt2_2l";
        break;
    case aMT2_2t:
        name = "amt2_2t";
        break;
    case Aplanarity:
        name = "aplanarity";
        break;
    case MassMinimax:
        name = "minimax";
        break;
    case Mass2lMET:
        name = "m2lmet";
        break;
    case Mass3lMET:
        name = "m3lmet";
        break;
    case Mass4lMET:
        name = "m4lmet";
        break;
    case Mass5lMET:
        name = "m5lmet";
        break;
    case MET:
        name = "met";
        break;
    case METPhi:
        name = "metphi";
        break;
    case METPerpLep:
        name = "metperpLep";
        break;
    case METSigHT:
        name = "metsight";
        break;
    case METSig:
        name = "metsig";
        break;
    case METTermEl:
        name = "mettermel";
        break;
    case METTermMu:
        name = "mettermmu";
        break;
    case METTermPh:
        name = "mettermph";
        break;
    case METTermJet:
        name = "mettermjet";
        break;
    case METTermSoft:
        name = "mettermsoft";
        break;
    case METTight:
        name = "mettight";
        break;
    case METLoose:
        name = "metloose";
        break;
    case METStrictlyLoose:
        name = "metstrictlyloose";
        break;
    case Ht:
        name = "ht";
        break;
    case HtMET:
        name = "htmet";
        break;
    case HtLep:
        name = "htlep";
        break;
    case HtLepMET:
        name = "htlepmet";
        break;
    case HtLep2j:
        name = "htlep2j";
        break;
    case HtLep2jMET:
        name = "htlep2jmet";
        break;
    case HtLep2b:
        name = "htlep2b";
        break;
    case HtLep2bMET:
        name = "htlep2bmet";
        break;
    case HtJets:
        name = "htjets";
        break;
    case HtLightJets:
        name = "htlightjets";
        break;
    case HtBJets:
        name = "htbjets";
        break;
    case Ht2l:
        name = "ht2l";
        break;
    case Ht2lOS1:
        name = "ht2lOS1";
        break;
    case Ht2lOS2:
        name = "ht2lOS2";
        break;
    case Ht2lSS1:
        name = "ht2lSS1";
        break;
    case Ht2lSS2:
        name = "ht2lSS2";
        break;
    case Ht2j:
        name = "ht2j";
        break;
    case Ht2b:
        name = "ht2b";
        break;
    case PtWbWb:
        name = "ptWbWb";
        break;
    case PtWbWbNoMET:
        name = "ptWbWbNoMET";
        break;
    case Pt2l:
        name = "pt2l";
        break;
    case Pt3l:
        name = "pt3l";
        break;
    case Pt4l:
        name = "pt4l";
        break;
    case Pt2lOS1:
        name = "pt2lOS1";
        break;
    case Pt2lOS2:
        name = "pt2lOS2";
        break;
    case Pt2lSS1:
        name = "pt2lSS1";
        break;
    case Pt2lSS2:
        name = "pt2lSS2";
        break;
    case Ptl1:
        name = "ptl1";
        break;
    case Ptl2:
        name = "ptl2";
        break;
    case Ptl3:
        name = "ptl3";
        break;
    case Ptl4:
        name = "ptl4";
        break;
    case Pt2j:
        name = "pt2j";
        break;
    case Pta1:
        name = "pta1";
        break;
    case Pta2:
        name = "pta2";
        break;
    case Pta3:
        name = "pta3";
        break;
    case Pta4:
        name = "pta4";
        break;
    case Pta5:
        name = "pta5";
        break;
    case Pta6:
        name = "pta6";
        break;
    case Pta7:
        name = "pta7";
        break;
    case Pta8:
        name = "pta8";
        break;
    case Pta9:
        name = "pta9";
        break;
    case Pta10:
        name = "pta10";
        break;
    case Etaa1:
        name = "etaa1";
        break;
    case Etaa2:
        name = "etaa2";
        break;
    case Etaa3:
        name = "etaa3";
        break;
    case Etaa4:
        name = "etaa4";
        break;
    case Etaa5:
        name = "etaa5";
        break;
    case Etaa6:
        name = "etaa6";
        break;
    case Etaa7:
        name = "etaa7";
        break;
    case Etaa8:
        name = "etaa8";
        break;
    case Etaa9:
        name = "etaa9";
        break;
    case Etaa10:
        name = "etaa10";
        break;
    case Phia1:
        name = "phia1";
        break;
    case Phia2:
        name = "phia2";
        break;
    case Phia3:
        name = "phia3";
        break;
    case Phia4:
        name = "phia4";
        break;
    case Phia5:
        name = "phia5";
        break;
    case Phia6:
        name = "phia6";
        break;
    case Phia7:
        name = "phia7";
        break;
    case Phia8:
        name = "phia8";
        break;
    case Phia9:
        name = "phia9";
        break;
    case Phia10:
        name = "phia10";
        break;
    case Ea1:
        name = "ea1";
        break;
    case Ea2:
        name = "ea2";
        break;
    case Ea3:
        name = "ea3";
        break;
    case Ea4:
        name = "ea4";
        break;
    case Ea5:
        name = "ea5";
        break;
    case Ea6:
        name = "ea6";
        break;
    case Ea7:
        name = "ea7";
        break;
    case Ea8:
        name = "ea8";
        break;
    case Ea9:
        name = "ea9";
        break;
    case Ea10:
        name = "ea10";
        break;
    case Pthc1:
        name = "pthc1";
        break;
    case Pthc2:
        name = "pthc2";
        break;
    case Etahc1:
        name = "etahc1";
        break;
    case Etahc2:
        name = "etahc2";
        break;
    case Phihc1:
        name = "phihc1";
        break;
    case Phihc2:
        name = "phihc2";
        break;
    case Ehc1:
        name = "ehc1";
        break;
    case Ehc2:
        name = "ehc2";
        break;
    case Ptj1:
        name = "ptj1";
        break;
    case Ptj2:
        name = "ptj2";
        break;
    case Ptj3:
        name = "ptj3";
        break;
    case Ptj4:
        name = "ptj4";
        break;
    case Pt2b:
        name = "pt2b";
        break;
    case Ptb1:
        name = "ptb1";
        break;
    case Ptb2:
        name = "ptb2";
        break;
    case Ptb1b2Asymmetry:
        name = "ptb1b2asymmetry";
        break;
    case Ptb1b2Fraction:
        name = "ptb1b2fraction";
        break;
    case PtOWj1:
        name = "ptOWj1";
        break;
    case PtOWj2:
        name = "ptOWj2";
        break;
    case Ptbjj:
        name = "ptbjj";
        break;
    case PtblSelected:
        name = "ptbl_selected";
        break;
    case PtbWhadSelected:
        name = "ptbwhad_selected";
        break;
    case PtWhadbbl:
        name = "ptwhadbbl";
        break;
    case PtWhad:
    case PtWhadForParticle:
        name = "ptwhad";
        break;
    case PtWhadForParticleOneJet:
        name = "ptwhad_onejet";
        break;
    case PtWhadForParticleTwoJet:
        name = "ptwhad_twojet";
        break;
    case PtWlep:
    case PtWlepForParticle:
        name = "ptwlep";
        break;
    case PtWj1:
        name = "ptwj1";
        break;
    case PtWj2:
        name = "ptwj2";
        break;
    case PtTop:
        name = "pttop";
        break;
    case PtH:
        name = "pth";
        break;
    case PtHj1:
        name = "pthj1";
        break;
    case PtHj2:
        name = "pthj2";
        break;
    case Ptph1:
        name = "ptph1";
        break;
    case PtTight:
        name = "pt_tight";
        break;
    case PtLoose:
        name = "pt_loose";
        break;
    case PtStrictlyLoose:
        name = "pt_strictlyloose";
        break;
    case PtResMuon:
        name = "ptresmuon";
        break;
    case PtLep:
        name = "ptlep";
        break;
    case Eta2l:
        name = "eta2l";
        break;
    case Eta3l:
        name = "eta3l";
        break;
    case Eta4l:
        name = "eta4l";
        break;
    case Etal1:
        name = "etal1";
        break;
    case Etal2:
        name = "etal2";
        break;
    case Etal3:
        name = "etal3";
        break;
    case Etal4:
        name = "etal4";
        break;
    case Eta2j:
        name = "eta2j";
        break;
    case Etaj1:
        name = "etaj1";
        break;
    case Etaj2:
        name = "etaj2";
        break;
    case Etaj3:
        name = "etaj3";
        break;
    case Etaj4:
        name = "etaj4";
        break;
    case Eta2b:
        name = "eta2b";
        break;
    case Etab1:
        name = "etab1";
        break;
    case Etab2:
        name = "etab2";
        break;
    case EtaOWj1:
        name = "etaOWj1";
        break;
    case EtaOWj2:
        name = "etaOWj2";
        break;
    case EtablSelected:
        name = "etabl_selected";
        break;
    case EtabWhadSelected:
        name = "etabwhad_selected";
        break;
    case EtaWhadbbl:
        name = "etawhadbbl";
        break;
    case EtaWhad:
    case EtaWhadForParticle:
        name = "etawhad";
        break;
    case EtaWhadForParticleOneJet:
        name = "etawhad_onejet";
        break;
    case EtaWhadForParticleTwoJet:
        name = "etawhad_twojet";
        break;
    case EtaWlep:
    case EtaWlepForParticle:
        name = "etawlep";
        break;
    case EtaWj1:
        name = "etawj1";
        break;
    case EtaWj2:
        name = "etawj2";
        break;
    case EtaTop:
        name = "etatop";
        break;
    case Etaph1:
        name = "etaph1";
        break;
    case EtaTight:
        name = "eta_tight";
        break;
    case EtaLoose:
        name = "eta_loose";
        break;
    case EtaStrictlyLoose:
        name = "eta_strictlyloose";
        break;
    case EtaCCTight:
        name = "eta_caloCluster_tight";
        break;
    case EtaCCLoose:
        name = "eta_caloCluster_loose";
        break;
    case EtaCCStrictlyLoose:
        name = "eta_caloCluster_strictlyloose";
        break;
    case Rapiditybl:
        name = "rapiditybl";
        break;
    case RapiditybWhad:
        name = "rapiditybwhad";
        break;
    case RapidityWhadbbl:
        name = "rapiditywhadbbl";
        break;
    case RapidityWhad:
    case RapidityWhadForParticle:
        name = "rapiditywhad";
        break;
    case RapidityWhadForParticleOneJet:
        name = "rapiditywhad_onejet";
        break;
    case RapidityWhadForParticleTwoJet:
        name = "rapiditywhad_twojet";
        break;
    case RapidityWlep:
    case RapidityWlepForParticle:
        name = "rapiditywlep";
        break;
    case Phi2l:
        name = "phi2l";
        break;
    case Phi3l:
        name = "phi3l";
        break;
    case Phi4l:
        name = "phi4l";
        break;
    case Phil1:
        name = "phil1";
        break;
    case Phil2:
        name = "phil2";
        break;
    case Phil3:
        name = "phil3";
        break;
    case Phil4:
        name = "phil4";
        break;
    case Phi2j:
        name = "phi2j";
        break;
    case Phij1:
        name = "phij1";
        break;
    case Phij2:
        name = "phij2";
        break;
    case Phij3:
        name = "phij3";
        break;
    case Phij4:
        name = "phij4";
        break;
    case Phi2b:
        name = "phi2b";
        break;
    case Phib1:
        name = "phib1";
        break;
    case Phib2:
        name = "phib2";
        break;
    case PhiOWj1:
        name = "phiOWj1";
        break;
    case PhiOWj2:
        name = "phiOWj2";
        break;
    case PhiWhad:
    case PhiWhadForParticle:
        name = "phiwhad";
        break;
    case PhiWlep:
    case PhiWlepForParticle:
        name = "phiwlep";
        break;
    case PhiWj1:
        name = "phiwj1";
        break;
    case PhiWj2:
        name = "phiwj2";
        break;
    case PhiTop:
        name = "phitop";
        break;
    case Phiph1:
        name = "phiph1";
        break;
    case DeltaEta2l12:
        name = "deta2l12";
        break;
    case DeltaEta2l13:
        name = "deta2l13";
        break;
    case DeltaEta2l23:
        name = "deta2l23";
        break;
    case DeltaPhi2l12:
        name = "dphi2l12";
        break;
    case DeltaPhi2l13:
        name = "dphi2l13";
        break;
    case DeltaPhi2l23:
        name = "dphi2l23";
        break;
    case DeltaEta2j:
        name = "deta2j";
        break;
    case DeltaPhi2j:
        name = "dphi2j";
        break;
    case DeltaPhij1l1:
        name = "dphij1l1";
        break;
    case DeltaR2l12:
        name = "dR2l12";
        break;
    case DeltaR2l13:
        name = "dR2l13";
        break;
    case DeltaR2l23:
        name = "dR2l23";
        break;
    case DeltaR2j:
        name = "dR2j";
        break;
    case DeltaR2jCl:
        name = "dR2jcl";
        break;
    case DeltaRj1Cl:
        name = "dRj1cl";
        break;
    case DeltaRj2Cl:
        name = "dRj2cl";
        break;
    case DeltaR2jW:
        name = "dR2jW";
        break;
    case DeltaR2jH:
        name = "dR2jh";
        break;
    case DeltaR2jTop:
        name = "dR2jtop";
        break;
    case DeltaR2b:
        name = "dR2b";
        break;
    case DeltaR2bl1:
        name = "dR2bl1";
        break;
    case DeltaRb1l1:
        name = "dRb1l1";
        break;
    case DeltaRb2l1:
        name = "dRb2l1";
        break;
    case DeltaRblC:
        name = "dRblC";
        break;
    case DeltaRbjj:
        name = "dRbjj";
        break;
    case DeltaRblSelected:
        name = "dRbl_selected";
        break;
    case DeltaRbWhadSelected:
        name = "dRbwhad_selected";
        break;
    case DeltaR2lOS1:
        name = "dR2lOS1";
        break;
    case DeltaR2lOS2:
        name = "dR2lOS2";
        break;
    case DeltaR2lSS1:
        name = "dR2lSS1";
        break;
    case DeltaR2lSS2:
        name = "dR2lSS2";
        break;
    case DeltaPhiMET2l:
        name = "dphimet2l";
        break;
    case DeltaPhiMET3l:
        name = "dphimet3l";
        break;
    case DeltaPhiMET4l:
        name = "dphimet4l";
        break;
    case DeltaPhiMETl1:
        name = "dphimetl1";
        break;
    case DeltaPhiMETl2:
        name = "dphimetl2";
        break;
    case DeltaPhiMETl3:
        name = "dphimetl3";
        break;
    case DeltaPhiMETl4:
        name = "dphimetl4";
        break;
    case DeltaPhiMETCl:
        name = "dphimetcl";
        break;
    case DeltaPhiMET2j:
        name = "dphimet2j";
        break;
    case DeltaPhiMETa1:
        name = "dphimeta1";
        break;
    case DeltaPhiMETa2:
        name = "dphimeta2";
        break;
    case DeltaPhiMETa3:
        name = "dphimeta3";
        break;
    case DeltaPhiMETa4:
        name = "dphimeta4";
        break;
    case CharmQuantileHj1:
        name = "charmQuantileHj1";
        break;
    case CharmQuantileHj2:
        name = "charmQuantileHj2";
        break;
    case FlavourLabelj1:
        name = "flavour_label_j1";
        break;
    case FlavourLabelj2:
        name = "flavour_label_j2";
        break;
    case FlavourLabelb1:
        name = "flavour_label_b1";
        break;
    case FlavourLabelb2:
        name = "flavour_label_b2";
        break;
    case FlavourLabelMassblMax:
        name = "flavour_label_mblmax";
        break;
    case FlavourLabelMassblMin:
        name = "flavour_label_mblmin";
        break;
    case FlavourLabelTruthMassblMin:
        name = "flavour_label_truth_mblmin";
        break;
    case FlavourLabelTransverseMassblMax:
        name = "flavour_label_mtblmax";
        break;
    case FlavourLabelTransverseMassblMin:
        name = "flavour_label_mtblmin";
        break;
    case TruthLabelj1:
        name = "truth_label_j1";
        break;
    case TruthLabelj2:
        name = "truth_label_j2";
        break;
    case TruthLabelb1:
        name = "truth_label_b1";
        break;
    case TruthLabelb2:
        name = "truth_label_b2";
        break;
    case TruthLabelWj1:
        name = "truth_label_wj1";
        break;
    case TruthLabelWj2:
        name = "truth_label_wj2";
        break;
    case TruthLabelMassblMax:
        name = "truth_label_mblmax";
        break;
    case TruthLabelMassblMin:
        name = "truth_label_mblmin";
        break;
    case TruthLabelTruthMassblMin:
        name = "truth_label_truth_mblmin";
        break;
    case TruthLabelTransverseMassblMax:
        name = "truth_label_mtblmax";
        break;
    case TruthLabelTransverseMassblMin:
        name = "truth_label_mtblmin";
        break;
    case TruthWCandidate:
        name = "truthwcandidate";
        break;
    case TruthPtWhad:
        name = "truth_ptwhad";
        break;
    case TruthPtParticleWhad:
        name = "truth_pt_particlewhad";
        break;
    case TruthPtParticleWhadOneJet:
        name = "truth_pt_particlewhad_onejet";
        break;
    case TruthPtParticleWhadTwoJet:
        name = "truth_pt_particlewhad_twojet";
        break;
    case TruthPtWlep:
        name = "truth_ptwlep";
        break;
    case TruthPtParticleWlep:
        name = "truth_pt_particlewlep";
        break;
    case TruthPt2l:
        name = "truth_pt2l";
        break;
    case TruthPt3l:
        name = "truth_pt3l";
        break;
    case TruthPt4l:
        name = "truth_pt4l";
        break;
    case TruthPtl1:
        name = "truth_ptl1";
        break;
    case TruthPtl2:
        name = "truth_ptl2";
        break;
    case TruthPtl3:
        name = "truth_ptl3";
        break;
    case TruthPtl4:
        name = "truth_ptl4";
        break;
    case TruthPt2j:
        name = "truth_pt2j";
        break;
    case TruthPta1:
        name = "truth_pta1";
        break;
    case TruthPta2:
        name = "truth_pta2";
        break;
    case TruthPta3:
        name = "truth_pta3";
        break;
    case TruthPta4:
        name = "truth_pta4";
        break;
    case TruthPta5:
        name = "truth_pta5";
        break;
    case TruthPta6:
        name = "truth_pta6";
        break;
    case TruthPtj1:
        name = "truth_ptj1";
        break;
    case TruthPtj2:
        name = "truth_ptj2";
        break;
    case TruthPtj3:
        name = "truth_ptj3";
        break;
    case TruthPtj4:
        name = "truth_ptj4";
        break;
    case TruthPt2b:
        name = "truth_pt2b";
        break;
    case TruthPtb1:
        name = "truth_ptb1";
        break;
    case TruthPtb2:
        name = "truth_ptb2";
        break;
    case TruthPtb1b2Asymmetry:
        name = "truth_ptb1b2asymmetry";
        break;
    case TruthPtb1b2Fraction:
        name = "truth_ptb1b2fraction";
        break;
    case TruthPtOWj1:
        name = "truth_ptOWj1";
        break;
    case TruthPtOWj2:
        name = "truth_ptOWj2";
        break;
    case TruthPtParticleblSelected:
        name = "truth_pt_particlebl";
        break;
    case TruthPtParticlebWhadSelected:
        name = "truth_pt_particlebwhad";
        break;
    case TruthPtParticleWhadbbl:
        name = "truth_pt_particlewhadbbl";
        break;
    case TruthEtaWhad:
        name = "truth_etawhad";
        break;
    case TruthEtaParticleWhad:
        name = "truth_eta_particlewhad";
        break;
    case TruthEtaParticleWhadOneJet:
        name = "truth_eta_particlewhad_onejet";
        break;
    case TruthEtaParticleWhadTwoJet:
        name = "truth_eta_particlewhad_twojet";
        break;
    case TruthEtaWlep:
        name = "truth_etawlep";
        break;
    case TruthEtaParticleWlep:
        name = "truth_eta_particlewlep";
        break;
    case TruthEta2l:
        name = "truth_eta2l";
        break;
    case TruthEta3l:
        name = "truth_eta3l";
        break;
    case TruthEta4l:
        name = "truth_eta4l";
        break;
    case TruthEtal1:
        name = "truth_etal1";
        break;
    case TruthEtal2:
        name = "truth_etal2";
        break;
    case TruthEtal3:
        name = "truth_etal3";
        break;
    case TruthEtal4:
        name = "truth_etal4";
        break;
    case TruthEta2j:
        name = "truth_eta2j";
        break;
    case TruthEtaj1:
        name = "truth_etaj1";
        break;
    case TruthEtaj2:
        name = "truth_etaj2";
        break;
    case TruthEtaj3:
        name = "truth_etaj3";
        break;
    case TruthEtaj4:
        name = "truth_etaj4";
        break;
    case TruthEta2b:
        name = "truth_eta2b";
        break;
    case TruthEtab1:
        name = "truth_etab1";
        break;
    case TruthEtab2:
        name = "truth_etab2";
        break;
    case TruthEtaOWj1:
        name = "truth_etaOWj1";
        break;
    case TruthEtaOWj2:
        name = "truth_etaOWj2";
        break;
    case TruthEtaParticleblSelected:
        name = "truth_eta_particlebl";
        break;
    case TruthEtaParticlebWhadSelected:
        name = "truth_eta_particlebwhad";
        break;
    case TruthEtaParticleWhadbbl:
        name = "truth_eta_particlewhadbbl";
        break;
    case TruthRapidityWhad:
        name = "truth_rapiditywhad";
        break;
    case TruthRapidityParticleWhad:
        name = "truth_rapidity_particlewhad";
        break;
    case TruthRapidityParticleWhadOneJet:
        name = "truth_rapidity_particlewhad_onejet";
        break;
    case TruthRapidityParticleWhadTwoJet:
        name = "truth_rapidity_particlewhad_twojet";
        break;
    case TruthRapidityWlep:
        name = "truth_rapiditywlep";
        break;
    case TruthRapidityParticleWlep:
        name = "truth_rapidity_particlewlep";
        break;
    case TruthRapidityParticlebl:
        name = "truth_rapidity_particlebl";
        break;
    case TruthRapidityParticlebWhad:
        name = "truth_rapidity_particlebwhad";
        break;
    case TruthRapidityParticleWhadbbl:
        name = "truth_rapidity_particlewhadbbl";
        break;
    case TruthPhiWhad:
        name = "truth_phiwhad";
        break;
    case TruthPhiParticleWhad:
        name = "truth_phi_particlewhad";
        break;
    case TruthPhiWlep:
        name = "truth_phiwlep";
        break;
    case TruthPhiParticleWlep:
        name = "truth_phi_particlewlep";
        break;
    case TruthPhi2l:
        name = "truth_phi2l";
        break;
    case TruthPhi3l:
        name = "truth_phi3l";
        break;
    case TruthPhi4l:
        name = "truth_phi4l";
        break;
    case TruthPhil1:
        name = "truth_phil1";
        break;
    case TruthPhil2:
        name = "truth_phil2";
        break;
    case TruthPhil3:
        name = "truth_phil3";
        break;
    case TruthPhil4:
        name = "truth_phil4";
        break;
    case TruthPhi2j:
        name = "truth_phi2j";
        break;
    case TruthPhij1:
        name = "truth_phij1";
        break;
    case TruthPhij2:
        name = "truth_phij2";
        break;
    case TruthPhij3:
        name = "truth_phij3";
        break;
    case TruthPhij4:
        name = "truth_phij4";
        break;
    case TruthPhi2b:
        name = "truth_phi2b";
        break;
    case TruthPhib1:
        name = "truth_phib1";
        break;
    case TruthPhib2:
        name = "truth_phib2";
        break;
    case TruthPhiOWj1:
        name = "truth_phiOWj1";
        break;
    case TruthPhiOWj2:
        name = "truth_phiOWj2";
        break;
    case TruthMET:
        name = "truth_met";
        break;
    case TruthMETPhi:
        name = "truth_metphi";
        break;
    case TruthMass2b:
        name = "truth_mbb";
        break;
    case TruthMassb1l1:
        name = "truth_mb1l1";
        break;
    case TruthMassb2l1:
        name = "truth_mb2l1";
        break;
    case TruthMassalMax:
        name = "truth_malmax";
        break;
    case TruthMassalMin:
        name = "truth_malmin";
        break;
    case TruthMassblMax:
        name = "truth_mblmax";
        break;
    case TruthMassblMin:
        name = "truth_mblmin";
        break;
    case TruthMassblMinJetIndex:
        name = "truth_mblmin_jetindex";
        break;
    case TruthMassblMinJetIndexDR:
        name = "truth_mblmin_jetindexdr";
        break;
    case TruthMassParticleblSelected:
        name = "truth_m_particlebl";
        break;
    case TruthMassParticlebWhadSelected:
        name = "truth_m_particlebwhad";
        break;
    case TruthMassParticleWhadbbl:
        name = "truth_m_particlewhadbbl";
        break;
    case TruthMinimaxParticleWhadbbl:
        name = "truth_minimax_particlewhadbbl";
        break;
    case TruthMassWhad:
        name = "truth_mwhad";
        break;
    case TruthMassParticleWhad:
        name = "truth_m_particlewhad";
        break;
    case TruthMassParticleWhadOneJet:
        name = "truth_m_particlewhad_onejet";
        break;
    case TruthMassParticleWhadTwoJet:
        name = "truth_m_particlewhad_twojet";
        break;
    case TruthMassWlep:
        name = "truth_mwlep";
        break;
    case TruthMassParticleWlep:
        name = "truth_m_particlewlep";
        break;
    case TruthTransverseMass:
        name = "truth_mt";
        break;
    case TruthTransverseMassMET:
        name = "truth_mtmet";
        break;
    case TruthTransverseMassLep:
        name = "truth_mtlep";
        break;
    case TruthTransverseMassLepMET:
        name = "truth_mtlepmet";
        break;
    case TruthTransverseMassb1l1:
        name = "truth_mtb1l1";
        break;
    case TruthTransverseMassb2l1:
        name = "truth_mtb2l1";
        break;
    case TruthTransverseMassblMax:
        name = "truth_mtblmax";
        break;
    case TruthTransverseMassblMin:
        name = "truth_mtblmin";
        break;
    case TruthAMT2_2t:
        name = "truth_aMT2_2t";
        break;
    case TruthDeltaR2b:
        name = "truth_dR2b";
        break;
    case TruthDeltaR2bl1:
        name = "truth_dR2bl1";
        break;
    case TruthDeltaRParticleblSelected:
        name = "truth_dR_particlebl";
        break;
    case TruthDeltaRParticlebWhadSelected:
        name = "truth_dR_particlebwhad";
        break;
    case GenFiltHT:
        name = "GenFiltHT";
        break;
    case GenFiltMET:
        name = "GenFiltMET";
        break;
    case NLeptons:
        name = "nleptons";
        break;
    case NElectrons:
        name = "nelectrons";
        break;
    case NMuons:
        name = "nmuons";
        break;
    case NPhotons:
        name = "nphotons";
        break;
    case NJets:
        name = "njets";
        break;
    case NLightJets:
        name = "nlightjets";
        break;
    case NBJets:
        name = "nbjets";
        break;
    case NCJets:
        name = "ncjets";
        break;
    case NBCJets:
        name = "nbcjets";
        break;
    case NJetsOutsideW:
        name = "njetsoutsidew";
        break;
    case NTopHad:
        name = "ntophad";
        break;
    case NWBosons:
        name = "nwbosons";
        break;
    case NZBosonsLep:
        name = "nzbosonslep";
        break;
    case NZBosonsHad:
        name = "nzbosonshad";
        break;
    case NHBosons:
        name = "nhbosons";
        break;
    case NWHBosons:
        name = "nwhbosons";
        break;
    case NTruthLeptons:
        name = "truth_nleptons";
        break;
    case NTruthElectrons:
        name = "truth_nelectrons";
        break;
    case NTruthMuons:
        name = "truth_nmuons";
        break;
    case NTruthJets:
        name = "truth_njets";
        break;
    case NTruthLightJets:
        name = "truth_nlightjets";
        break;
    case NTruthBJets:
        name = "truth_nbjets";
        break;
    case NTruthBJetsHF:
        name = "truth_nbjets_hf";
        break;
    case NTruthCJetsHF:
        name = "truth_ncjets_hf";
        break;
    case Mu:
        name = "mu";
        break;
    case MLScore:
        name = "score";
        break;
    case MLMass:
        name = "mlmass";
        break;
    case SecondaryMLMass:
        name = "secondary_mlmass";
        break;
    case FakeRateSpecial:
        name = "fr";
        break;
    case FakeFactorSpecial:
        name = "ff";
        break;
    case WWClassification:
        name = "WW_classificaton";
        break;
    case JetTruthClassification:
        name = "jet_truth_classification";
        break;
    case BJetTruthClassification:
        name = "bjet_truth_classification";
        break;
    case JetFlavourClassification:
        name = "jet_flavour_classification";
        break;
    case BJetFlavourClassification:
        name = "bjet_flavour_classification";
        break;
    case LeptonClassification:
        name = "lepton_classification";
        break;
    case ElectronClassification:
        name = "electron_classification";
        break;
    case MuonClassification:
        name = "muon_classification";
        break;
    case YieldSpecial:
        name = "yield";
        break;
    case SysSpecial:
        name = "sys";
        break;
    case Pba1:
        name = "pba1";
        break;
    case Pba2:
        name = "pba2";
        break;
    case Pba3:
        name = "pba3";
        break;
    case Pba4:
        name = "pba4";
        break;
    case Pba5:
        name = "pba5";
        break;
    case Pba6:
        name = "pba6";
        break;
    case Pba7:
        name = "pba7";
        break;
    case Pba8:
        name = "pba8";
        break;
    case Pba9:
        name = "pba9";
        break;
    case Pba10:
        name = "pba10";
        break;
    case Pca1:
        name = "pca1";
        break;
    case Pca2:
        name = "pca2";
        break;
    case Pca3:
        name = "pca3";
        break;
    case Pca4:
        name = "pca4";
        break;
    case Pca5:
        name = "pca5";
        break;
    case Pca6:
        name = "pca6";
        break;
    case Pca7:
        name = "pca7";
        break;
    case Pca8:
        name = "pca8";
        break;
    case Pca9:
        name = "pca9";
        break;
    case Pca10:
        name = "pca10";
        break;
    case Pua1:
        name = "pua1";
        break;
    case Pua2:
        name = "pua2";
        break;
    case Pua3:
        name = "pua3";
        break;
    case Pua4:
        name = "pua4";
        break;
    case Pua5:
        name = "pua5";
        break;
    case Pua6:
        name = "pua6";
        break;
    case Pua7:
        name = "pua7";
        break;
    case Pua8:
        name = "pua8";
        break;
    case Pua9:
        name = "pua9";
        break;
    case Pua10:
        name = "pua10";
        break;
    case Ptaua1:
        name = "ptaua1";
        break;
    case Ptaua2:
        name = "ptaua2";
        break;
    case Ptaua3:
        name = "ptaua3";
        break;
    case Ptaua4:
        name = "ptaua4";
        break;
    case Ptaua5:
        name = "ptaua5";
        break;
    case Ptaua6:
        name = "ptaua6";
        break;
    case Ptaua7:
        name = "ptaua7";
        break;
    case Ptaua8:
        name = "ptaua8";
        break;
    case Ptaua9:
        name = "ptaua9";
        break;
    case Ptaua10:
        name = "ptaua10";
        break;
    case TruthFlava1:
        name = "truthflava1";
        break;
    case TruthFlava2:
        name = "truthflava2";
        break;
    case TruthFlava3:
        name = "truthflava3";
        break;
    case TruthFlava4:
        name = "truthflava4";
        break;
    case TruthFlava5:
        name = "truthflava5";
        break;
    case TruthFlava6:
        name = "truthflava6";
        break;
    case TruthFlava7:
        name = "truthflava7";
        break;
    case TruthFlava8:
        name = "truthflava8";
        break;
    case TruthFlava9:
        name = "truthflava9";
        break;
    case TruthFlava10:
        name = "truthflava10";
        break;	
    case TruthIgnored:
        break;
    case Unknown:
        throw QuantityError("unknown");
    }

    if (name.empty()) {
        return name;
    }

    if (!suffix.empty()) {
        name += "_" + suffix;
    }

    if (!prefix.empty()) {
        return prefix + "_" + name;
    }

    return name;
}

std::string name(Type x,
                 Type y,
                 const std::string &suffix,
                 const std::string &prefix)
{
    return name(x, "", prefix) + "_" + name(y, suffix);
}

std::string name(Type x,
                 Type y,
                 Type z,
                 const std::string &suffix,
                 const std::string &prefix)
{
    return name(x, "", prefix) + "_" + name(y) + "_" + name(z, suffix);
}

std::string title(Type q,
                  LeptonChannel::Type type)
{
    std::string p = "Lepton";
    std::string ps = "l";
    switch (type) {
    case LeptonChannel::Unknown:
    case LeptonChannel::ZeroLepton:
    case LeptonChannel::SingleLepton:
    case LeptonChannel::DiLepton:
    case LeptonChannel::ElectronMuon:
    case LeptonChannel::ElectronTau:
    case LeptonChannel::MuonTau:
    case LeptonChannel::TriLepton:
    case LeptonChannel::ElectronDiMuon:
    case LeptonChannel::DiElectronMuon:
    case LeptonChannel::ElectronDiTau:
    case LeptonChannel::DiElectronTau:
    case LeptonChannel::MuonDiTau:
    case LeptonChannel::DiMuonTau:
    case LeptonChannel::ElectronMuonTau:
    case LeptonChannel::FourLepton:
    case LeptonChannel::DiElectronDiMuon:
    case LeptonChannel::TriElectronMuon:
    case LeptonChannel::TriElectronTau:
    case LeptonChannel::DiElectronDiTau:
    case LeptonChannel::ElectronTriTau:
    case LeptonChannel::TriMuonElectron:
    case LeptonChannel::TriMuonTau:
    case LeptonChannel::DiMuonDiTau:
    case LeptonChannel::MuonTriTau:
    case LeptonChannel::DiElectronMuonTau:
    case LeptonChannel::ElectronDiMuonTau:
    case LeptonChannel::ElectronMuonDiTau:
    case LeptonChannel::FiveLepton:
        break;
    case LeptonChannel::SingleElectron:
    case LeptonChannel::DiElectron:
    case LeptonChannel::TriElectron:
    case LeptonChannel::FourElectron:
        p = "Electron";
        ps = "e";
        break;
    case LeptonChannel::SingleMuon:
    case LeptonChannel::DiMuon:
    case LeptonChannel::TriMuon:
    case LeptonChannel::FourMuon:
        p = "Muon";
        ps = "#mu";
        break;
    case LeptonChannel::SingleTau:
    case LeptonChannel::DiTau:
    case LeptonChannel::TriTau:
    case LeptonChannel::FourTau:
        p = "Tau";
        ps = "#tau";
        break;
    }

    size_t count{};
    switch (type) {
    case LeptonChannel::ZeroLepton:
    case LeptonChannel::Unknown:
        break;
    case LeptonChannel::SingleLepton:
    case LeptonChannel::SingleElectron:
    case LeptonChannel::SingleMuon:
    case LeptonChannel::SingleTau:
        count = 1;
        break;
    case LeptonChannel::DiLepton:
    case LeptonChannel::DiElectron:
    case LeptonChannel::DiMuon:
    case LeptonChannel::DiTau:
    case LeptonChannel::ElectronMuon:
    case LeptonChannel::ElectronTau:
    case LeptonChannel::MuonTau:
        count = 2;
        break;
    case LeptonChannel::TriLepton:
    case LeptonChannel::TriElectron:
    case LeptonChannel::TriMuon:
    case LeptonChannel::TriTau:
    case LeptonChannel::ElectronDiMuon:
    case LeptonChannel::DiElectronMuon:
    case LeptonChannel::ElectronDiTau:
    case LeptonChannel::DiElectronTau:
    case LeptonChannel::MuonDiTau:
    case LeptonChannel::DiMuonTau:
    case LeptonChannel::ElectronMuonTau:
        count = 3;
        break;
    case LeptonChannel::FourLepton:
    case LeptonChannel::FourElectron:
    case LeptonChannel::FourMuon:
    case LeptonChannel::FourTau:
    case LeptonChannel::DiElectronDiMuon:
    case LeptonChannel::TriElectronMuon:
    case LeptonChannel::TriElectronTau:
    case LeptonChannel::DiElectronDiTau:
    case LeptonChannel::ElectronTriTau:
    case LeptonChannel::TriMuonElectron:
    case LeptonChannel::TriMuonTau:
    case LeptonChannel::DiMuonDiTau:
    case LeptonChannel::MuonTriTau:
    case LeptonChannel::DiElectronMuonTau:
    case LeptonChannel::ElectronDiMuonTau:
    case LeptonChannel::ElectronMuonDiTau:
        count = 4;
        break;
    case LeptonChannel::FiveLepton:
        count = 5; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        break;
    }

    switch (q) {
    case Run:
        return "Run number";
    case Event:
        return "Event number";
    case EventWeight:
        return "Event weight";
    case TruthWeight:
        return "Truth event weight";
    case MCEventWeight:
        return "MC event weight";
    case MCChannelNumber:
        return "MC channel number";
    case MCRun:
        return "MC run number";
    case Mass2l:
        return "m_{" + ps + ps + "} [GeV]";
    case Mass2lOS1:
        return "m_{" + ps + ps + "}, OS lead. pair [GeV]";
    case Mass2lOS2:
        return "m_{" + ps + ps + "}, OS sublead. pair [GeV]";
    case Mass2lOS3:
        return "m_{" + ps + ps + "}, OS third pair [GeV]";
    case Mass2lOS4:
        return "m_{" + ps + ps + "}, OS fourth pair [GeV]";
    case Mass2lSS1:
        return "m_{" + ps + ps + "}, SS lead. pair [GeV]";
    case Mass2lSS2:
        return "m_{" + ps + ps + "}, SS sublead. pair [GeV]";
    case Mass2lSS3:
        return "m_{" + ps + ps + "}, SS third pair [GeV]";
    case Mass2lSS4:
        return "m_{" + ps + ps + "}, SS fourth pair [GeV]";
    case Mass3l:
        return "m_{" + ps + ps + ps + "} [GeV]";
    case Mass4l:
        return "m_{" + ps + ps + ps + ps + "} [GeV]";
    case Mass5l:
        return "m_{" + ps + ps + ps + ps + ps + "} [GeV]";
    case Mass2j:
        return "m_{jj} [GeV]";
    case Mass2b:
        return "m_{bb} [GeV]";
    case Mass2a:
        return "m_{jj} [GeV]";
    case Mass2j2b:
        return "m_{(jjbb)} [GeV]";
    case Mass2j2l:
        return "m_{(jj" + ps + ps + ")} [GeV]";
    case Mass2j1lMax:
        return "Maximum m_{(jj" + ps + ")} [GeV]";
    case Mass2jl1:
        return "m_{(jj" + ps + "lead)} [GeV]";
    case Mass2jl2:
        return "m_{(jj" + ps + "sublead)} [GeV]";
    case Massb1l1:
        return "m_{b1l1} [GeV]";
    case Massb2l1:
        return "m_{b2l1} [GeV]";
    case MassalMax:
        return "m_{jl}^{max} [GeV]";
    case MassalMin:
        return "m_{jl}^{min} [GeV]";
    case MassblMax:
        return "m_{bl}^{max} [GeV]";
    case MassblMin:
        return "m_{bl}^{min} [GeV]";
    case MassblMinJetIndex:
        return "m_{bl}^{min} jet index";
    case MassblMinJetIndexDR:
        return "m_{bl}^{min} jet index #DeltaR";
    case Massbjj:
        return "m_{bjj} [GeV]";
    case MassblSelected:
        return "m_{bl}^{selected} [GeV]";
    case MassbWhadSelected:
        return "m^{selected}(bW_{had.}) [GeV]";
    case MassWhadbbl:
        return "m(W_{had.}bbl) [GeV]";
    case MinimaxWhadbbl:
        return "m^{minimax}(W_{had.}bbl) [GeV]";
    case MassAvgOS:
        return "Average invariant mass of OS lepton pairs [GeV]";
    case MassAvgSS:
        return "Average invariant mass of SS lepton pairs [GeV]";
    case MassWhad:
    case MassWhadForParticle:
        return "m_{W}^{had.} [GeV]";
    case MassWhadForParticleOneJet:
        return "m_{W}^{had.} (one jet) [GeV]";
    case MassWhadForParticleTwoJet:
        return "m_{W}^{had.} (two jet) [GeV]";
    case MassWlep:
    case MassWlepForParticle:
        return "m_{W}^{lep.} [GeV]";
    case MassTop:
        return "m_{top}^{had.} [GeV]";
    case MassH:
        return "m_{H}";
    case TransverseMass:
        return "m_{T} [GeV]";
    case TransverseMassMET:
        return "m_{T} + missing E_{T} [GeV]";
    case TransverseMassLep:
        return "m_{T}^{l} [GeV]";
    case TransverseMassLepMET:
        return "m_{T}^{l} + missing E_{T} [GeV]";
    case TransverseMassl1:
        return "Leading " + tolower(p) + " m_{T} [GeV]";
    case TransverseMassl2:
        return "Subleading " + tolower(p) + " m_{T} [GeV]";
    case TransverseMassl3:
        return "Third " + tolower(p) + " m_{T} [GeV]";
    case TransverseMassl4:
        return "Fourth " + tolower(p) + " m_{T} [GeV]";
    case TransverseMassb1l1:
        if (count > 1) {
            return "Leading b-jet and leading " + tolower(p) + " m_{T} [GeV]";
        } else {
            return "Leading b-jet and " + tolower(p) + " m_{T} [GeV]";
        }
    case TransverseMassb2l1:
        if (count > 1) {
            return "Subleading b-jet and leading " + tolower(p) + " m_{T} [GeV]";
        } else {
            return "Subleading b-jet and " + tolower(p) + " m_{T} [GeV]";
        }
    case TransverseMassblMax:
        return "Maximum b-jet and " + tolower(p) + " m_{T} [GeV]";
    case TransverseMassblMin:
        return "Minimum b-jet and " + tolower(p) + " m_{T} [GeV]";
    case MT2_2l:
        return "m_{T2} [GeV]";
    case aMT2_2t:
        return "Asymmetric m_{T2} [GeV]";
    case Aplanarity:
        return "Aplanarity";
    case MassMinimax:
        return "m_{b" + ps + "}^{minimax} [GeV]";
    case Mass2lMET:
        return "m_{" + ps + ps + "} + missing E_{T} [GeV]";
    case Mass3lMET:
        return "m_{" + ps + ps + ps + "} + missing E_{T} [GeV]";
    case Mass4lMET:
        return "m_{" + ps + ps + ps + ps + "} + missing E_{T} [GeV]";
    case Mass5lMET:
        return "m_{" + ps + ps + ps + ps + ps + "} + missing E_{T} [GeV]";
    case MET:
        return "Missing E_{T} [GeV]";
    case METPhi:
        return "Missing E_{T} #phi [GeV]";
    case METPerpLep:
        return "Missing E_{T} #perp [GeV]";
    case METSigHT:
        return "E_{T}^{miss} significance H_{T}";
    case METSig:
        return "E_{T}^{miss} significance";
    case METTermEl:
        return "Electron E_{T}^{miss} term [GeV]";
    case METTermMu:
        return "Muon E_{T}^{miss} term [GeV]";
    case METTermPh:
        return "Photon E_{T}^{miss} term [GeV]";
    case METTermJet:
        return "Jet E_{T}^{miss} term [GeV]";
    case METTermSoft:
        return "Soft E_{T}^{miss} term [GeV]";
    case METTight:
        return "Tight event E_{T}^{miss}";
    case METLoose:
        return "Tight + loose event E_{T}^{miss}";
    case METStrictlyLoose:
        return "Loose event E_{T}^{miss}";
    case Ht:
        return "H_{T} [GeV]";
    case HtMET:
        return "H_{T} + E_{T}^{miss} [GeV]";
    case HtLep:
        return "Lepton H_{T} [GeV]";
    case HtLepMET:
        return "Lepton H_{T} + missing E_{T} [GeV]";
    case HtLep2j:
        return "H_{T} of leptons and 2 leading light jets [GeV]";
    case HtLep2jMET:
        return "H_{T} of leptons and 2 leading light jets + missing E_{T} [GeV]";
    case HtLep2b:
        return "H_{T} of leptons and 2 leading b-jets [GeV]";
    case HtLep2bMET:
        return "H_{T} of leptons and 2 leading b-jets + missing E_{T} [GeV]";
    case HtJets:
        return "Jet H_{T} [GeV]";
    case HtLightJets:
        return "Light jet H_{T} [GeV]";
    case HtBJets:
        return "b-jet H_{T} [GeV]";
    case Ht2l:
        return "H_{T} of two " + tolower(p) + " [GeV]";
    case Ht2lOS1:
        return "H_{T} of two " + tolower(p) + ", OS lead. pair [GeV]";
    case Ht2lOS2:
        return "H_{T} of two " + tolower(p) + ", OS sublead. pair [GeV]";
    case Ht2lSS1:
        return "H_{T} of two " + tolower(p) + ", SS lead. pair [GeV]";
    case Ht2lSS2:
        return "H_{T} of two " + tolower(p) + ", SS sublead. pair [GeV]";
    case Ht2j:
        return "H_{T} of two light jets [GeV]";
    case Ht2b:
        return "H_{T} of two b-jets [GeV]";
    case PtWbWb:
        return "p_{T}(WbWb)";
    case PtWbWbNoMET:
        return "p_{T}(WbWb) without missing E_{T} [GeV]";
    case Pt2l:
        return "Di-" + tolower(p) + " p_{T} [GeV]";
    case Pt3l:
        return "Tri-" + tolower(p) + " p_{T} [GeV]";
    case Pt4l:
        return "Four-" + tolower(p) + " p_{T} [GeV]";
    case Ptl1:
        if (count > 1) {
            return "Leading " + tolower(p) + " p_{T} [GeV]";
        } else {
            return p + " p_{T} [GeV]";
        }
    case Ptl2:
        return "Subleading " + tolower(p) + " p_{T} [GeV]";
    case Ptl3:
        return "Third " + tolower(p) + " p_{T} [GeV]";
    case Ptl4:
        return "Fourth " + tolower(p) + " p_{T} [GeV]";
    case Pt2lOS1:
        return "Di-" + tolower(p) + " p_{T}, OS lead. pair [GeV]";
    case Pt2lOS2:
        return "Di-" + tolower(p) + " p_{T}, OS sublead. pair [GeV]";
    case Pt2lSS1:
        return "Di-" + tolower(p) + " p_{T}, SS lead. pair [GeV]";
    case Pt2lSS2:
        return "Di-" + tolower(p) + " p_{T}, SS sublead. pair [GeV]";
    case Pt2j:
        return "Light di-jet p_{T} [GeV]";
    case Pta1:
        return "Leading jet p_{T} [GeV]";
    case Pta2:
        return "Subleading jet p_{T} [GeV]";
    case Pta3:
        return "Third jet p_{T} [GeV]";
    case Pta4:
        return "Fourth jet p_{T} [GeV]";
    case Pta5:
        return "Fifth jet p_{T} [GeV]";
    case Pta6:
        return "Sixth jet p_{T} [GeV]";
    case Pta7:
        return "Seventh jet p_{T} [GeV]";
    case Pta8:
        return "Eight jet p_{T} [GeV]";
    case Pta9:
        return "Ninth jet p_{T} [GeV]";
    case Pta10:
        return "Tenth jet p_{T} [GeV]";
    case Etaa1:
        return "Leading jet #eta [GeV]";
    case Etaa2:
        return "Subleading jet #eta [GeV]";
    case Etaa3:
        return "Third jet #eta [GeV]";
    case Etaa4:
        return "Fourth jet #eta [GeV]";
    case Etaa5:
        return "Fifth jet #eta [GeV]";
    case Etaa6:
        return "Sixth jet #eta [GeV]";
    case Etaa7:
        return "Seventh jet #eta [GeV]";
    case Etaa8:
        return "Eight jet #eta [GeV]";
    case Etaa9:
        return "Ninth jet #eta [GeV]";
    case Etaa10:
        return "Tenth jet #eta [GeV]";
    case Phia1:
        return "Leading jet #phi [GeV]";
    case Phia2:
        return "Subleading jet #phi [GeV]";
    case Phia3:
        return "Third jet #phi [GeV]";
    case Phia4:
        return "Fourth jet #phi [GeV]";
    case Phia5:
        return "Fifth jet #phi [GeV]";
    case Phia6:
        return "Sixth jet #phi [GeV]";
    case Phia7:
        return "Seventh jet #phi [GeV]";
    case Phia8:
        return "Eight jet #phi [GeV]";
    case Phia9:
        return "Ninth jet #phi [GeV]";
    case Phia10:
        return "Tenth jet #phi [GeV]";
    case Ea1:
        return "Leading jet E [GeV]";
    case Ea2:
        return "Subleading jet E [GeV]";
    case Ea3:
        return "Third jet E [GeV]";
    case Ea4:
        return "Fourth jet E [GeV]";
    case Ea5:
        return "Fifth jet E [GeV]";
    case Ea6:
        return "Sixth jet E [GeV]";
    case Ea7:
        return "Seventh jet E [GeV]";
    case Ea8:
        return "Eight jet E [GeV]";
    case Ea9:
        return "Ninth jet E [GeV]";
    case Ea10:
        return "Tenth jet E [GeV]";	
    case Pthc1:
        return "Leading truth higgs c jet p_{T} [GeV]";
    case Pthc2:
        return "Subleading truth higgs c jet p_{T} [GeV]";
    case Etahc1:
        return "Leading truth higgs c jet eta";
    case Etahc2:
        return "Subleading truth higgs c jet eta";
    case Phihc1:
        return "Leading truth higgs c jet phi";
    case Phihc2:
        return "Subleading truth higgs c jet phi";    
    case Ehc1:
        return "Leading truth higgs c jet E";
    case Ehc2:
        return "Subleading truth higgs c jet E";
    case Ptj1:
        return "Leading light jet p_{T} [GeV]";
    case Ptj2:
        return "Subleading light jet p_{T} [GeV]";
    case Ptj3:
        return "Third light jet p_{T} [GeV]";
    case Ptj4:
        return "Fourth light jet p_{T} [GeV]";
    case Pt2b:
        return "b-jet pair p_{T} [GeV]";
    case Ptb1:
        return "Leading b-jet p_{T} [GeV]";
    case Ptb2:
        return "Subleading b-jet p_{T} [GeV]";
    case Ptb1b2Asymmetry:
        return "Leading and subleading b-jet asymmetry [%]";
    case Ptb1b2Fraction:
        return "Leading and subleading b-jet p_{T} fraction [%]";
    case PtOWj1:
        return "p_{T} of the leading jet outside W [GeV]";
    case PtOWj2:
        return "p_{T} of the subleading jet outside W [GeV]";
    case Ptbjj:
        return "Highest p_{T}(bjj) [GeV]";
    case PtblSelected:
        return "p_{T}^{selected}(bl) [GeV]";
    case PtWhadbbl:
        return "p_{T}({W_{had.}bbl) [GeV]";
    case PtbWhadSelected:
        return "p_{T}^{selected}(bW_{had.}) [GeV]";
    case PtWhad:
    case PtWhadForParticle:
        return "Hadronic W p_{T} [GeV]";
    case PtWhadForParticleOneJet:
        return "Hadronic W p_{T} (one jet) [GeV]";
    case PtWhadForParticleTwoJet:
        return "Hadronic W p_{T} (two jet) [GeV]";
    case PtWlep:
    case PtWlepForParticle:
        return "Leptonic W p_{T} [GeV]";
    case PtWj1:
        return "Leading W jet p_{T} [GeV]";
    case PtWj2:
        return "Subleading W jet p_{T} [GeV]";
    case PtTop:
        return "Hadronic top p_{T} [GeV]";
    case PtH:
        return "Higgs p_{T} [GeV]";
    case PtHj1:
        return "First Higgs-jet p_{T} [GeV]";
    case PtHj2:
        return "Second Higgs-jet p_{T} [GeV]";
    case Ptph1:
        return "Leading photon p_{T} [GeV]";
    case PtTight:
        return "Tight " + tolower(p) + " p_{T} [GeV]";
    case PtLoose:
        return "Tight + loose " + tolower(p) + " p_{T} [GeV]";
    case PtStrictlyLoose:
        return "Loose " + tolower(p) + " p_{T} [GeV]";
    case PtResMuon:
        return "Muon momentum resolution";
    case PtLep:
        return "Lepton p_{T}";
    case Eta2l:
        return "Di-" + tolower(p) + " #eta";
    case Eta3l:
        return "Tri-" + tolower(p) + " #eta";
    case Eta4l:
        return "Four-" + tolower(p) + " #eta";
    case Etal1:
        if (count > 1) {
            return "Leading " + tolower(p) + " #eta";
        } else {
            return p + " #eta";
        }
    case Etal2:
        return "Subleading " + tolower(p) + " #eta";
    case Etal3:
        return "Third " + tolower(p) + " #eta";
    case Etal4:
        return "Fourth " + tolower(p) + " #eta";
    case Eta2j:
        return "Light di-jet #eta";
    case Etaj1:
        return "Leading light jet #eta";
    case Etaj2:
        return "Subleading light jet #eta";
    case Etaj3:
        return "Third light jet #eta";
    case Etaj4:
        return "Fourth light jet #eta";
    case Eta2b:
        return "Di-b-jet #eta";
    case Etab1:
        return "Leading b-jet #eta";
    case Etab2:
        return "Subleading b-jet #eta";
    case EtaOWj1:
        return "#eta of the leading jet outside W";
    case EtaOWj2:
        return "#eta of the subleading jet outside W";
    case EtablSelected:
        return "Selected bl pair #eta";
    case EtaWhadbbl:
        return "W_{had.}bbl #eta";
    case EtabWhadSelected:
        return "Selected bW_{had.} #eta";
    case EtaWhad:
    case EtaWhadForParticle:
        return "Hadronic W #eta";
    case EtaWhadForParticleOneJet:
        return "Hadronic W (one jet) #eta";
    case EtaWhadForParticleTwoJet:
        return "Hadronic W (two jet) #eta";
    case EtaWlep:
    case EtaWlepForParticle:
        return "Leptonic W #eta";
    case EtaWj1:
        return "Leading W jet #eta";
    case EtaWj2:
        return "Subleading W jet #eta";
    case EtaTop:
        return "Hadronic top #eta";
    case Etaph1:
        return "Leading photon #eta";
    case EtaTight:
        return "Tight " + tolower(p) + " #eta";
    case EtaLoose:
        return "Tight + loose " + tolower(p) + " #eta";
    case EtaStrictlyLoose:
        return "Loose " + tolower(p) + " #eta";
    case EtaCCTight:
        return "Tight " + tolower(p) + " Calo-Cluster #eta";
    case EtaCCLoose:
        return "Tight + Loose " + tolower(p) + " Calo-Cluster #eta";
    case EtaCCStrictlyLoose:
        return "Loose " + tolower(p) + " Calo-Cluster #eta";
    case Rapiditybl:
        return "bl y";
    case RapidityWhadbbl:
        return "W_{had.}bbl y";
    case RapiditybWhad:
        return "bW_{had.} y";
    case RapidityWhad:
    case RapidityWhadForParticle:
        return "Hadronic W y";
    case RapidityWhadForParticleOneJet:
        return "Hadronic W (one jet) y";
    case RapidityWhadForParticleTwoJet:
        return "Hadronic W (two jet) y";
    case RapidityWlep:
    case RapidityWlepForParticle:
        return "Leptonic W y";
    case Phi2l:
        return "Di-" + tolower(p) + " #phi";
    case Phi3l:
        return "Tri-" + tolower(p) + " #phi";
    case Phi4l:
        return "Four-" + tolower(p) + " #phi";
    case Phil1:
        if (count > 1) {
            return "Leading " + tolower(p) + " #phi";
        } else {
            return p + " #phi";
        }
    case Phil2:
        return "Subleading " + tolower(p) + " #phi";
    case Phil3:
        return "Third " + tolower(p) + " #phi";
    case Phil4:
        return "Fourth " + tolower(p) + " #phi";
    case Phi2j:
        return "Light di-jet #phi";
    case Phij1:
        return "Leading light jet #phi";
    case Phij2:
        return "Subleading light jet #phi";
    case Phij3:
        return "Third light jet #phi";
    case Phij4:
        return "Fourth light jet #phi";
    case Phi2b:
        return "b-jet pair #phi";
    case Phib1:
        return "Leading b-jet #phi";
    case Phib2:
        return "Subleading b-jet #phi";
    case PhiOWj1:
        return "#phi of the leading jet outside W";
    case PhiOWj2:
        return "#phi of the subleading jet outside W";
    case PhiWhad:
    case PhiWhadForParticle:
        return "Hadronic W #phi";
    case PhiWlep:
    case PhiWlepForParticle:
        return "Leptonic W #phi";
    case PhiWj1:
        return "Leading W jet #phi";
    case PhiWj2:
        return "Subleading W jet #phi";
    case PhiTop:
        return "Hadronic top #phi";
    case Phiph1:
        return "Leading photon #phi";
    case DeltaEta2l12:
        return "#Delta#eta(lead. lep., sublead. lep.)";
    case DeltaEta2l13:
        return "#Delta#eta(lead. lep., third lep.)";
    case DeltaEta2l23:
        return "#Delta#eta(sublead. lep., third lep.)";
    case DeltaPhi2l12:
        return "#Delta#phi(lead. lep., sublead. lep.)";
    case DeltaPhi2l13:
        return "#Delta#phi(lead. lep., third lep.)";
    case DeltaPhi2l23:
        return "#Delta#phi(sublead. lep., third lep.)";
    case DeltaEta2j:
        return "#Delta#eta(jj)";
    case DeltaPhi2j:
        return "#Delta#phi(jj)";
    case DeltaPhij1l1:
        return "#Delta#phi(j" + ps + ")";
    case DeltaR2l12:
        return "#DeltaR(lead. lep., sublead. lep.)";
    case DeltaR2l13:
        return "#DeltaR(lead. lep., third lep.)";
    case DeltaR2l23:
        return "#DeltaR(sublead. lep., third lep.)";
    case DeltaR2lOS1:
        return "#DeltaR OS lead. lep. pair";
    case DeltaR2lOS2:
        return "#DeltaR OS sublead. lep. pair";
    case DeltaR2lSS1:
        return "#DeltaR SS lead. lep. pair";
    case DeltaR2lSS2:
        return "#DeltaR SS sublead. lep. pair";
    case DeltaR2j:
        return "#DeltaR(jj)";
    case DeltaR2jCl:
        return "#DeltaR between the light di-jet system and the closest " + tolower(p);
    case DeltaRj1Cl:
        return "#DeltaR between the leading light jet and the closest " + tolower(p);
    case DeltaRj2Cl:
        return "#DeltaR between the subleading light jet and the closest " + tolower(p);
    case DeltaR2jW:
        return "#DeltaR between hadronic W jets";
    case DeltaR2jTop:
        return "#DeltaR between hadronic top jets";
    case DeltaR2jH:
        return "#DeltaR between Higgs jets";
    case DeltaR2b:
        return "#DeltaR(bb)";
    case DeltaR2bl1:
        if (count > 1) {
            return "#DeltaR between the b-jet pair and the leading " + tolower(p);
        } else {
            return "#DeltaR between the b-jet pair and the " + tolower(p);
        }
    case DeltaRb1l1:
        if (count > 1) {
            return "#DeltaR between the leading b-jet and the leading " + tolower(p);
        } else {
            return "#DeltaR between the leading b-jet and the " + tolower(p);
        }
    case DeltaRb2l1:
        if (count > 1) {
            return "#DeltaR between the subleading b-jet and the leading " + tolower(p);
        } else {
            return "#DeltaR between the subleading b-jet and the " + tolower(p);
        }
    case DeltaRblC:
        return "Smallest #DeltaR between a b-jet and a " + tolower(p);
    case DeltaRbjj:
        return "Average #DeltaR between a b-jet and two light jets";
    case DeltaRblSelected:
        return "#DeltaR between selected b-jet and " + tolower(p);
    case DeltaRbWhadSelected:
        return "#DeltaR between selected b-jet and W_{had.}";
    case DeltaPhiMET2l:
        return "#Delta#phi between E_{T}^{miss} and the di-" + tolower(p) + " system";
    case DeltaPhiMET3l:
        return "#Delta#phi between E_{T}^{miss} and the tri-" + tolower(p) + " system";
    case DeltaPhiMET4l:
        return "#Delta#phi between E_{T}^{miss} and the four-" + tolower(p) + " system";
    case DeltaPhiMETl1:
        return "#Delta#phi between E_{T}^{miss} and the leading " + tolower(p);
    case DeltaPhiMETl2:
        return "#Delta#phi between E_{T}^{miss} and the subleading " + tolower(p);
    case DeltaPhiMETl3:
        return "#Delta#phi between E_{T}^{miss} and the third " + tolower(p);
    case DeltaPhiMETl4:
        return "#Delta#phi between E_{T}^{miss} and the fourth " + tolower(p);
    case DeltaPhiMETCl:
        return "#Delta#phi between E_{T}^{miss} and the closest " + tolower(p);
    case DeltaPhiMET2j:
        return "#Delta#phi between E_{T}^{miss} and the light di-jet system";
    case DeltaPhiMETa1:
        return "#Delta#phi between p_{T}^{miss} and the leading jet";
    case DeltaPhiMETa2:
        return "#Delta#phi between p_{T}^{miss} and the subleading jet";
    case DeltaPhiMETa3:
        return "#Delta#phi between p_{T}^{miss} and the 3rd leading jet";
    case DeltaPhiMETa4:
        return "#Delta#phi between p_{T}^{miss} and the 4th leading jet";
    case CharmQuantileHj1:
        return "First c-jet quantile";
    case CharmQuantileHj2:
        return "Second c-jet quantile";
    case FlavourLabelj1:
        return "Leading light jet flavour label";
    case FlavourLabelj2:
        return "Subleading light jet flavour label";
    case FlavourLabelb1:
        return "Leading b-jet flavour label";
    case FlavourLabelb2:
        return "Subleading b-jet flavour label";
    case FlavourLabelMassblMax:
        return "b-jet flavour label in m_{bl}^{max}";
    case FlavourLabelMassblMin:
        return "b-jet flavour label in m_{bl}^{min}";
    case FlavourLabelTruthMassblMin:
        return "b-jet flavour label in truth m_{bl}^{min}";
    case FlavourLabelTransverseMassblMax:
        return "b-jet flavour label in maximum b-jet and " + tolower(p) + " m_{T}";
    case FlavourLabelTransverseMassblMin:
        return "b-jet flavour label in minimum b-jet and " + tolower(p) + " m_{T}";
    case TruthLabelj1:
        return "Leading light jet truth label";
    case TruthLabelj2:
        return "Subleading light jet truth label";
    case TruthLabelb1:
        return "Leading b-jet truth label";
    case TruthLabelb2:
        return "Subleading b-jet truth label";
    case TruthLabelWj1:
        return "Leading W jet truth label";
    case TruthLabelWj2:
        return "Subleading W jet truth label";
    case TruthLabelMassblMax:
        return "b-jet truth label in m_{bl}^{max}";
    case TruthLabelMassblMin:
        return "b-jet truth label in m_{bl}^{min}";
    case TruthLabelTruthMassblMin:
        return "b-jet truth label in truth m_{bl}^{min}";
    case TruthLabelTransverseMassblMax:
        return "b-jet truth label in maximum b-jet and " + tolower(p) + " m_{T}";
    case TruthLabelTransverseMassblMin:
        return "b-jet truth label in minimum b-jet and " + tolower(p) + " m_{T}";
    case TruthWCandidate:
        return "Truth W candidate";
    case TruthPtWhad:
        return "Truth parton level hadronic W p_{T} [GeV]";
    case TruthPtParticleWhad:
        return "Truth hadronic W p_{T} [GeV]";
    case TruthPtParticleWhadOneJet:
        return "Truth hadronic W (one jet) p_{T} [GeV]";
    case TruthPtParticleWhadTwoJet:
        return "Truth hadronic W (two jet) p_{T} [GeV]";
    case TruthPtWlep:
        return "Truth parton level leptonic W p_{T} [GeV]";
    case TruthPtParticleWlep:
        return "Truth leptonic W p_{T} [GeV]";
    case TruthPt2l:
        return "Truth di-" + tolower(p) + " p_{T} [GeV]";
    case TruthPt3l:
        return "Truth tri-" + tolower(p) + " p_{T} [GeV]";
    case TruthPt4l:
        return "Truth four-" + tolower(p) + " p_{T} [GeV]";
    case TruthPtl1:
        if (count > 1) {
            return "Leading truth " + tolower(p) + " p_{T} [GeV]";
        } else {
            return "Truth " + tolower(p) + " p_{T} [GeV]";
        }
    case TruthPtl2:
        return "Subleading truth " + tolower(p) + " p_{T} [GeV]";
    case TruthPtl3:
        return "Third truth " + tolower(p) + " p_{T} [GeV]";
    case TruthPtl4:
        return "Fourth truth " + tolower(p) + " p_{T} [GeV]";
    case TruthPt2j:
        return "Truth light di-jet p_{T} [GeV]";
    case TruthPta1:
        return "Leading truth jet p_{T} [GeV]";
    case TruthPta2:
        return "Subleading truth jet p_{T} [GeV]";
    case TruthPta3:
        return "Third truth jet p_{T} [GeV]";
    case TruthPta4:
        return "Fourth truth jet p_{T} [GeV]";
    case TruthPta5:
        return "Fifth truth jet p_{T} [GeV]";
    case TruthPta6:
        return "Sixth truth jet p_{T} [GeV]";
    case TruthPtj1:
        return "Leading truth light jet p_{T} [GeV]";
    case TruthPtj2:
        return "Subleading truth light jet p_{T} [GeV]";
    case TruthPtj3:
        return "Third truth light jet p_{T} [GeV]";
    case TruthPtj4:
        return "Fourth truth light jet p_{T} [GeV]";
    case TruthPt2b:
        return "Truth b-jet pair p_{T} [GeV]";
    case TruthPtb1:
        return "Leading truth b-jet p_{T} [GeV]";
    case TruthPtb2:
        return "Subleading truth b-jet p_{T} [GeV]";
    case TruthPtb1b2Asymmetry:
        return "Truth leading and subleading b-jet asymmetry [%]";
    case TruthPtb1b2Fraction:
        return "Truth leading and subleading b-jet p_{T} fraction [%]";
    case TruthPtOWj1:
        return "p_{T} of the leading truth jet outside W [GeV]";
    case TruthPtOWj2:
        return "p_{T} of the subleading truth jet outside W [GeV]";
    case TruthPtParticleblSelected:
        return "Truth p_{T}^{selected}(bl) [GeV]";
    case TruthPtParticlebWhadSelected:
        return "Truth p_{T}^{selected}(bW_{had.}) [GeV]";
    case TruthPtParticleWhadbbl:
        return "Truth p_{T}(W_{had.}bbl) [GeV]";
    case TruthEtaWhad:
        return "Truth parton level hadronic W #eta";
    case TruthEtaParticleWhad:
        return "Truth hadronic W #eta";
    case TruthEtaParticleWhadOneJet:
        return "Truth hadronic W (one jet) #eta";
    case TruthEtaParticleWhadTwoJet:
        return "Truth hadronic W (two jet) #eta";
    case TruthEtaWlep:
        return "Truth parton level leptonic W #eta";
    case TruthEtaParticleWlep:
        return "Truth leptonic W #eta";
    case TruthEta2l:
        return "Truth di-" + tolower(p) + " #eta";
    case TruthEta3l:
        return "Truth tri-" + tolower(p) + " #eta";
    case TruthEta4l:
        return "Truth four-" + tolower(p) + " #eta";
    case TruthEtal1:
        if (count > 1) {
            return "Leading truth " + tolower(p) + " #eta";
        } else {
            return "Truth " + tolower(p) + " #eta";
        }
    case TruthEtal2:
        return "Subleading truth " + tolower(p) + " #eta";
    case TruthEtal3:
        return "Third truth " + tolower(p) + " #eta";
    case TruthEtal4:
        return "Fourth truth " + tolower(p) + " #eta";
    case TruthEta2j:
        return "Truth light di-jet #eta";
    case TruthEtaj1:
        return "Leading truth light jet #eta";
    case TruthEtaj2:
        return "Subleading truth light jet #eta";
    case TruthEtaj3:
        return "Third truth light jet #eta";
    case TruthEtaj4:
        return "Fourth truth light jet #eta";
    case TruthEta2b:
        return "Truth b-jet pair #eta";
    case TruthEtab1:
        return "Leading truth b-jet #eta";
    case TruthEtab2:
        return "Subleading truth b-jet #eta";
    case TruthEtaOWj1:
        return "Leading truth outside-W-jet #eta";
    case TruthEtaOWj2:
        return "Subleading truth outside-W-jet #eta";
    case TruthEtaParticleblSelected:
        return "Truth selected bl #eta";
    case TruthEtaParticlebWhadSelected:
        return "Truth selected bW_{had.} #eta";
    case TruthEtaParticleWhadbbl:
        return "Truth W_{had.}bbl #eta";
    case TruthRapidityWhad:
        return "Truth parton level hadronic W y";
    case TruthRapidityParticleWhad:
        return "Truth hadronic W y";
    case TruthRapidityParticleWhadOneJet:
        return "Truth hadronic W (one jet) y";
    case TruthRapidityParticleWhadTwoJet:
        return "Truth hadronic W (two jet) y";
    case TruthRapidityWlep:
        return "Truth parton level leptonic W y";
    case TruthRapidityParticleWlep:
        return "Truth leptonic W y";
    case TruthRapidityParticlebl:
        return "Truth bl y";
    case TruthRapidityParticlebWhad:
        return "Truth bW_{had.} y";
    case TruthRapidityParticleWhadbbl:
        return "Truth W_{had.}bbl y";
    case TruthPhiWhad:
        return "Truth parton level hadronic W #phi";
    case TruthPhiParticleWhad:
        return "Truth hadronic W #phi";
    case TruthPhiWlep:
        return "Truth parton level leptonic W #phi";
    case TruthPhiParticleWlep:
        return "Truth leptonic W #phi";
    case TruthPhi2l:
        return "Truth di-" + tolower(p) + " #phi";
    case TruthPhi3l:
        return "Truth tri-" + tolower(p) + " #phi";
    case TruthPhi4l:
        return "Truth four-" + tolower(p) + " #phi";
    case TruthPhil1:
        if (count > 1) {
            return "Leading truth " + tolower(p) + " #phi";
        } else {
            return "Truth " + tolower(p) + " #phi";
        }
    case TruthPhil2:
        return "Subleading truth " + tolower(p) + " #phi";
    case TruthPhil3:
        return "Third truth " + tolower(p) + " #phi";
    case TruthPhil4:
        return "Fourth truth " + tolower(p) + " #phi";
    case TruthPhi2j:
        return "Truth light di-jet #phi";
    case TruthPhij1:
        return "Leading truth light jet #phi";
    case TruthPhij2:
        return "Subleading truth light jet #phi";
    case TruthPhij3:
        return "Third truth light jet #phi";
    case TruthPhij4:
        return "Fourth truth light jet #phi";
    case TruthPhi2b:
        return "Truth b-jet pair #phi";
    case TruthPhib1:
        return "Leading truth b-jet #phi";
    case TruthPhib2:
        return "Subleading truth b-jet #phi";
    case TruthPhiOWj1:
        return "#phi of the leading truth jet outside W";
    case TruthPhiOWj2:
        return "#phi of the subleading truth jet outside W";
    case TruthMET:
        return "Truth missing E_{T} [GeV]";
    case TruthMETPhi:
        return "Truth missing E_{T} #phi [GeV]";
    case TruthMass2b:
        return "Truth m_{bb} [GeV]";
    case TruthMassb1l1:
        return "Truth m_{b1l1} [GeV]";
    case TruthMassb2l1:
        return "Truth m_{b2l1} [GeV]";
    case TruthMassalMax:
        return "Truth m_{jl}^{max} [GeV]";
    case TruthMassalMin:
        return "Truth m_{jl}^{min} [GeV]";
    case TruthMassblMax:
        return "Truth m_{bl}^{max} [GeV]";
    case TruthMassblMin:
        return "Truth m_{bl}^{min} [GeV]";
    case TruthMassblMinJetIndex:
        return "Truth m_{bl}^{min} jet index";
    case TruthMassblMinJetIndexDR:
        return "Truth m_{bl}^{min} jet index #DeltaR";
    case TruthMassParticleblSelected:
        return "Truth m_{bl}^{selected} [GeV]";
    case TruthMassParticlebWhadSelected:
        return "Truth m^{selected}(bW_{had.}) [GeV]";
    case TruthMassParticleWhadbbl:
        return "Truth m(W_{had.}bbl) [GeV]";
    case TruthMinimaxParticleWhadbbl:
        return "Truth m^{minimax}(W_{had.}bbl) [GeV]";
    case TruthMassWhad:
        return "Truth parton level m(W_{had.}) [GeV]";
    case TruthMassParticleWhad:
        return "Truth m(W_{had.}) [GeV]";
    case TruthMassParticleWhadOneJet:
        return "Truth m(W_{had.}) (one jet) [GeV]";
    case TruthMassParticleWhadTwoJet:
        return "Truth m(W_{had.}) (two jet) [GeV]";
    case TruthMassWlep:
        return "Truth parton level m(W_{lep.}) [GeV]";
    case TruthMassParticleWlep:
        return "Truth m(W_{lep.}) [GeV]";
    case TruthTransverseMass:
        return "Truth m_{T} [GeV]";
    case TruthTransverseMassMET:
        return "Truth m_{T} + missing E_{T} [GeV]";
    case TruthTransverseMassLep:
        return "Truth lepton m_{T} [GeV]";
    case TruthTransverseMassLepMET:
        return "Truth lepton m_{T} + missing E_{T} [GeV]";
    case TruthTransverseMassb1l1:
        if (count > 1) {
            return "Truth leading b-jet and leading " + tolower(p) + " m_{T} [GeV]";
        } else {
            return "Truth leading b-jet and " + tolower(p) + " m_{T} [GeV]";
        }
    case TruthTransverseMassb2l1:
        if (count > 1) {
            return "Truth subleading b-jet and leading " + tolower(p) + " m_{T} [GeV]";
        } else {
            return "Truth subleading b-jet and " + tolower(p) + " m_{T} [GeV]";
        }
    case TruthTransverseMassblMax:
        return "Truth maximum b-jet and " + tolower(p) + " m_{T} [GeV]";
    case TruthTransverseMassblMin:
        return "Truth minimum b-jet and " + tolower(p) + " m_{T} [GeV]";
    case TruthAMT2_2t:
        return "Truth asymmetric m_{T2} [GeV]";
    case TruthDeltaR2b:
        return "Truth #DeltaR(bb)";
    case TruthDeltaR2bl1:
        if (count > 1) {
            return "#DeltaR between the truth b-jet pair and the leading truth " + tolower(p);
        } else {
            return "#DeltaR between the truth b-jet pair and the truth" + tolower(p);
        }
    case TruthDeltaRParticleblSelected:
        return "Truth #DeltaR between selected b-jet and " + tolower(p);
    case TruthDeltaRParticlebWhadSelected:
        return "Truth #DeltaR between selected b-jet and W_{had.}";
    case GenFiltHT:
        return "Generator filter H_{T} [MeV]";
    case GenFiltMET:
        return "Generator filter missing E_{T} [MeV]";
    case NLeptons:
        return "Lepton multiplicity";
    case NElectrons:
        return "Electron multiplicity";
    case NMuons:
        return "Muon multiplicity";
    case NPhotons:
        return "Photon multiplicity";
    case NJets:
        return "Jet multiplicity";
    case NLightJets:
        return "Light jet multiplicity";
    case NBJets:
        return "b-jet multiplicity";
    case NCJets:
        return "c-jet multiplicity";
    case NBCJets:
        return "b/c-jet multiplicity";
    case NJetsOutsideW:
        return "Jet outside W multiplicity";
    case NTopHad:
        return "Hadronic top multiplicity";
    case NWBosons:
        return "W boson multiplicity";
    case NZBosonsLep:
        return "Z boson multiplicity (leptonic)";
    case NZBosonsHad:
        return "Z boson multiplicity (hadronic)";
    case NHBosons:
        return "H boson multiplicity";
    case NWHBosons:
        return "W and H boson multiplicity";
    case NTruthLeptons:
        return "Truth lepton multiplicity";
    case NTruthElectrons:
        return "Truth electron multiplicity";
    case NTruthMuons:
        return "Truth muon multiplicity";
    case NTruthJets:
        return "Truth jet multiplicity";
    case NTruthLightJets:
        return "Truth light jet multiplicity";
    case NTruthBJets:
        return "Truth b-jet multiplicity";
    case NTruthBJetsHF:
        return "Truth heavy flavour b-jet multiplicity";
    case NTruthCJetsHF:
        return "Truth heavy flavour c-jet multiplicity";
    case Mu:
        return "Interactions per bunch crossing #mu";
    case MLScore:
        return "MVA score";
    case MLMass:
        return "True mass";
    case SecondaryMLMass:
        return "Second true mass";
    case FakeRateSpecial:
        return p + " fake rate";
    case FakeFactorSpecial:
        return p + " fake-factor";
    case WWClassification:
        return "WW classification";
    case JetTruthClassification:
        return "Jet truth classification";
    case BJetTruthClassification:
        return "b-jet truth classification";
    case JetFlavourClassification:
        return "Jet flavour classification";
    case BJetFlavourClassification:
        return "b-jet flavour classification";
    case LeptonClassification:
        return p + " classification";
    case ElectronClassification:
        return "Electron classification";
    case MuonClassification:
        return "Muon classification";
    case Pba1:
        return "p_b jet 1";
    case Pba2:
        return "p_b jet 2";
    case Pba3:
        return "p_b jet 3";
    case Pba4:
        return "p_b jet 4";
    case Pba5:
        return "p_b jet 5";
    case Pba6:
        return "p_b jet 6";
    case Pba7:
        return "p_b jet 7";
    case Pba8:
        return "p_b jet 8";
    case Pba9:
        return "p_b jet 9";
    case Pba10:
        return "p_b jet 10";
    case Pca1:
        return "p_c jet 1";
    case Pca2:
        return "p_c jet 2";
    case Pca3:
        return "p_c jet 3";
    case Pca4:
        return "p_c jet 4";
    case Pca5:
        return "p_c jet 5";
    case Pca6:
        return "p_c jet 6";
    case Pca7:
        return "p_c jet 7";
    case Pca8:
        return "p_c jet 8";
    case Pca9:
        return "p_c jet 9";
    case Pca10:
        return "p_c jet 10";
    case Pua1:
        return "p_u jet 1";
    case Pua2:
        return "p_u jet 2";
    case Pua3:
        return "p_u jet 3";
    case Pua4:
        return "p_u jet 4";
    case Pua5:
        return "p_u jet 5";
    case Pua6:
        return "p_u jet 6";
    case Pua7:
        return "p_u jet 7";
    case Pua8:
        return "p_u jet 8";
    case Pua9:
        return "p_u jet 9";
    case Pua10:
        return "p_u jet 10";
    case Ptaua1:
        return "p_tau jet 1";
    case Ptaua2:
        return "p_tau jet 2";
    case Ptaua3:
        return "p_tau jet 3";
    case Ptaua4:
        return "p_tau jet 4";
    case Ptaua5:
        return "p_tau jet 5";
    case Ptaua6:
        return "p_tau jet 6";
    case Ptaua7:
        return "p_tau jet 7";
    case Ptaua8:
        return "p_tau jet 8";
    case Ptaua9:
        return "p_tau jet 9";
    case Ptaua10:
        return "p_tau jet 10";
    case TruthFlava1:
        return "Truth Flavor jet 1";
    case TruthFlava2:
        return "Truth Flavor jet 2";
    case TruthFlava3:
        return "Truth Flavor jet 3";
    case TruthFlava4:
        return "Truth Flavor jet 4";
    case TruthFlava5:
        return "Truth Flavor jet 5";
    case TruthFlava6:
        return "Truth Flavor jet 6";
    case TruthFlava7:
        return "Truth Flavor jet 7";
    case TruthFlava8:
        return "Truth Flavor jet 8";
    case TruthFlava9:
        return "Truth Flavor jet 9";
    case TruthFlava10:
        return "Truth Flavor jet 10";
    case YieldSpecial:
    case TruthIgnored:
    case SysSpecial:
        return "";
    case Unknown:
        break;
    }

    throw QuantityError("unknown");
}

std::string latex(Type q)
{
    switch (q) {
    case Mass2l:
        return R"(\(m_{ll}\))";
    case Mass2lOS1:
        return R"(\(m_{ll}\) OS lead. pair)";
    case Mass2lOS2:
        return R"(\(m_{ll}\) OS sublead. pair)";
    case Mass2lOS3:
        return R"(\(m_{ll}\) OS third pair)";
    case Mass2lOS4:
        return R"(\(m_{ll}\) OS fourth pair)";
    case Mass2lSS1:
        return R"(\(m_{ll}\) SS lead. pair)";
    case Mass2lSS2:
        return R"(\(m_{ll}\) SS sublead. pair)";
    case Mass2lSS3:
        return R"(\(m_{ll}\) SS third pair)";
    case Mass2lSS4:
        return R"(\(m_{ll}\) SS fourth pair)";
    case Mass3l:
        return R"(\(m_{lll}\))";
    case Mass4l:
        return R"(\(m_{llll}\))";
    case Mass5l:
        return R"(\(m_{lllll}\))";
    case Mass2j:
        return R"(\(m_{jj}\))";
    case Mass2b:
        return R"(\(m_{bb}\))";
    case Mass2a:
        return R"(\(m_{jj}\))";
    case Mass2j2b:
        return R"(\(m_{(jjbb)}\))";
    case Mass2j2l:
        return R"(\(m_{(jjll)}\))";
    case Mass2j1lMax:
        return R"(Maximum \(m_{(jjl)}\))";
    case Mass2jl1:
        return R"(\(m_{(jjl_\mathrm{lead})}\)";
    case Mass2jl2:
        return R"(\(m_{(jjl_mathrm{sublead})}\)";
    case Massb1l1:
        return R"(\(m_{b1l1}\))";
    case Massb2l1:
        return R"(\(m_{b2l1}\))";
    case MassalMax:
        return R"(\(m_{jl}^\mathrm{max}\))";
    case MassalMin:
        return R"(\(m_{jl}^\mathrm{min}\))";
    case MassblMax:
        return R"(\(m_{bl}^\mathrm{max}\))";
    case MassblMin:
        return R"(\(m_{bl}^\mathrm{min}\))";
    case MassblMinJetIndex:
        return R"(\(m_{bl}^\mathrm{min}\) jet index)";
    case MassblMinJetIndexDR:
        return R"(\(m_{bl}^\mathrm{min}\) jet index using \(\Delta R\))";
    case Massbjj:
        return R"(\(m_{bjj}\))";
    case MassblSelected:
        return R"(\(m_{bl}^\mathrm{selected}\))";
    case MassbWhadSelected:
        return R"(\(m^\mathrm{selected}(bW_\mathrm{had.})\))";
    case MassWhadbbl:
        return R"(\(m(W_\mathrm{had.}bbl)\))";
    case MinimaxWhadbbl:
        return R"(\(m^\mathrm{minimax}(W_\mathrm{had.}bbl)\))";
    case MassAvgOS:
        return R"(Average OS \(m_{ll}\))";
    case MassAvgSS:
        return R"(Average SS \(m_{ll}\))";
    case MassWhad:
    case MassWhadForParticle:
        return R"(\(m_{W}^\mathrm{had.}\))";
    case MassWhadForParticleOneJet:
        return R"(\(m_{W}^\mathrm{had.}\) (one jet))";
    case MassWhadForParticleTwoJet:
        return R"(\(m_{W}^\mathrm{had.}\) (two jet))";
    case MassWlep:
    case MassWlepForParticle:
        return R"(\(m_{W}^\mathrm{lep.}\))";
    case MassTop:
        return R"(\(m_\mathrm{top}^\mathrm{had.}\))";
    case MassH:
        return R"(\(m_H\))";
    case TransverseMass:
        return R"(\(m_\mathrm{T}\))";
    case TransverseMassMET:
        return R"(\(m_\mathrm{T}\) + missing \(E_\mathrm{T}\))";
    case TransverseMassLep:
        return R"(Lepton \(m_\mathrm{T}\))";
    case TransverseMassLepMET:
        return R"(Lepton \(m_\mathrm{T}\) + missing \(E_\mathrm{T}\))";
    case TransverseMassl1:
        return R"(Leading lepton \(m_\mathrm{T}\))";
    case TransverseMassl2:
        return R"(Subleading lepton \(m_\mathrm{T}\))";
    case TransverseMassl3:
        return R"(Third lepton \(m_\mathrm{T}\))";
    case TransverseMassl4:
        return R"(Fourth lepton \(m_\mathrm{T}\))";
    case TransverseMassb1l1:
        return R"(Leading \(b\)-jet and leading lepton \(m_\mathrm{T}\))";
    case TransverseMassb2l1:
        return R"(Subleading \(b\)-jet and leading lepton \(m_\mathrm{T}\))";
    case TransverseMassblMax:
        return R"(Maximum \(b\)-jet and lepton \(m_\mathrm{T}\))";
    case TransverseMassblMin:
        return R"(Minimum \(b\)-jet and lepton \(m_\mathrm{T}\))";
    case MT2_2l:
        return R"(\(m_\mathrm{T2}\))";
    case aMT2_2t:
        return R"(Asymmetric \(m_\mathrm{T2}\))";
    case MassMinimax:
        return R"(\(m_{bl}^{\mathrm{minimax}})";
    case Mass2lMET:
        return R"(\(m_{ll}\) + missing \(E_\mathrm{T}\))";
    case Mass3lMET:
        return R"(\(m_{lll}\) + missing \(E_\mathrm{T}\))";
    case Mass4lMET:
        return R"(\(m_{llll}\) + missing \(E_\mathrm{T}\))";
    case Mass5lMET:
        return R"(\(m_{lllll}\) + missing \(E_\mathrm{T}\))";
    case MET:
        return R"(Missing \(E_\mathrm{T}\))";
    case METPhi:
        return R"(Missing \(E_\mathrm{T}\) \(\phi\))";
    case METPerpLep:
        return R"(Missing \(E_\mathrm{T}\) \(\perp\))";
    case METSigHT:
        return R"(\(E_\mathrm{T}^\mathrm{miss}\) significance H_{T})";
    case METSig:
        return R"(\(E_\mathrm{T}^\mathrm{miss}\) significance)";
    case METTermEl:
        return R"(Electron \(E_\mathrm{T}^\mathrm{miss}\) term)";
    case METTermMu:
        return R"(Muon \(E_\mathrm{T}^\mathrm{miss}\) term)";
    case METTermPh:
        return R"(Photon \(E_\mathrm{T}^\mathrm{miss}\) term)";
    case METTermJet:
        return R"(Jet \(E_\mathrm{T}^\mathrm{miss}\) term)";
    case METTermSoft:
        return R"(Soft \(E_\mathrm{T}^\mathrm{miss}\) term)";
    case METTight:
        return R"(Tight event \(E_\mathrm{T}^\mathrm{miss}\))";
    case METLoose:
        return R"(Tight + loose event \(E_\mathrm{T}^\mathrm{miss}\))";
    case METStrictlyLoose:
        return R"(Loose event \(E_\mathrm{T}^\mathrm{miss}\))";
    case Ht:
        return R"(\(H_\mathrm{T}\))";
    case HtMET:
        return R"(\(H_\mathrm{T}\) + \(E_\mathrm{T}^\mathrm{miss}\))";
    case HtLep:
        return R"(Lepton \(H_\mathrm{T}\))";
    case HtLepMET:
        return R"(Lepton \(H_\mathrm{T}\) + missing \(E_\mathrm{T}\))";
    case HtLep2j:
        return R"(\(H_\mathrm{T}\) of leptons and 2 leading light jets)";
    case HtLep2jMET:
        return R"(\(H_\mathrm{T}\) of leptons and 2 leading light jets + missing \(E_\mathrm{T}\))";
    case HtLep2b:
        return R"(\(H_\mathrm{T}\) of leptons and 2 leading \(b\)-jets)";
    case HtLep2bMET:
        return R"(\(H_\mathrm{T}\) of leptons and 2 leading \(b\)-jets + missing \(E_\mathrm{T}\))";
    case HtJets:
        return R"(Jet \(H_\mathrm{T}\))";
    case HtLightJets:
        return R"(Light jet \(H_\mathrm{T}\))";
    case HtBJets:
        return R"(\(b\)-jet \(H_\mathrm{T}\))";
    case Ht2l:
        return R"(\(H_\mathrm{T}\) of two leptons)";
    case Ht2lOS1:
        return R"(\(H_\mathrm{T}\) of two leptons, OS lead. pair)";
    case Ht2lOS2:
        return R"(\(H_\mathrm{T}\) of two leptons, OS sublead. pair)";
    case Ht2lSS1:
        return R"(\(H_\mathrm{T}\) of two leptons, SS lead. pair)";
    case Ht2lSS2:
        return R"(\(H_\mathrm{T}\) of two leptons, SS sublead. pair)";
    case Ht2j:
        return R"(\(H_\mathrm{T}\) of two light jets)";
    case Ht2b:
        return R"(\(H_\mathrm{T}\) of two \(b\)-jets)";
    case PtWbWb:
        return R"(\(p_\mathrm{T}(WbWb)\))";
    case PtWbWbNoMET:
        return R"(\(p_\mathrm{T}(WbWb)\) without \(E_\mathrm{T}^\mathrm{miss}\))";
    case Pt2l:
        return R"(Di-lepton \(p_\mathrm{T}\))";
    case Pt3l:
        return R"(Tri-lepton \(p_\mathrm{T}\))";
    case Pt4l:
        return R"(Four-lepton \(p_\mathrm{T}\))";
    case Ptl1:
        return R"(Leading lepton \(p_\mathrm{T}\))";
    case Ptl2:
        return R"(Subleading lepton \(p_\mathrm{T}\))";
    case Ptl3:
        return R"(Third lepton \(p_\mathrm{T}\))";
    case Ptl4:
        return R"(Fourth lepton \(p_\mathrm{T}\))";
    case Pt2lOS1:
        return R"(Di-lepton \(p_\mathrm{T}\), OS lead. pair)";
    case Pt2lOS2:
        return R"(Di-lepton \(p_\mathrm{T}\), OS sublead. pair)";
    case Pt2lSS1:
        return R"(Di-lepton \(p_\mathrm{T}\), SS lead. pair)";
    case Pt2lSS2:
        return R"(Di-lepton \(p_\mathrm{T}\), SS sublead. pair)";
    case Pt2j:
        return R"(Light di-jet \(p_\mathrm{T}\))";
    case Pta1:
        return R"(Leading jet \(p_\mathrm{T}\))";
    case Pta2:
        return R"(Subleading jet \(p_\mathrm{T}\))";
    case Pta3:
        return R"(Third jet \(p_\mathrm{T}\))";
    case Pta4:
        return R"(Fourth jet \(p_\mathrm{T}\))";
    case Pta5:
        return R"(Fifth jet \(p_\mathrm{T}\))";
    case Pta6:
        return R"(Sixth jet \(p_\mathrm{T}\))";
    case Pta7:
        return R"(Seventh jet \(p_\mathrm{T}\))";
    case Pta8:
        return R"(Eighth jet \(p_\mathrm{T}\))";
    case Pta9:
        return R"(Ninth jet \(p_\mathrm{T}\))";
    case Pta10:
        return R"(Tenth jet \(p_\mathrm{T}\))";
    case Etaa1:
        return R"(Leading jet \eta)";
    case Etaa2:
        return R"(Subleading jet \eta)";
    case Etaa3:
        return R"(Third jet \eta)";
    case Etaa4:
        return R"(Fourth jet \eta)";
    case Etaa5:
        return R"(Fifth jet \eta)";
    case Etaa6:
        return R"(Sixth jet \eta)";
    case Etaa7:
        return R"(Seventh jet \eta)";
    case Etaa8:
        return R"(Eighth jet \eta)";
    case Etaa9:
        return R"(Ninth jet \eta)";
    case Etaa10:
        return R"(Tenth jet \eta)";
    case Phia1:
        return R"(Leading jet \phi)";
    case Phia2:
        return R"(Subleading jet \phi)";
    case Phia3:
        return R"(Third jet \phi)";
    case Phia4:
        return R"(Fourth jet \phi)";
    case Phia5:
        return R"(Fifth jet \phi)";
    case Phia6:
        return R"(Sixth jet \phi)";
    case Phia7:
        return R"(Seventh jet \phi)";
    case Phia8:
        return R"(Eighth jet \phi)";
    case Phia9:
        return R"(Ninth jet \phi)";
    case Phia10:
        return R"(Tenth jet \phi)";
    case Ea1:
        return R"(Leading jet E)";
    case Ea2:
        return R"(Subleading jet E)";
    case Ea3:
        return R"(Third jet E)";
    case Ea4:
        return R"(Fourth jet E)";
    case Ea5:
        return R"(Fifth jet E)";
    case Ea6:
        return R"(Sixth jet E)";
    case Ea7:
        return R"(Seventh jet E)";
    case Ea8:
        return R"(Eighth jet E)";
    case Ea9:
        return R"(Ninth jet E)";
    case Ea10:
        return R"(Tenth jet E)";	
    case Pthc1:
        return R"(Leading truth higgs c jet \(p_\mathrm{T}\))";
    case Pthc2:
        return R"(Subleading truth higgs c jet \(p_\mathrm{T}\))";
    case Etahc1:
        return R"(Leading truth higgs c jet eta)";
    case Etahc2:
        return R"(Subleading truth higgs c jet eta)";    
    case Phihc1:
        return R"(Leading truth higgs c jet phi)";
    case Phihc2:
        return R"(Subleading truth higgs c jet phi)";
    case Ehc1:
        return R"(Leading truth higgs c jet E)";
    case Ehc2:
        return R"(Subleading truth higgs c jet E)";
    case Ptj1:
        return R"(Leading light jet \(p_\mathrm{T}\))";
    case Ptj2:
        return R"(Subleading light jet \(p_\mathrm{T}\))";
    case Ptj3:
        return R"(Third light jet \(p_\mathrm{T}\))";
    case Ptj4:
        return R"(Fourth light jet \(p_\mathrm{T}\))";
    case Pt2b:
        return R"(\(b\)-jet pair \(p_\mathrm{T}\))";
    case Ptb1:
        return R"(Leading \(b\)-jet \(p_\mathrm{T}\))";
    case Ptb2:
        return R"(Subleading \(b\)-jet \(p_\mathrm{T}\))";
    case Ptb1b2Asymmetry:
        return R"(Leading and subleading \(b\)-jet asymmetry)";
    case Ptb1b2Fraction:
        return R"(Leading and subleading \(b\)-jet \(p_\mathrm{T}\) fraction)";
    case PtOWj1:
        return R"(\(p_\mathrm{T}\) of the leading jet outside \(W\))";
    case PtOWj2:
        return R"(\(p_\mathrm{T}\) of the subleading jet outside \(W\))";
    case Ptbjj:
        return R"(Highest \(p_\mathrm{T}(bjj)\))";
    case PtblSelected:
        return R"(\(p_\mathrm{T}^\mathrm{selected}(bl)\))";
    case PtWhadbbl:
        return R"(\(p_{T}(W_\mathrm{had.}bbl)\))";
    case PtbWhadSelected:
        return R"(\(p_\mathrm{T}^{selected}(bW_\mathrm{had.})\))";
    case PtWhad:
    case PtWhadForParticle:
        return R"(Hadronic \(W\) \(p_\mathrm{T}\))";
    case PtWhadForParticleOneJet:
        return R"(Hadronic \(W\) \(p_\mathrm{T}\) (one jet))";
    case PtWhadForParticleTwoJet:
        return R"(Hadronic \(W\) \(p_\mathrm{T}\) (two jet))";
    case PtWlep:
    case PtWlepForParticle:
        return R"(Leptonic \(W\) \(p_\mathrm{T}\))";
    case PtWj1:
        return R"(Leading \(W\) jet \(p_\mathrm{T}\))";
    case PtWj2:
        return R"(Subleading \(W\) jet \(p_\mathrm{T}\))";
    case PtTop:
        return R"(Hadronic top \(p_\mathrm{T}\))";
    case PtH:
        return R"(Higgs \(p_\mathrm{T}\))";
    case PtHj1:
        return R"(First Higgs-jet \(p_\mathrm{T}\))";
    case PtHj2:
        return R"(Second Higgs-jet \(p_\mathrm{T}\))";
    case Ptph1:
        return R"(Leading photon \(p_\mathrm{T}\))";
    case PtTight:
        return R"(Tight lepton \(p_\mathrm{T}\))";
    case PtLoose:
        return R"(Tight + loose lepton \(p_\mathrm{T}\))";
    case PtStrictlyLoose:
        return R"(Loose lepton \(p_\mathrm{T}\))";
    case PtResMuon:
        return R"(Muon momentum resolution)";
    case PtLep:
        return R"(Lepton \(p_\mathrm{T}\))";
    case Eta2l:
        return R"(Di-lepton \(\eta\))";
    case Eta3l:
        return R"(Tri-lepton \(\eta\))";
    case Eta4l:
        return R"(Four lepton \(\eta\))";
    case Etal1:
        return R"(Leading lepton \(\eta\))";
    case Etal2:
        return R"(Subleading lepton \(\eta\))";
    case Etal3:
        return R"(Third lepton \(\eta\))";
    case Etal4:
        return R"(Fourth lepton \(\eta\))";
    case Eta2j:
        return R"(Light di-jet \(\eta\))";
    case Etaj1:
        return R"(Leading light jet \(\eta\))";
    case Etaj2:
        return R"(Subleading light jet \(\eta\))";
    case Etaj3:
        return R"(Third light jet \(\eta\))";
    case Etaj4:
        return R"(Fourth light jet \(\eta\))";
    case Eta2b:
        return R"(\(b\)-jet pair \(\eta\))";
    case Etab1:
        return R"(Leading \(b\)-jet \(\eta\))";
    case Etab2:
        return R"(Subleading \(b\)-jet \(\eta\))";
    case EtaOWj1:
        return R"(\(\eta\) of the leading jet outside \(W\))";
    case EtaOWj2:
        return R"(\(\eta\) of the subleading jet outside \(W\))";
    case EtablSelected:
        return R"(Selected \(b\)-jet and lepton \(\eta\))";
    case EtabWhadSelected:
        return R"(Selected \(b\)-jet and \(W_\mathrm{had.}\) \(\eta\))";
    case EtaWhadbbl:
        return R"(\(W_\mathrm{had.}bbl\) \(\eta\))";
    case EtaWhad:
    case EtaWhadForParticle:
        return R"(Hadronic \(W\) \(\eta\))";
    case EtaWhadForParticleOneJet:
        return R"(Hadronic \(W\) \(\eta\) (one jet))";
    case EtaWhadForParticleTwoJet:
        return R"(Hadronic \(W\) \(\eta\) (two jet))";
    case EtaWlep:
    case EtaWlepForParticle:
        return R"(Leptonic \(W\) \(\eta\))";
    case EtaWj1:
        return R"(Leading \(W\) jet \(\eta\))";
    case EtaWj2:
        return R"(Subleading \(W\) jet \(\eta\))";
    case EtaTop:
        return R"(Hadronic top \(\eta\))";
    case Etaph1:
        return R"(Leading photon \(\eta\))";
    case EtaTight:
        return R"(Tight lepton \(\eta\))";
    case EtaLoose:
        return R"(Tight + loose lepton \(\eta\))";
    case EtaStrictlyLoose:
        return R"(Loose lepton \(\eta\))";
    case EtaCCTight:
        return R"(Tight lepton calo-cluster \(\eta\))";
    case EtaCCLoose:
        return R"(Tight + Loose lepton calo-cluster \(\eta\))";
    case EtaCCStrictlyLoose:
        return R"(Loose lepton calo-cluster \(\eta\))";
    case Rapiditybl:
        return R"(\(b\)-jet and lepton \(y\))";
    case RapiditybWhad:
        return R"(\(b\)-jet and \(W_\mathrm{had.}\) \(y\))";
    case RapidityWhadbbl:
        return R"(\(W_\mathrm{had.}bbl\) \(y\))";
    case RapidityWhad:
    case RapidityWhadForParticle:
        return R"(Hadronic \(W\) \(y\))";
    case RapidityWhadForParticleOneJet:
        return R"(Hadronic \(W\) \(y\) (one jet))";
    case RapidityWhadForParticleTwoJet:
        return R"(Hadronic \(W\) \(y\) (two jet))";
    case RapidityWlep:
    case RapidityWlepForParticle:
        return R"(Leptonic \(W\) \(y\))";
    case Phi2l:
        return R"(Di-lepton \(\phi\))";
    case Phi3l:
        return R"(Tri-lepton \(\phi\))";
    case Phi4l:
        return R"(Four-lepton \(\phi\))";
    case Phil1:
        return R"(Leading lepton \(\phi\))";
    case Phil2:
        return R"(Subleading lepton \(\phi\))";
    case Phil3:
        return R"(Third lepton \(\phi\))";
    case Phil4:
        return R"(Fourth lepton \(\phi\))";
    case Phi2j:
        return R"(Light di-jet \(\phi\))";
    case Phij1:
        return R"(Leading light jet \(\phi\))";
    case Phij2:
        return R"(Subleading light jet \(\phi\))";
    case Phij3:
        return R"(Third light jet \(\phi\))";
    case Phij4:
        return R"(Fourth light jet \(\phi\))";
    case Phi2b:
        return R"(\(b\)-jet pair \(\phi\))";
    case Phib1:
        return R"(Leading \(b\)-jet \(\phi\))";
    case Phib2:
        return R"(Subleading \(b\)-jet \(\phi\))";
    case PhiOWj1:
        return R"(\(\phi\) of the leading jet outside \(W\))";
    case PhiOWj2:
        return R"(\(\phi\) of the subleading jet outside \(W\))";
    case PhiWhad:
    case PhiWhadForParticle:
        return R"(Hadronic \(W\) \(\phi\))";
    case PhiWlep:
    case PhiWlepForParticle:
        return R"(Leptonic \(W\) \(\phi\))";
    case PhiWj1:
        return R"(Leading \(W\) jet \(\phi\))";
    case PhiWj2:
        return R"(Subleading \(W\) jet \(\phi\))";
    case PhiTop:
        return R"(Hadronic top \(\phi\))";
    case Phiph1:
        return R"(Leading photon \(\phi\))";
    case DeltaEta2l12:
        return R"(\(\Delta\eta(\mathrm{lead. lep.}, \mathrm{sublead. lep.})\))";
    case DeltaEta2l13:
        return R"(\(\Delta\eta(\mathrm{lead. lep.}, \mathrm{third lep.})\))";
    case DeltaEta2l23:
        return R"(\(\Delta\eta(\mathrm{sublead. lep.}, \mathrm{third lep.})\))";
    case DeltaPhi2l12:
        return R"(\(\Delta\phi(\mathrm{lead. lep.}, \mathrm{sublead. lep.})\))";
    case DeltaPhi2l13:
        return R"(\(\Delta\phi(\mathrm{lead. lep.}, \mathrm{third lep.})\))";
    case DeltaPhi2l23:
        return R"(\(\Delta\phi(\mathrm{sublead. lep.}, \mathrm{third lep.})\))";
    case DeltaEta2j:
        return R"(\(\Delta\eta(jj)\))";
    case DeltaPhi2j:
        return R"(\(\Delta\phi(jj)\))";
    case DeltaPhij1l1:
        return R"(\(\Delta\phi(jl)\))";
    case DeltaR2l12:
        return R"(\(\Delta R(\mathrm{lead. lep.}, \mathrm{sublead. lep.})\))";
    case DeltaR2l13:
        return R"(\(\Delta R(\mathrm{lead. lep.}, \mathrm{third lep.})\))";
    case DeltaR2l23:
        return R"(\(\Delta R(\mathrm{sublead. lep.}, \mathrm{third lep.})\))";
    case DeltaR2j:
        return R"(\(\Delta R(jj)\))";
    case DeltaR2jCl:
        return R"(\(\Delta R\) between the light di-jet system and the closest lepton)";
    case DeltaRj1Cl:
        return R"(\(\Delta R\) between the leading light jet and the closest lepton)";
    case DeltaRj2Cl:
        return R"(\(\Delta R\) between the subleading light jet and the closest lepton)";
    case DeltaR2jW:
        return R"(\(\Delta R\) between hadronic \(W\) jets)";
    case DeltaR2jTop:
        return R"(\(\Delta R\) between hadronic top jets)";
    case DeltaR2jH:
        return R"(\(\Delta R\) between Higgs jets)";
    case DeltaR2b:
        return R"(\(\Delta R(bb)\))";
    case DeltaR2bl1:
        return R"(\(\Delta R\) between the \(b\)-jet pair and the leading lepton)";
    case DeltaRb1l1:
        return R"(\(\Delta R\) between the leading \(b\)-jet and the leading lepton)";
    case DeltaRb2l1:
        return R"(\(\Delta R\) between the subleading \(b\)-jet and the leading lepton)";
    case DeltaRblC:
        return R"(Smallest \(\Delta R\) between a \(b\)-jet and a lepton)";
    case DeltaRbjj:
        return R"(Average \(\Delta R\) between a \(b\)-jet and two light jets)";
    case DeltaRblSelected:
        return R"(\(\Delta R\) between selected \(b\)-jet and lepton)";
    case DeltaRbWhadSelected:
        return R"(\(\Delta R\) between selected \(b\)-jet and \(W_\mathrm{had.}\))";
    case DeltaR2lOS1:
        return R"(\(\Delta R(l+, l-)_\mathrm{lead. lep. pair}\))";
    case DeltaR2lOS2:
        return R"(\(\Delta R(l+, l-)_\mathrm{sublead. lep. pair}\))";
    case DeltaR2lSS1:
        return R"(\(\Delta R(l^\pm, l^\pm)_\mathrm{lead. lep. pair}\))";
    case DeltaR2lSS2:
        return R"(\(\Delta R(l^\pm, l^\pm)_\mathrm{sublead. lep. pair}\))";
    case DeltaPhiMET2l:
        return R"(\(\Delta\phi\) between \(E_\mathrm{T}^\mathrm{miss}\) and the di-lepton system)";
    case DeltaPhiMET3l:
        return R"(\(\Delta\phi\) between \(E_\mathrm{T}^\mathrm{miss}\) and the tri-lepton system)";
    case DeltaPhiMET4l:
        return R"(\(\Delta\phi\) between \(E_\mathrm{T}^\mathrm{miss}\) and the four-lepton system)";
    case DeltaPhiMETl1:
        return R"(\(\Delta\phi\) between \(E_\mathrm{T}^\mathrm{miss}\) and the leading lepton)";
    case DeltaPhiMETl2:
        return R"(\(\Delta\phi\) between \(E_\mathrm{T}^\mathrm{miss}\) and the subleading lepton)";
    case DeltaPhiMETl3:
        return R"(\(\Delta\phi\) between \(E_\mathrm{T}^\mathrm{miss}\) and the third lepton)";
    case DeltaPhiMETl4:
        return R"(\(\Delta\phi\) between \(E_\mathrm{T}^\mathrm{miss}\) and the fourth lepton)";
    case DeltaPhiMETCl:
        return R"(\(\Delta\phi\) between \(E_\mathrm{T}^\mathrm{miss}\) and the closest lepton)";
    case DeltaPhiMET2j:
        return R"(\(\Delta\phi\) between \(E_\mathrm{T}^\mathrm{miss}\) and the light di-jet system)";
    case DeltaPhiMETa1:
        return R"(\(\Delta\phi\) between \(p_\mathrm{T}^\mathrm{miss}\) and the leading jet)";
    case DeltaPhiMETa2:
        return R"(\(\Delta\phi\) between \(p_\mathrm{T}^\mathrm{miss}\) and the subleading jet)";
    case DeltaPhiMETa3:
        return R"(\(\Delta\phi\) between \(p_\mathrm{T}^\mathrm{miss}\) and the 3rd leading jet)";
    case DeltaPhiMETa4:
        return R"(\(\Delta\phi\) between \(p_\mathrm{T}^\mathrm{miss}\) and the 4th leading jet)";
    case CharmQuantileHj1:
        return R"(First \(c\)-jet quantile)";
    case CharmQuantileHj2:
        return R"(Second \(c\)-jet quantile)";
    case FlavourLabelb1:
        return R"(Leading \(b\)-jet flavour label)";
    case FlavourLabelb2:
        return R"(Subleading \(b\)-jet flavour label)";
    case FlavourLabelMassblMax:
        return R"(\(b\)-jet flavour label in \(m_{bl}^\mathrm{max}\))";
    case FlavourLabelMassblMin:
        return R"(\(b\)-jet flavour label in \(m_{bl}^\mathrm{min}\))";
    case FlavourLabelTruthMassblMin:
        return R"(\(b\)-jet flavour label in truth \(m_{bl}^\mathrm{min}\))";
    case FlavourLabelTransverseMassblMax:
        return R"(\(b\)-jet flavour label in maximum \(b\)-jet and lepton \(m_\mathrm{T}\))";
    case FlavourLabelTransverseMassblMin:
        return R"(\(b\)-jet flavour label in minimum \(b\)-jet and lepton \(m_\mathrm{T}\))";
    case TruthLabelb1:
        return R"(Leading \(b\)-jet truth label)";
    case TruthLabelb2:
        return R"(Subleading \(b\)-jet truth label)";
    case TruthLabelWj1:
        return R"(Leading \(W\) jet truth label)";
    case TruthLabelWj2:
        return R"(Subleading \(W\) jet truth label)";
    case TruthLabelMassblMax:
        return R"(\(b\)-jet truth label in \(m_{bl}^\mathrm{max}\))";
    case TruthLabelMassblMin:
        return R"(\(b\)-jet truth label in \(m_{bl}^\mathrm{min}\))";
    case TruthLabelTruthMassblMin:
        return R"(\(b\)-jet truth label in truth \(m_{bl}^\mathrm{min}\)";
    case TruthLabelTransverseMassblMax:
        return R"(\(b\)-jet truth label in maximum \(b\)-jet and lepton \(m_\mathrm{T}\))";
    case TruthLabelTransverseMassblMin:
        return R"(\(b\)-jet truth label in minimum \(b\)-jet and lepton \(m_\mathrm{T}\))";
    case TruthWCandidate:
        return R"(Truth \(W\) candidate)";
    case TruthPtWhad:
        return R"(Truth parton level hadronic \(W\) \(p_\mathrm{T}\))";
    case TruthPtParticleWhad:
        return R"(Truth hadronic \(W\) \(p_\mathrm{T}\))";
    case TruthPtParticleWhadOneJet:
        return R"(Truth hadronic \(W\) \(p_\mathrm{T}\) (one jet))";
    case TruthPtParticleWhadTwoJet:
        return R"(Truth hadronic \(W\) \(p_\mathrm{T}\) (two jet))";
    case TruthPtWlep:
        return R"(Truth parton level leptonic \(W\) \(p_\mathrm{T}\))";
    case TruthPtParticleWlep:
        return R"(Truth leptonic \(W\) \(p_\mathrm{T}\))";
    case TruthPt2l:
        return R"(Truth di-lepton \(p_\mathrm{T}\))";
    case TruthPt3l:
        return R"(Truth tri-lepton \(p_\mathrm{T}\))";
    case TruthPt4l:
        return R"(Truth four-lepton \(p_\mathrm{T}\))";
    case TruthPtl1:
        return R"(Leading truth lepton \(p_\mathrm{T}\))";
    case TruthPtl2:
        return R"(Subleading truth lepton \(p_\mathrm{T}\))";
    case TruthPtl3:
        return R"(Third truth lepton \(p_\mathrm{T}\))";
    case TruthPtl4:
        return R"(Fourth truth lepton \(p_\mathrm{T}\))";
    case TruthPt2j:
        return R"(Truth light di-jet \(p_\mathrm{T}\))";
    case TruthPta1:
        return R"(Leading truth jet \(p_\mathrm{T}\))";
    case TruthPta2:
        return R"(Subleading truth jet \(p_\mathrm{T}\))";
    case TruthPta3:
        return R"(Third truth jet \(p_\mathrm{T}\))";
    case TruthPta4:
        return R"(Fourth truth jet \(p_\mathrm{T}\))";
    case TruthPta5:
        return R"(Fifth truth jet \(p_\mathrm{T}\))";
    case TruthPta6:
        return R"(Sixth truth jet \(p_\mathrm{T}\))";
    case TruthPtj1:
        return R"(Leading truth light jet \(p_\mathrm{T}\))";
    case TruthPtj2:
        return R"(Subleading truth light jet \(p_\mathrm{T}\))";
    case TruthPtj3:
        return R"(Third truth light jet \(p_\mathrm{T}\))";
    case TruthPtj4:
        return R"(Fourth truth light jet \(p_\mathrm{T}\))";
    case TruthPt2b:
        return R"(Truth \(b\)-jet pair \(p_\mathrm{T}\))";
    case TruthPtb1:
        return R"(Leading truth \(b\)-jet \(p_\mathrm{T}\))";
    case TruthPtb2:
        return R"(Subleading truth \(b\)-jet \(p_\mathrm{T}\))";
    case TruthPtb1b2Asymmetry:
        return R"(Truth leading and subleading \(b\)-jet asymmetry)";
    case TruthPtb1b2Fraction:
        return R"(Truth leading and subleading \(b\)-jet \(p_\mathrm{T}\) fraction)";
    case TruthPtOWj1:
        return R"(\(p_\mathrm{T}\) of the leading truth jet outside \(W\))";
    case TruthPtOWj2:
        return R"(\(p_\mathrm{T}\) of the subleading truth jet outside \(W\))";
    case TruthPtParticleblSelected:
        return R"(Selected truth \(b\)-jet and lepton \(p_\mathrm{T}\))";
    case TruthPtParticlebWhadSelected:
        return R"(Selected truth \(b\)-jet and \(W_\mathrm{had.}\) \(p_\mathrm{T}\))";
    case TruthPtParticleWhadbbl:
        return R"(Truth \(p_\mathrm{T}(W_\mathrm{had.}bbl)\))";
    case TruthEtaWhad:
        return R"(Truth parton level hadronic \(W\) \(\eta\))";
    case TruthEtaParticleWhad:
        return R"(Truth hadronic \(W\) \(\eta\))";
    case TruthEtaParticleWhadOneJet:
        return R"(Truth hadronic \(W\) \(\eta\) (one jet))";
    case TruthEtaParticleWhadTwoJet:
        return R"(Truth hadronic \(W\) \(\eta\) (two jet))";
    case TruthEtaWlep:
        return R"(Truth parton level leptonic \(W\) \(\eta\))";
    case TruthEtaParticleWlep:
        return R"(Truth leptonic \(W\) \(\eta\))";
    case TruthEta2l:
        return R"(Truth di-lepton \(\eta\))";
    case TruthEta3l:
        return R"(Truth tri-lepton \(\eta\))";
    case TruthEta4l:
        return R"(Truth four lepton \(\eta\))";
    case TruthEtal1:
        return R"(Leading truth lepton \(\eta\))";
    case TruthEtal2:
        return R"(Subleading truth lepton \(\eta\))";
    case TruthEtal3:
        return R"(Third truth lepton \(\eta\))";
    case TruthEtal4:
        return R"(Fourth truth lepton \(\eta\))";
    case TruthEta2j:
        return R"(Truth light di-jet \(\eta\))";
    case TruthEtaj1:
        return R"(Leading truth light jet \(\eta\))";
    case TruthEtaj2:
        return R"(Subleading truth light jet \(\eta\))";
    case TruthEtaj3:
        return R"(Third truth light jet \(\eta\))";
    case TruthEtaj4:
        return R"(Fourth truth light jet \(\eta\))";
    case TruthEta2b:
        return R"(Truth \(b\)-jet pair \(\eta\))";
    case TruthEtab1:
        return R"(Leading truth \(b\)-jet \(\eta\))";
    case TruthEtab2:
        return R"(Subleading truth \(b\)-jet \(\eta\))";
    case TruthEtaOWj1:
        return R"(\(\eta\) of the leading truth jet outside \(W\))";
    case TruthEtaOWj2:
        return R"(\(\eta\) of the subleading truth jet outside \(W\))";
    case TruthEtaParticleblSelected:
        return R"(Selected truth \(b\)-jet and lepton \(\eta\))";
    case TruthEtaParticlebWhadSelected:
        return R"(Selected truth \(b\)-jet and \(W_\mathrm{had.}\) \(\eta\))";
    case TruthEtaParticleWhadbbl:
        return R"(Truth \(W_\mathrm{had.}bbl\) \(\eta\))";
    case TruthRapidityWhad:
        return R"(Truth parton level hadronic \(W\) \(y\))";
    case TruthRapidityParticleWhad:
        return R"(Truth hadronic \(W\) \(y\))";
    case TruthRapidityParticleWhadOneJet:
        return R"(Truth hadronic \(W\) \(y\) (one jet))";
    case TruthRapidityParticleWhadTwoJet:
        return R"(Truth hadronic \(W\) \(y\) (two jet))";
    case TruthRapidityWlep:
        return R"(Truth parton level leptonic \(W\) \(y\))";
    case TruthRapidityParticleWlep:
        return R"(Truth leptonic \(W\) \(y\))";
    case TruthRapidityParticlebl:
        return R"(Truth \(b\)-jet and lepton \(y\))";
    case TruthRapidityParticlebWhad:
        return R"(Truth \(b\)-jet and \(W_\mathrm{had.}\) \(y\))";
    case TruthRapidityParticleWhadbbl:
        return R"(Truth \(W_\mathrm{had.}bbl\) \(y\))";
    case TruthPhiWhad:
        return R"(Truth parton level hadronic \(W\) \(\phi\))";
    case TruthPhiParticleWhad:
        return R"(Truth hadronic \(W\) \(\phi\))";
    case TruthPhiWlep:
        return R"(Truth parton level leptonic \(W\) \(\phi\))";
    case TruthPhiParticleWlep:
        return R"(Truth leptonic \(W\) \(\phi\))";
    case TruthPhi2l:
        return R"(Truth di-lepton \(\phi\))";
    case TruthPhi3l:
        return R"(Truth tri-lepton \(\phi\))";
    case TruthPhi4l:
        return R"(Truth four-lepton \(\phi\))";
    case TruthPhil1:
        return R"(Leading truth lepton \(\phi\))";
    case TruthPhil2:
        return R"(Subleading truth lepton \(\phi\))";
    case TruthPhil3:
        return R"(Third truth lepton \(\phi\))";
    case TruthPhil4:
        return R"(Fourth truth lepton \(\phi\))";
    case TruthPhi2j:
        return R"(Truth light di-jet \(\phi\))";
    case TruthPhij1:
        return R"(Leading truth light jet \(\phi\))";
    case TruthPhij2:
        return R"(Subleading truth light jet \(\phi\))";
    case TruthPhij3:
        return R"(Third truth light jet \(\phi\))";
    case TruthPhij4:
        return R"(Fourth truth light jet \(\phi\))";
    case TruthPhi2b:
        return R"(Truth \(b\)-jet pair \(\phi\))";
    case TruthPhib1:
        return R"(Leading truth \(b\)-jet \(\phi\))";
    case TruthPhib2:
        return R"(Subleading truth \(b\)-jet \(\phi\))";
    case TruthPhiOWj1:
        return R"(\(\phi\) of the leading truth jet outside \(W\))";
    case TruthPhiOWj2:
        return R"(\(\phi\) of the subleading truth jet outside \(W\))";
    case TruthMET:
        return R"(Truth missing \(E_\mathrm{T}\))";
    case TruthMETPhi:
        return R"(Truth missing \(E_\mathrm{T}\) \(\phi\))";
    case TruthMass2b:
        return R"(Truth \(m_{bb}\))";
    case TruthMassb1l1:
        return R"(Truth \(m_{b1l1}\))";
    case TruthMassb2l1:
        return R"(Truth \(m_{b2l1}\))";
    case TruthMassalMax:
        return R"(Truth \(m_{jl}^\mathrm{max}\))";
    case TruthMassalMin:
        return R"(Truth \(m_{jl}^\mathrm{min}\))";
    case TruthMassblMax:
        return R"(Truth \(m_{bl}^\mathrm{max}\))";
    case TruthMassblMin:
        return R"(Truth \(m_{bl}^\mathrm{min}\))";
    case TruthMassblMinJetIndex:
        return R"(Truth \(m_{bl}^\mathrm{min}\) jet index)";
    case TruthMassblMinJetIndexDR:
        return R"(Truth \(m_{bl}^\mathrm{min}\) jet index using \(\Delta R\))";
    case TruthMassParticleblSelected:
        return R"(Truth \(m_{bl}^\mathrm{selected}\))";
    case TruthMassParticlebWhadSelected:
        return R"(Truth \(m^\mathrm{selected}(bW_\mathrm{had.})\))";
    case TruthMassParticleWhadbbl:
        return R"(Truth \(m(W_\mathrm{had.}bbl)\))";
    case TruthMinimaxParticleWhadbbl:
        return R"(Truth \(m^\mathrm{minimax}(W_\mathrm{had.}bbl)\))";
    case TruthMassWhad:
        return R"(Truth parton level \(m\(W_{had.}\)\))";
    case TruthMassParticleWhad:
        return R"(Truth \(m\(W_{had.}\)\))";
    case TruthMassParticleWhadOneJet:
        return R"(Truth \(m\(W_{had.}\)\) (one jet))";
    case TruthMassParticleWhadTwoJet:
        return R"(Truth \(m\(W_{had.}\)\) (two jet))";
    case TruthMassWlep:
        return R"(Truth parton level \(m\(W_{lep.}\)\))";
    case TruthMassParticleWlep:
        return R"(Truth \(m\(W_{lep.}\)\))";
    case TruthTransverseMass:
        return R"(Truth \(m_\mathrm{T}\))";
    case TruthTransverseMassMET:
        return R"(Truth \(m_\mathrm{T}\) + missing \(E_\mathrm{T}\))";
    case TruthTransverseMassLep:
        return R"(Truth lepton \(m_\mathrm{T}\))";
    case TruthTransverseMassLepMET:
        return R"(Truth lepton \(m_\mathrm{T}\) + missing \(E_\mathrm{T}\))";
    case TruthTransverseMassb1l1:
        return R"(Truth leading \(b\)-jet and leading lepton \(m_\mathrm{T}\))";
    case TruthTransverseMassb2l1:
        return R"(Truth subleading \(b\)-jet and leading lepton \(m_\mathrm{T}\))";
    case TruthTransverseMassblMax:
        return R"(Truth maximum \(b\)-jet and lepton \(m_\mathrm{T}\))";
    case TruthTransverseMassblMin:
        return R"(Truth minimum \(b\)-jet and lepton \(m_\mathrm{T}\))";
    case TruthAMT2_2t:
        return R"(Truth asymmetric \(m_\mathrm{T2}\))";
    case TruthDeltaR2b:
        return R"(Truth \(\Delta R(bb)\))";
    case TruthDeltaR2bl1:
        return R"(\(\Delta R\) between the truth \(b\)-jet pair and the leading truth lepton)";
    case TruthDeltaRParticleblSelected:
        return R"(Truth \(\Delta R(bl)\))";
    case TruthDeltaRParticlebWhadSelected:
        return R"(Truth \(\Delta R(bW_\mathrm{had.})\))";
    case GenFiltHT:
        return R"(Generator filter \(H_\mathrm{T}\))";
    case GenFiltMET:
        return R"(Generator filter missing \(E_\mathrm{T}\))";
    case NBJets:
        return R"(\(b\)-jet multiplicity)";
    case NCJets:
        return R"(\(c\)-jet multiplicity)";
    case NBCJets:
        return R"(\(b/c\)-jet multiplicity)";
    case NJetsOutsideW:
        return R"(Jet outside W multiplicity)";
    case NTopHad:
        return R"(Hadronic top multiplicity)";
    case NTruthBJets:
        return R"(Truth \(b\)-jet multiplicity)";
    case NTruthBJetsHF:
        return R"(Truth heavy flavour \(b\)-jet multiplicity)";
    case NTruthCJetsHF:
        return R"(Truth heavy flavour \(c\)-jet multiplicity)";
    case NWBosons:
        return R"(\(W\) boson multiplicity)";
    case NZBosonsLep:
        return R"(\(Z\) boson multiplicity (leptonic))";
    case NZBosonsHad:
        return R"(\(Z\) boson multiplicity (hadronic))";
    case NHBosons:
        return R"(\(H\) boson multiplicity)";
    case NWHBosons:
        return R"(\(W\) and \(H\) boson multiplicity)";
    case Mu:
        return R"(Interactions per bunch crossing \(\mu\))";
    case BJetTruthClassification:
        return R"(\(b\)-jet truth classification)";
    case BJetFlavourClassification:
        return R"(\(b\)-jet flavour classification)";
    case MLScore:
    case MLMass:
    case SecondaryMLMass:
    case Run:
    case Event:
    case EventWeight:
    case TruthWeight:
    case MCEventWeight:
    case MCChannelNumber:
    case MCRun:
    case FlavourLabelj1:
    case FlavourLabelj2:
    case TruthLabelj1:
    case TruthLabelj2:
    case Aplanarity:
    case NLeptons:
    case NElectrons:
    case NMuons:
    case NPhotons:
    case NJets:
    case NLightJets:
    case NTruthLeptons:
    case NTruthElectrons:
    case NTruthMuons:
    case NTruthJets:
    case NTruthLightJets:
    case FakeRateSpecial:
    case FakeFactorSpecial:
    case WWClassification:
    case JetTruthClassification:
    case JetFlavourClassification:
    case LeptonClassification:
    case ElectronClassification:
    case MuonClassification:
    case YieldSpecial:
    case SysSpecial:
    case TruthIgnored:
    case Pba1:
    case Pba2:
    case Pba3:
    case Pba4:
    case Pba5:
    case Pba6:
    case Pba7:
    case Pba8:
    case Pba9:
    case Pba10:
    case Pca1:
    case Pca2:
    case Pca3:
    case Pca4:
    case Pca5:
    case Pca6:
    case Pca7:
    case Pca8:
    case Pca9:
    case Pca10:
    case Pua1:
    case Pua2:
    case Pua3:
    case Pua4:
    case Pua5:
    case Pua6:
    case Pua7:
    case Pua8:
    case Pua9:
    case Pua10:
    case Ptaua1:
    case Ptaua2:
    case Ptaua3:
    case Ptaua4:
    case Ptaua5:
    case Ptaua6:
    case Ptaua7:
    case Ptaua8:
    case Ptaua9:
    case Ptaua10:
    case TruthFlava1:
    case TruthFlava2:
    case TruthFlava3:
    case TruthFlava4:
    case TruthFlava5:
    case TruthFlava6:
    case TruthFlava7:
    case TruthFlava8:
    case TruthFlava9:
    case TruthFlava10:
    case Unknown:
        break;
    }

    return title(q);
}

} // namespace TNAnalysis::Quantity
