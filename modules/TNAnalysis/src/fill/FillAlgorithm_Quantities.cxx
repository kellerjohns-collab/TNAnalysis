#include "fill/FillAlgorithm.h"
#include "fill/FillAlgorithmBase.h"

#include "common/LorentzChargeVector.h"
#include "common/ParticlePair.h"
#include "common/Quantity.h"
#include "common/Units.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "fill/EventData.h"
#include "fill/RandomManager.h"
#include "fill/SampleInfoManager.h"
#include "fill/readers/EventReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/TruthJetReader.h"

#include <Math/GenVector/VectorUtil.h>

#include <cfloat>
#include <cmath>
#include <string>
#include <vector>

namespace TNAnalysis
{

double FillAlgorithm::getQuantityValue(Quantity::Type quantity,
                                       const EventData *event,
                                       bool *valid)
{
    using ROOT::Math::VectorUtil::DeltaR;

    double value = DBL_MIN;
    bool localValid = true;

    if (quantity == Quantity::MLScore) {
        const std::vector<std::string> columnNames = mlBinaryClassifierManager()->metadata().columnNames;

        std::vector<float> featuresVector;
        featuresVector.reserve(columnNames.size());

        for (const std::string &featureName : columnNames) {
            auto featureValue = static_cast<float>(getQuantityValue(Quantity::type(featureName), event, &localValid));
            featuresVector.push_back(featureValue);
        }
        return static_cast<double>(mlBinaryClassifierManager()->evaluate(featuresVector));
    }

    if (quantity == Quantity::MLMass) {
        return _randomManager->generateRandomMass()[0];
    }

    if (quantity == Quantity::SecondaryMLMass) {
        return _randomManager->generateRandomMass()[1];
    }

    switch (quantity) {
    case Quantity::Run:
        value = _event->runNumber();
        break;
    case Quantity::Event:
        value = static_cast<double>(_event->eventNumber());
        break;
    case Quantity::TruthWeight:
        value = _event->truthWeight();
        break;
    case Quantity::MCEventWeight:
        value = _event->MCEventWeight();
        break;
    case Quantity::MCChannelNumber:
        value = _event->MCChannelNumber();
        break;
    case Quantity::MCRun:
        value = _event->MCRunNumber();
        break;
    case Quantity::MassH:
        if (_jets->vectorsHiggsJets().size() == 2) {
            value = (_jets->vectorsHiggsJets()[0] + _jets->vectorsHiggsJets()[1]).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2lOS1:
        if (event->leptons().size() >= 2 && !_pairs_OS.empty()) {
            value = _pairs_OS[0].M;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2lOS2:
        if (event->leptons().size() >= 3 && _pairs_OS.size() >= 2) {
            value = _pairs_OS[1].M;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2lOS3:
        if (event->leptons().size() >= 4 && _pairs_OS.size() >= 3) {
            value = _pairs_OS[2].M;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2lOS4:
        if (event->leptons().size() >= 4 && _pairs_OS.size() >= 4) {
            value = _pairs_OS[3].M;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2lSS1:
        if (event->leptons().size() >= 2 && !_pairs_SS.empty()) {
            value = _pairs_SS[0].M;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2lSS2:
        if (event->leptons().size() >= 3 && _pairs_SS.size() >= 2) {
            value = _pairs_SS[1].M;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2lSS3:
        if (event->leptons().size() >= 3 && _pairs_SS.size() >= 3) {
            value = _pairs_SS[2].M;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2lSS4:
        if (event->leptons().size() >= 4 && _pairs_SS.size() >= 4) {
            value = _pairs_SS[3].M;
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassAvgOS:
        if (event->leptons().size() >= 2 && !_pairs_OS.empty()) {
            value = 0;
            for (const ParticlePair &p : _pairs_OS) {
                value += p.M;
            }
            value /= static_cast<double>(_pairs_OS.size());
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassAvgSS:
        if (event->leptons().size() >= 2 && !_pairs_SS.empty()) {
            value = 0;
            for (const ParticlePair &p : _pairs_SS) {
                value += p.M;
            }
            value /= static_cast<double>(_pairs_SS.size());
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ht2lOS1:
        if (event->leptons().size() >= 2 && !_pairs_OS.empty()) {
            value = _pairs_OS[0].Ht;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ht2lOS2:
        if (event->leptons().size() >= 3 && _pairs_OS.size() >= 2) {
            value = _pairs_OS[1].Ht;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ht2lSS1:
        if (event->leptons().size() >= 2 && !_pairs_SS.empty()) {
            value = _pairs_SS[0].Ht;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ht2lSS2:
        if (event->leptons().size() >= 3 && _pairs_SS.size() >= 2) {
            value = _pairs_SS[1].Ht;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pt2lOS1:
        if (event->leptons().size() >= 2 && !_pairs_OS.empty()) {
            value = _pairs_OS[0].Pt;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pt2lOS2:
        if (event->leptons().size() >= 3 && _pairs_OS.size() >= 2) {
            value = _pairs_OS[1].Pt;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pt2lSS1:
        if (event->leptons().size() >= 2 && !_pairs_SS.empty()) {
            value = _pairs_SS[0].Pt;
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pt2lSS2:
        if (event->leptons().size() >= 3 && _pairs_SS.size() >= 2) {
            value = _pairs_SS[1].Pt;
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtH:
        if (_jets->vectorsHiggsJets().size() == 2) {
            value = (_jets->vectorsHiggsJets()[0] + _jets->vectorsHiggsJets()[1]).Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtHj1:
        if (_jets->vectorsHiggsJets().size() == 2) {
            value = _jets->vectorsHiggsJets()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtHj2:
        if (_jets->vectorsHiggsJets().size() == 2) {
            value = _jets->vectorsHiggsJets()[1].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2lOS1:
        if (event->leptons().size() >= 2 && !_pairs_OS.empty()) {
            value = _pairs_OS[0].DeltaR;
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2lOS2:
        if (event->leptons().size() >= 3 && _pairs_OS.size() >= 2) {
            value = _pairs_OS[1].DeltaR;
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2lSS1:
        if (event->leptons().size() >= 2 && !_pairs_SS.empty()) {
            value = _pairs_SS[0].DeltaR;
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2lSS2:
        if (event->leptons().size() >= 3 && _pairs_SS.size() >= 2) {
            value = _pairs_SS[1].DeltaR;
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2jH:
        if (_jets->vectorsHiggsJets().size() == 2) {
            value = std::abs(DeltaR(_jets->vectorsHiggsJets()[0], _jets->vectorsHiggsJets()[1]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::METSig:
        if (sampleInfo()->isTruth()) {
            value = 0;
        } else {
            value = _met->significance();
        }
        break;
    case Quantity::METTermEl:
        value = _met->createVector(0).Pt();
        break;
    case Quantity::METTermMu:
        if (config()->globalConfig()->enablePhotons()) {
            value = _met->createVector(2).Pt();
        } else {
            value = _met->createVector(1).Pt();
        }
        break;
    case Quantity::METTermPh:
        if (config()->globalConfig()->enablePhotons()) {
            value = _met->createVector(1).Pt();
        } else {
            value = 0;
        }
        break;
    case Quantity::METTermJet:
        value = _met->createVector(_met->size() - 3).Pt();
        break;
    case Quantity::METTermSoft:
        value = _met->createVector(_met->size() - 2).Pt();
        break;
    case Quantity::CharmQuantileHj1:
        if (_jets->vectorsHiggsJets().size() == 2) {
            value = _jets->charmQuantiles()[_jets->vectorsHiggsJets()[0].reference()];
        } else {
            localValid = false;
        }
        break;
    case Quantity::CharmQuantileHj2:
        if (_jets->vectorsHiggsJets().size() == 2) {
            value = _jets->charmQuantiles()[_jets->vectorsHiggsJets()[1].reference()];
        } else {
            localValid = false;
        }
        break;
    case Quantity::FlavourLabelj1:
        if (!event->lightJets().empty()) {
            value = static_cast<double>(_jets->flavourLabel(event->lightJets()[0].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::FlavourLabelj2:
        if (event->lightJets().size() >= 2) {
            value = static_cast<double>(_jets->flavourLabel(event->lightJets()[1].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::FlavourLabelb1:
        if (!event->bJets().empty()) {
            value = static_cast<double>(_jets->flavourLabel(event->bJets()[0].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::FlavourLabelb2:
        if (event->bJets().size() >= 2) {
            value = static_cast<double>(_jets->flavourLabel(event->bJets()[1].reference()));
        } else {
            localValid = false;
        }
        break;

           case Quantity::Pba1:
      if (!event->allJets().empty()) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[0].reference()))->at(0));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pba2:
      if (event->allJets().size() >= 2) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[1].reference()))->at(0));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pba3:
      if (event->allJets().size() >= 3) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[2].reference()))->at(0));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pba4:
      if (event->allJets().size() >= 4) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[3].reference()))->at(0));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pba5:
      if (event->allJets().size() >= 5) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[4].reference()))->at(0));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pba6:
      if (event->allJets().size() >= 6) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[5].reference()))->at(0));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pba7:
      if (event->allJets().size() >= 7) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[6].reference()))->at(0));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pba8:
      if (event->allJets().size() >= 8) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[7].reference()))->at(0));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pba9:
      if (event->allJets().size() >= 9) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[8].reference()))->at(0));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pba10:
      if (event->allJets().size() >= 10) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[9].reference()))->at(0));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pca1:
      if (!event->allJets().empty()) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[0].reference()))->at(1));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pca2:
      if (event->allJets().size() >= 2) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[1].reference()))->at(1));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pca3:
      if (event->allJets().size() >= 3) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[2].reference()))->at(1));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pca4:
      if (event->allJets().size() >= 4) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[3].reference()))->at(1));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pca5:
      if (event->allJets().size() >= 5) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[4].reference()))->at(1));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pca6:
      if (event->allJets().size() >= 6) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[5].reference()))->at(1));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pca7:
      if (event->allJets().size() >= 7) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[6].reference()))->at(1));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pca8:
      if (event->allJets().size() >= 8) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[7].reference()))->at(1));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pca9:
      if (event->allJets().size() >= 9) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[8].reference()))->at(1));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pca10:
      if (event->allJets().size() >= 10) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[9].reference()))->at(1));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pua1:
      if (!event->allJets().empty()) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[0].reference()))->at(2));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pua2:
      if (event->allJets().size() >= 2) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[1].reference()))->at(2));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pua3:
      if (event->allJets().size() >= 3) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[2].reference()))->at(2));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pua4:
      if (event->allJets().size() >= 4) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[3].reference()))->at(2));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pua5:
      if (event->allJets().size() >= 5) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[4].reference()))->at(2));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pua6:
      if (event->allJets().size() >= 6) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[5].reference()))->at(2));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pua7:
      if (event->allJets().size() >= 7) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[6].reference()))->at(2));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pua8:
      if (event->allJets().size() >= 8) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[7].reference()))->at(2));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pua9:
      if (event->allJets().size() >= 9) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[8].reference()))->at(2));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pua10:
      if (event->allJets().size() >= 10) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[9].reference()))->at(2));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptaua1:
      if (!event->allJets().empty()) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[0].reference()))->at(3));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptaua2:
      if (event->allJets().size() >= 2) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[1].reference()))->at(3));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptaua3:
      if (event->allJets().size() >= 3) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[2].reference()))->at(3));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptaua4:
      if (event->allJets().size() >= 4) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[3].reference()))->at(3));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptaua5:
      if (event->allJets().size() >= 5) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[4].reference()))->at(3));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptaua6:
      if (event->allJets().size() >= 6) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[5].reference()))->at(3));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptaua7:
      if (event->allJets().size() >= 7) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[6].reference()))->at(3));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptaua8:
      if (event->allJets().size() >= 8) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[7].reference()))->at(3));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptaua9:
      if (event->allJets().size() >= 9) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[8].reference()))->at(3));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptaua10:
      if (event->allJets().size() >= 10) {
	value = static_cast<double>((_jets->tagScores(event->allJets()[9].reference()))->at(3));
        } else {
            localValid = false;
        }
        break;	
    case Quantity::TruthFlava1:
      if (!event->allJets().empty()) {
	value = static_cast<double>(_jets->flavourLabel(event->allJets()[0].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthFlava2:
      if (event->allJets().size() >= 2) {
	value = static_cast<double>(_jets->flavourLabel(event->allJets()[1].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthFlava3:
      if (event->allJets().size() >= 3) {
	value = static_cast<double>(_jets->flavourLabel(event->allJets()[2].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthFlava4:
      if (event->allJets().size() >= 4) {
	value = static_cast<double>(_jets->flavourLabel(event->allJets()[3].reference()));
        } else {
            localValid = false;
        }
        break;
	case Quantity::TruthFlava5:
      if (event->allJets().size() >= 5) {
	value = static_cast<double>(_jets->flavourLabel(event->allJets()[4].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthFlava6:
      if (event->allJets().size() >= 6) {
	value = static_cast<double>(_jets->flavourLabel(event->allJets()[5].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthFlava7:
      if (event->allJets().size() >= 7) {
	value = static_cast<double>(_jets->flavourLabel(event->allJets()[6].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthFlava8:
      if (event->allJets().size() >= 8) {
	value = static_cast<double>(_jets->flavourLabel(event->allJets()[7].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthFlava9:
      if (event->allJets().size() >= 9) {
	value = static_cast<double>(_jets->flavourLabel(event->allJets()[8].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthFlava10:
      if (event->allJets().size() >= 10) {
	value = static_cast<double>(_jets->flavourLabel(event->allJets()[9].reference()));
        } else {
            localValid = false;
        }
        break;

    case Quantity::FlavourLabelMassblMax:
        if (!event->leptons().empty() && !event->bJets().empty()) {
            double valueMass = DBL_MIN;
            value = 0;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const LorentzChargeVector v = l + b;
                    if (v.M() > valueMass) {
                        valueMass = v.M();
                        value = _jets->flavourLabel(b.reference());
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::FlavourLabelMassblMin:
        if (!event->leptons().empty() && !event->bJets().empty()) {
            double valueMass = DBL_MAX;
            value = 0;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const LorentzChargeVector v = l + b;
                    if (v.M() < valueMass) {
                        valueMass = v.M();
                        value = _jets->flavourLabel(b.reference());
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::FlavourLabelTruthMassblMin:
        if (!event->truthLeptons().empty() && !event->truthBJets().empty()) {
            double valueMass = DBL_MAX;
            value = 0;
            for (const LorentzChargeVector &l : event->truthLeptons()) {
                for (const LorentzChargeVector &b : event->truthBJets()) {
                    const LorentzChargeVector v = l + b;
                    if (v.M() < valueMass) {
                        valueMass = v.M();
                        value = _truthJets->flavourLabel(b.reference());
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::FlavourLabelTransverseMassblMax:
        if (event->bJets().size() >= 2) {
            double valueMass = DBL_MIN;
            value = 0;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const double mt = transverseVector({b, l}, event->MET()).M();
                    if (mt > valueMass) {
                        valueMass = mt;
                        value = _jets->flavourLabel(b.reference());
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::FlavourLabelTransverseMassblMin:
        if (event->bJets().size() >= 2) {
            double valueMass = DBL_MAX;
            value = 0;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const double mt = transverseVector({b, l}, event->MET()).M();
                    if (mt < valueMass) {
                        valueMass = mt;
                        value = _jets->flavourLabel(b.reference());
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthLabelj1:
        if (!event->lightJets().empty()) {
            value = static_cast<double>(_jets->truthLabel(event->lightJets()[0].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthLabelj2:
        if (event->lightJets().size() >= 2) {
            value = static_cast<double>(_jets->truthLabel(event->lightJets()[1].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthLabelb1:
        if (!event->bJets().empty()) {
            value = static_cast<double>(_jets->truthLabel(event->bJets()[0].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthLabelb2:
        if (event->bJets().size() >= 2) {
            value = static_cast<double>(_jets->truthLabel(event->bJets()[1].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthLabelMassblMax:
        if (!event->leptons().empty() && !event->bJets().empty()) {
            double valueMass = DBL_MIN;
            value = 0;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const LorentzChargeVector v = l + b;
                    if (v.M() > valueMass) {
                        valueMass = v.M();
                        value = _jets->truthLabel(b.reference());
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthLabelMassblMin:
        if (!event->leptons().empty() && !event->bJets().empty()) {
            double valueMass = DBL_MAX;
            value = 0;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const LorentzChargeVector v = l + b;
                    if (v.M() < valueMass) {
                        valueMass = v.M();
                        value = _jets->truthLabel(b.reference());
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthLabelTruthMassblMin:
        if (!event->truthLeptons().empty() && !event->truthBJets().empty()) {
            double valueMass = DBL_MAX;
            value = 0;
            for (const LorentzChargeVector &l : event->truthLeptons()) {
                for (const LorentzChargeVector &b : event->truthBJets()) {
                    const LorentzChargeVector v = l + b;
                    if (v.M() < valueMass) {
                        valueMass = v.M();
                        value = _truthJets->truthLabel(b.reference());
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthLabelTransverseMassblMax:
        if (event->bJets().size() >= 2) {
            double valueMass = DBL_MIN;
            value = 0;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const double mt = transverseVector({b, l}, event->MET()).M();
                    if (mt > valueMass) {
                        valueMass = mt;
                        value = _jets->truthLabel(b.reference());
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthLabelTransverseMassblMin:
        if (event->bJets().size() >= 2) {
            double valueMass = DBL_MAX;
            value = 0;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const double mt = transverseVector({b, l}, event->MET()).M();
                    if (mt < valueMass) {
                        valueMass = mt;
                        value = _jets->truthLabel(b.reference());
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthLabelWj1:
        if (event->hadronicW().size() >= 2) {
            value = static_cast<double>(_jets->truthLabel(event->hadronicW()[1].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthLabelWj2:
        if (event->hadronicW().size() >= 3) {
            value = static_cast<double>(_jets->truthLabel(event->hadronicW()[2].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthWCandidate:
        if (event->hadronicW().size() >= 3) {
            value = static_cast<double>(_jets->truthWCandidate(event->hadronicW()[1].reference(), event->hadronicW()[2].reference()));
        } else if (event->hadronicW().size() == 2) {
            value = static_cast<double>(_jets->truthWCandidate(event->hadronicW()[1].reference()));
        } else if (event->lightJets().size() >= 2) {
            value = static_cast<double>(_jets->truthWCandidate(event->lightJets()[0].reference(), event->lightJets()[1].reference()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::GenFiltHT:
        value = _event->genFiltHT() * Units::GeV;
        break;
    case Quantity::GenFiltMET:
        value = _event->genFiltMET() * Units::GeV;
        break;
    case Quantity::NWBosons:
        value = static_cast<double>(_candidates_W);
        break;
    case Quantity::NZBosonsLep:
        value = static_cast<double>(_candidates_Z_lep);
        break;
    case Quantity::NZBosonsHad:
        value = static_cast<double>(_candidates_Z_had);
        break;
    case Quantity::NHBosons:
        value = static_cast<double>(_candidates_H);
        break;
    case Quantity::NWHBosons:
        value = static_cast<double>(_candidates_WH);
        break;
    case Quantity::NTruthBJetsHF:
        value = static_cast<double>(_truthJets->bJetsHF().size());
        break;
    case Quantity::NTruthCJetsHF:
        value = static_cast<double>(_truthJets->cJetsHF().size());
        break;
    case Quantity::Mu:
        value = _event->correctedMu();
        break;
    case Quantity::WWClassification:
        value = _event->WWClassification();
        break;
    case Quantity::JetTruthClassification:
    case Quantity::BJetTruthClassification:
    case Quantity::JetFlavourClassification:
    case Quantity::BJetFlavourClassification:
        localValid = false;
        break;
    case Quantity::Mass2l:
    case Quantity::Mass3l:
    case Quantity::Mass4l:
    case Quantity::Mass5l:
    case Quantity::Mass2j:
    case Quantity::Mass2b:
    case Quantity::Mass2a:
    case Quantity::Mass2j2b:
    case Quantity::Mass2j2l:
    case Quantity::Mass2j1lMax:
    case Quantity::Mass2jl1:
    case Quantity::Mass2jl2:
    case Quantity::Massb1l1:
    case Quantity::Massb2l1:
    case Quantity::MassalMax:
    case Quantity::MassalMin:
    case Quantity::MassblMax:
    case Quantity::MassblMin:
    case Quantity::MassblMinJetIndex:
    case Quantity::MassblMinJetIndexDR:
    case Quantity::Massbjj:
    case Quantity::MassblSelected:
    case Quantity::MassbWhadSelected:
    case Quantity::MassWhadbbl:
    case Quantity::MinimaxWhadbbl:
    case Quantity::MassWhad:
    case Quantity::MassWhadForParticle:
    case Quantity::MassWhadForParticleOneJet:
    case Quantity::MassWhadForParticleTwoJet:
    case Quantity::MassWlep:
    case Quantity::MassWlepForParticle:
    case Quantity::MassTop:
    case Quantity::TransverseMass:
    case Quantity::TransverseMassMET:
    case Quantity::TransverseMassLep:
    case Quantity::TransverseMassLepMET:
    case Quantity::TransverseMassl1:
    case Quantity::TransverseMassl2:
    case Quantity::TransverseMassl3:
    case Quantity::TransverseMassl4:
    case Quantity::TransverseMassb1l1:
    case Quantity::TransverseMassb2l1:
    case Quantity::TransverseMassblMax:
    case Quantity::TransverseMassblMin:
    case Quantity::MT2_2l:
    case Quantity::aMT2_2t:
    case Quantity::Aplanarity:
    case Quantity::MassMinimax:
    case Quantity::Mass2lMET:
    case Quantity::Mass3lMET:
    case Quantity::Mass4lMET:
    case Quantity::Mass5lMET:
    case Quantity::MET:
    case Quantity::METPhi:
    case Quantity::METPerpLep:
    case Quantity::METSigHT:
    case Quantity::Ht:
    case Quantity::HtMET:
    case Quantity::HtLep:
    case Quantity::HtLepMET:
    case Quantity::HtLep2j:
    case Quantity::HtLep2jMET:
    case Quantity::HtLep2b:
    case Quantity::HtLep2bMET:
    case Quantity::HtJets:
    case Quantity::HtLightJets:
    case Quantity::HtBJets:
    case Quantity::Ht2l:
    case Quantity::Ht2j:
    case Quantity::Ht2b:
    case Quantity::PtWbWb:
    case Quantity::PtWbWbNoMET:
    case Quantity::Pt2l:
    case Quantity::Pt3l:
    case Quantity::Pt4l:
    case Quantity::Ptl1:
    case Quantity::Ptl2:
    case Quantity::Ptl3:
    case Quantity::Ptl4:
    case Quantity::Pt2j:
    case Quantity::Pta1:
    case Quantity::Pta2:
    case Quantity::Pta3:
    case Quantity::Pta4:
    case Quantity::Pta5:
    case Quantity::Pta6:
    case Quantity::Pta7:
    case Quantity::Pta8:
    case Quantity::Pta9:
    case Quantity::Pta10:
    case Quantity::Etaa1:
    case Quantity::Etaa2:
    case Quantity::Etaa3:
    case Quantity::Etaa4:
    case Quantity::Etaa5:
    case Quantity::Etaa6:
    case Quantity::Etaa7:
    case Quantity::Etaa8:
    case Quantity::Etaa9:
    case Quantity::Etaa10:
    case Quantity::Phia1:
    case Quantity::Phia2:
    case Quantity::Phia3:
    case Quantity::Phia4:
    case Quantity::Phia5:
    case Quantity::Phia6:
    case Quantity::Phia7:
    case Quantity::Phia8:
    case Quantity::Phia9:
    case Quantity::Phia10:
    case Quantity::Ea1:
    case Quantity::Ea2:
    case Quantity::Ea3:
    case Quantity::Ea4:
    case Quantity::Ea5:
    case Quantity::Ea6:
    case Quantity::Ea7:
    case Quantity::Ea8:
    case Quantity::Ea9:
    case Quantity::Ea10:
    case Quantity::Pthc1:
    case Quantity::Pthc2: 
    case Quantity::Etahc1:
    case Quantity::Etahc2: 
    case Quantity::Phihc1:
    case Quantity::Phihc2: 
    case Quantity::Ehc1:
    case Quantity::Ehc2: 
    case Quantity::Ptj1:
    case Quantity::Ptj2:
    case Quantity::Ptj3:
    case Quantity::Ptj4:
    case Quantity::Pt2b:
    case Quantity::Ptb1:
    case Quantity::Ptb2:
    case Quantity::Ptb1b2Asymmetry:
    case Quantity::Ptb1b2Fraction:
    case Quantity::PtOWj1:
    case Quantity::PtOWj2:
    case Quantity::Ptbjj:
    case Quantity::PtblSelected:
    case Quantity::PtWhadbbl:
    case Quantity::PtbWhadSelected:
    case Quantity::PtWhad:
    case Quantity::PtWhadForParticle:
    case Quantity::PtWhadForParticleOneJet:
    case Quantity::PtWhadForParticleTwoJet:
    case Quantity::PtWlep:
    case Quantity::PtWlepForParticle:
    case Quantity::PtWj1:
    case Quantity::PtWj2:
    case Quantity::PtTop:
    case Quantity::Ptph1:
    case Quantity::Eta2l:
    case Quantity::Eta3l:
    case Quantity::Eta4l:
    case Quantity::Etal1:
    case Quantity::Etal2:
    case Quantity::Etal3:
    case Quantity::Etal4:
    case Quantity::Eta2j:
    case Quantity::Etaj1:
    case Quantity::Etaj2:
    case Quantity::Etaj3:
    case Quantity::Etaj4:
    case Quantity::Eta2b:
    case Quantity::Etab1:
    case Quantity::Etab2:
    case Quantity::EtaOWj1:
    case Quantity::EtaOWj2:
    case Quantity::EtablSelected:
    case Quantity::EtabWhadSelected:
    case Quantity::EtaWhadbbl:
    case Quantity::EtaWhad:
    case Quantity::EtaWhadForParticle:
    case Quantity::EtaWhadForParticleOneJet:
    case Quantity::EtaWhadForParticleTwoJet:
    case Quantity::EtaWlep:
    case Quantity::EtaWlepForParticle:
    case Quantity::EtaWj1:
    case Quantity::EtaWj2:
    case Quantity::EtaTop:
    case Quantity::Etaph1:
    case Quantity::Rapiditybl:
    case Quantity::RapiditybWhad:
    case Quantity::RapidityWhadbbl:
    case Quantity::RapidityWhad:
    case Quantity::RapidityWhadForParticle:
    case Quantity::RapidityWhadForParticleOneJet:
    case Quantity::RapidityWhadForParticleTwoJet:
    case Quantity::RapidityWlep:
    case Quantity::RapidityWlepForParticle:
    case Quantity::Phi2l:
    case Quantity::Phi3l:
    case Quantity::Phi4l:
    case Quantity::Phil1:
    case Quantity::Phil2:
    case Quantity::Phil3:
    case Quantity::Phil4:
    case Quantity::Phi2j:
    case Quantity::Phij1:
    case Quantity::Phij2:
    case Quantity::Phij3:
    case Quantity::Phij4:
    case Quantity::Phi2b:
    case Quantity::Phib1:
    case Quantity::Phib2:
    case Quantity::PhiOWj1:
    case Quantity::PhiOWj2:
    case Quantity::PhiWhad:
    case Quantity::PhiWhadForParticle:
    case Quantity::PhiWlep:
    case Quantity::PhiWlepForParticle:
    case Quantity::PhiWj1:
    case Quantity::PhiWj2:
    case Quantity::PhiTop:
    case Quantity::Phiph1:
    case Quantity::DeltaEta2l12:
    case Quantity::DeltaEta2l13:
    case Quantity::DeltaEta2l23:
    case Quantity::DeltaPhi2l12:
    case Quantity::DeltaPhi2l13:
    case Quantity::DeltaPhi2l23:
    case Quantity::DeltaEta2j:
    case Quantity::DeltaPhi2j:
    case Quantity::DeltaPhij1l1:
    case Quantity::DeltaR2l12:
    case Quantity::DeltaR2l13:
    case Quantity::DeltaR2l23:
    case Quantity::DeltaR2j:
    case Quantity::DeltaR2jCl:
    case Quantity::DeltaRj1Cl:
    case Quantity::DeltaRj2Cl:
    case Quantity::DeltaR2jW:
    case Quantity::DeltaR2jTop:
    case Quantity::DeltaR2b:
    case Quantity::DeltaR2bl1:
    case Quantity::DeltaRb1l1:
    case Quantity::DeltaRb2l1:
    case Quantity::DeltaRblC:
    case Quantity::DeltaRbjj:
    case Quantity::DeltaRblSelected:
    case Quantity::DeltaRbWhadSelected:
    case Quantity::DeltaPhiMET2l:
    case Quantity::DeltaPhiMET3l:
    case Quantity::DeltaPhiMET4l:
    case Quantity::DeltaPhiMETl1:
    case Quantity::DeltaPhiMETl2:
    case Quantity::DeltaPhiMETl3:
    case Quantity::DeltaPhiMETl4:
    case Quantity::DeltaPhiMETCl:
    case Quantity::DeltaPhiMET2j:
    case Quantity::DeltaPhiMETa1:
    case Quantity::DeltaPhiMETa2:
    case Quantity::DeltaPhiMETa3:
    case Quantity::DeltaPhiMETa4:
    case Quantity::LeptonClassification:
    case Quantity::ElectronClassification:
    case Quantity::MuonClassification:
    case Quantity::METTight:
    case Quantity::METLoose:
    case Quantity::METStrictlyLoose:
    case Quantity::PtTight:
    case Quantity::PtLoose:
    case Quantity::PtStrictlyLoose:
    case Quantity::PtResMuon:
    case Quantity::PtLep:
    case Quantity::EtaTight:
    case Quantity::EtaLoose:
    case Quantity::EtaStrictlyLoose:
    case Quantity::EtaCCTight:
    case Quantity::EtaCCLoose:
    case Quantity::EtaCCStrictlyLoose:
    case Quantity::MLScore:
    case Quantity::MLMass:
    case Quantity::SecondaryMLMass:
    case Quantity::TruthPtWhad:
    case Quantity::TruthPtParticleWhad:
    case Quantity::TruthPtParticleWhadOneJet:
    case Quantity::TruthPtParticleWhadTwoJet:
    case Quantity::TruthPtWlep:
    case Quantity::TruthPtParticleWlep:
    case Quantity::TruthPt2l:
    case Quantity::TruthPt3l:
    case Quantity::TruthPt4l:
    case Quantity::TruthPtl1:
    case Quantity::TruthPtl2:
    case Quantity::TruthPtl3:
    case Quantity::TruthPtl4:
    case Quantity::TruthPt2j:
    case Quantity::TruthPta1:
    case Quantity::TruthPta2:
    case Quantity::TruthPta3:
    case Quantity::TruthPta4:
    case Quantity::TruthPta5:
    case Quantity::TruthPta6:
    case Quantity::TruthPtj1:
    case Quantity::TruthPtj2:
    case Quantity::TruthPtj3:
    case Quantity::TruthPtj4:
    case Quantity::TruthPt2b:
    case Quantity::TruthPtb1:
    case Quantity::TruthPtb2:
    case Quantity::TruthPtb1b2Asymmetry:
    case Quantity::TruthPtb1b2Fraction:
    case Quantity::TruthPtOWj1:
    case Quantity::TruthPtOWj2:
    case Quantity::TruthPtParticleblSelected:
    case Quantity::TruthPtParticlebWhadSelected:
    case Quantity::TruthPtParticleWhadbbl:
    case Quantity::TruthEtaWhad:
    case Quantity::TruthEtaParticleWhad:
    case Quantity::TruthEtaParticleWhadOneJet:
    case Quantity::TruthEtaParticleWhadTwoJet:
    case Quantity::TruthEtaWlep:
    case Quantity::TruthEtaParticleWlep:
    case Quantity::TruthEta2l:
    case Quantity::TruthEta3l:
    case Quantity::TruthEta4l:
    case Quantity::TruthEtal1:
    case Quantity::TruthEtal2:
    case Quantity::TruthEtal3:
    case Quantity::TruthEtal4:
    case Quantity::TruthEta2j:
    case Quantity::TruthEtaj1:
    case Quantity::TruthEtaj2:
    case Quantity::TruthEtaj3:
    case Quantity::TruthEtaj4:
    case Quantity::TruthEta2b:
    case Quantity::TruthEtab1:
    case Quantity::TruthEtab2:
    case Quantity::TruthEtaOWj1:
    case Quantity::TruthEtaOWj2:
    case Quantity::TruthEtaParticleblSelected:
    case Quantity::TruthEtaParticlebWhadSelected:
    case Quantity::TruthEtaParticleWhadbbl:
    case Quantity::TruthRapidityWhad:
    case Quantity::TruthRapidityParticleWhad:
    case Quantity::TruthRapidityParticleWhadOneJet:
    case Quantity::TruthRapidityParticleWhadTwoJet:
    case Quantity::TruthRapidityWlep:
    case Quantity::TruthRapidityParticleWlep:
    case Quantity::TruthRapidityParticlebl:
    case Quantity::TruthRapidityParticlebWhad:
    case Quantity::TruthRapidityParticleWhadbbl:
    case Quantity::TruthPhiWhad:
    case Quantity::TruthPhiParticleWhad:
    case Quantity::TruthPhiWlep:
    case Quantity::TruthPhiParticleWlep:
    case Quantity::TruthPhi2l:
    case Quantity::TruthPhi3l:
    case Quantity::TruthPhi4l:
    case Quantity::TruthPhil1:
    case Quantity::TruthPhil2:
    case Quantity::TruthPhil3:
    case Quantity::TruthPhil4:
    case Quantity::TruthPhi2j:
    case Quantity::TruthPhij1:
    case Quantity::TruthPhij2:
    case Quantity::TruthPhij3:
    case Quantity::TruthPhij4:
    case Quantity::TruthPhi2b:
    case Quantity::TruthPhib1:
    case Quantity::TruthPhib2:
    case Quantity::TruthPhiOWj1:
    case Quantity::TruthPhiOWj2:
    case Quantity::TruthMET:
    case Quantity::TruthMETPhi:
    case Quantity::TruthMass2b:
    case Quantity::TruthMassb1l1:
    case Quantity::TruthMassb2l1:
    case Quantity::TruthMassalMax:
    case Quantity::TruthMassalMin:
    case Quantity::TruthMassblMax:
    case Quantity::TruthMassblMin:
    case Quantity::TruthMassblMinJetIndex:
    case Quantity::TruthMassblMinJetIndexDR:
    case Quantity::TruthMassParticleblSelected:
    case Quantity::TruthMassParticlebWhadSelected:
    case Quantity::TruthMassParticleWhadbbl:
    case Quantity::TruthMinimaxParticleWhadbbl:
    case Quantity::TruthMassWhad:
    case Quantity::TruthMassParticleWhad:
    case Quantity::TruthMassParticleWhadOneJet:
    case Quantity::TruthMassParticleWhadTwoJet:
    case Quantity::TruthMassWlep:
    case Quantity::TruthMassParticleWlep:
    case Quantity::TruthTransverseMass:
    case Quantity::TruthTransverseMassMET:
    case Quantity::TruthTransverseMassLep:
    case Quantity::TruthTransverseMassLepMET:
    case Quantity::TruthTransverseMassb1l1:
    case Quantity::TruthTransverseMassb2l1:
    case Quantity::TruthTransverseMassblMax:
    case Quantity::TruthTransverseMassblMin:
    case Quantity::TruthAMT2_2t:
    case Quantity::TruthDeltaR2b:
    case Quantity::TruthDeltaR2bl1:
    case Quantity::TruthDeltaRParticleblSelected:
    case Quantity::TruthDeltaRParticlebWhadSelected:
    case Quantity::NLeptons:
    case Quantity::NElectrons:
    case Quantity::NMuons:
    case Quantity::NPhotons:
    case Quantity::NJets:
    case Quantity::NLightJets:
    case Quantity::NBJets:
    case Quantity::NCJets:
    case Quantity::NBCJets:
    case Quantity::NJetsOutsideW:
    case Quantity::NTopHad:
    case Quantity::NTruthLeptons:
    case Quantity::NTruthElectrons:
    case Quantity::NTruthMuons:
    case Quantity::NTruthJets:
    case Quantity::NTruthLightJets:
    case Quantity::NTruthBJets:
    case Quantity::FakeRateSpecial:
    case Quantity::FakeFactorSpecial:
    case Quantity::YieldSpecial:
    case Quantity::SysSpecial:
    case Quantity::EventWeight:
    case Quantity::TruthIgnored:
    case Quantity::Unknown:
        return FillAlgorithmBase::getQuantityValue(quantity, event, valid);
    }

    if (valid != nullptr) {
        *valid &= localValid;
    }

    return value;
}

} // namespace TNAnalysis
