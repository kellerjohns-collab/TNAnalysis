#include "fill/FillAlgorithmBase.h"

#include "common/Constants.h"
#include "common/Helpers.h"
#include "common/LorentzChargeVector.h"
#include "common/Quantity.h"
#include "common/errors/Exceptions.h"
#include "fill/EventData.h"
#include "tools/EventShapeVariables.h"
#include "tools/MT2.h"

#include <Math/GenVector/VectorUtil.h>

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <cstdlib>

namespace TNAnalysis
{

double FillAlgorithmBase::getQuantityValue(Quantity::Type quantity,
                                           const EventData *event,
                                           bool *valid)
{
    return quantityValue(quantity, event, valid);
}

// NOLINTNEXTLINE(google-readability-function-size,readability-function-size)
double FillAlgorithmBase::quantityValue(Quantity::Type quantity,
                                        const EventData *event,
                                        bool *valid)
{
    using ROOT::Math::VectorUtil::DeltaPhi;
    using ROOT::Math::VectorUtil::DeltaR;

    double value = DBL_MIN;
    bool localValid = true;

    switch (quantity) {
    case Quantity::Mass2l:
        if (event->leptons().size() >= 2) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass3l:
        if (event->leptons().size() >= 3) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass4l:
        if (event->leptons().size() >= 4) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2] + event->leptons()[3];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass5l:
        if (event->leptons().size() >= 5) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2] + event->leptons()[3] + event->leptons()[4];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2j:
        if (event->lightJets().size() >= 2) {
            const LorentzChargeVector v = event->lightJets()[0] + event->lightJets()[1];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2b:
        if (event->bJets().size() >= 2) {
            const LorentzChargeVector v = event->bJets()[0] + event->bJets()[1];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2a:
        if (event->allJets().size() >= 2) {
            const LorentzChargeVector v = event->allJets()[0] + event->allJets()[1];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2j2b:
        if (event->lightJets().size() >= 2 && event->bJets().size() >= 2) {
            const LorentzChargeVector v = event->lightJets()[0] + event->lightJets()[1] + event->bJets()[0] + event->bJets()[1];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2j2l:
        if (event->lightJets().size() >= 2 && event->leptons().size() >= 2) {
            const LorentzChargeVector v = event->lightJets()[0] + event->lightJets()[1] + event->leptons()[0] + event->leptons()[1];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2j1lMax:
        if (event->lightJets().size() >= 2 && event->leptons().size() >= 2) {
            const LorentzChargeVector v1 = event->lightJets()[0] + event->lightJets()[1] + event->leptons()[0];
            const LorentzChargeVector v2 = event->lightJets()[0] + event->lightJets()[1] + event->leptons()[1];
            value = std::max(v1.M(), v2.M());
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2jl1:
        if (event->lightJets().size() >= 2 && !event->leptons().empty()) {
            const LorentzChargeVector v = event->lightJets()[0] + event->lightJets()[1] + event->leptons()[0];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2jl2:
        if (event->lightJets().size() >= 2 && event->leptons().size() >= 2) {
            const LorentzChargeVector v = event->lightJets()[0] + event->lightJets()[1] + event->leptons()[1];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Massb1l1:
        if (!event->leptons().empty() && !event->bJets().empty()) {
            const LorentzChargeVector v = event->leptons()[0] + event->bJets()[0];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Massb2l1:
        if (!event->leptons().empty() && event->bJets().size() >= 2) {
            const LorentzChargeVector v = event->leptons()[0] + event->bJets()[1];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassalMax:
        if (!event->leptons().empty() && !event->allJets().empty()) {
            value = DBL_MIN;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &j : event->allJets()) {
                    const LorentzChargeVector v = l + j;
                    value = std::max(v.M(), value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassalMin:
        if (!event->leptons().empty() && !event->allJets().empty()) {
            value = DBL_MAX;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &j : event->allJets()) {
                    const LorentzChargeVector v = l + j;
                    value = std::min(v.M(), value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassblMax:
        if (!event->leptons().empty() && !event->bJets().empty()) {
            value = DBL_MIN;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const LorentzChargeVector v = l + b;
                    value = std::max(v.M(), value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassblMin:
        if (!event->leptons().empty() && !event->bJets().empty()) {
            value = DBL_MAX;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const LorentzChargeVector v = l + b;
                    value = std::min(v.M(), value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassblMinJetIndex:
        if (!event->leptons().empty() && !event->bJets().empty()) {
            double massValue = DBL_MAX;
            value = 0;
            for (size_t i{}; i < event->leptons().size(); i++) {
                for (size_t j{}; j < event->bJets().size(); j++) {
                    const LorentzChargeVector v = event->bJets()[j] + event->leptons()[i];
                    if (v.M() < massValue) {
                        massValue = v.M();
                        value = static_cast<int>(j);
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassblMinJetIndexDR:
        if (!event->leptons().empty() && !event->bJets().empty()) {
            double massValue = DBL_MAX;
            int minIndexReco = 0;
            for (size_t i{}; i < event->leptons().size(); i++) {
                for (size_t j{}; j < event->bJets().size(); j++) {
                    const LorentzChargeVector v = event->bJets()[j] + event->leptons()[i];
                    if (v.M() < massValue) {
                        massValue = v.M();
                        minIndexReco = static_cast<int>(j);
                    }
                }
            }
            value = -1;
            double dR = 0;
            double minDR = DBL_MAX;
            int truthJetIndex = -1;
            if (event->truthBJets().empty()) {
                value = -1;
            } else {
                for (size_t k{}; k < event->truthBJets().size(); k++) {
                    dR = std::abs(DeltaR(event->bJets()[minIndexReco], event->truthBJets()[k]));
                    if (dR < 0.4 && dR < minDR) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                        minDR = dR;
                        truthJetIndex = static_cast<int>(k);
                        value = truthJetIndex;
                    }
                }
            }
        } else {
            localValid = false;
        }

        break;
    case Quantity::Massbjj:
        if (!event->bJets().empty() && event->lightJets().size() >= 2) {
            size_t indexB{};
            size_t indexJ1{};
            size_t indexJ2{1};
            double pt{};
            for (size_t i{}; i < event->bJets().size(); i++) {
                for (size_t j{}; j < event->lightJets().size() - 1; j++) {
                    for (size_t k{j + 1}; k < event->lightJets().size(); k++) {
                        const LorentzChargeVector v = event->bJets()[i] + event->lightJets()[j] + event->lightJets()[k];
                        if (v.Pt() > pt) {
                            pt = v.Pt();
                            indexB = i;
                            indexJ1 = j;
                            indexJ2 = k;
                        }
                    }
                }
            }
            const LorentzChargeVector vf = event->bJets()[indexB] + event->lightJets()[indexJ1] + event->lightJets()[indexJ2];
            value = vf.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassblSelected:
        if (!event->leptonicTops().empty()) {
            value = event->leptonicTops()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassbWhadSelected:
        if (!event->hadronicTops().empty()) {
            value = event->hadronicTops()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassWhadbbl:
        if (!event->hadronicW().empty() && event->bJets().size() >= 2 && !event->leptons().empty()) {
            const LorentzChargeVector v = event->hadronicW()[0] + event->bJets()[0] + event->bJets()[1] + event->leptons()[0];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::MinimaxWhadbbl:
        if (!event->hadronicW().empty() && event->bJets().size() >= 2 && !event->leptons().empty()) {
            const double whad_b_leading_M = (event->hadronicW()[0] + event->bJets()[0]).M();
            const double whad_b_subleading_M = (event->hadronicW()[0] + event->bJets()[1]).M();
            const double lepton_b_leading_M = (event->leptons()[0] + event->bJets()[0]).M();
            const double lepton_b_subleading_M = (event->leptons()[0] + event->bJets()[1]).M();

            const double max_1 = std::max(whad_b_leading_M, lepton_b_subleading_M);
            const double max_2 = std::max(whad_b_subleading_M, lepton_b_leading_M);
            value = std::min(max_1, max_2);
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassWhad:
    case Quantity::MassWhadForParticle:
        if (!event->hadronicW().empty()) {
            value = event->hadronicW()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassWhadForParticleOneJet:
        if (!event->hadronicW().empty() && event->hadronicW().size() <= 2) {
            value = event->hadronicW()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassWhadForParticleTwoJet:
        if (event->hadronicW().size() > 2) {
            value = event->hadronicW()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassWlep:
    case Quantity::MassWlepForParticle:
        if (!event->leptonicW().empty()) {
            value = event->leptonicW()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassTop:
        if (!event->hadronicTops().empty()) {
            value = event->hadronicTops()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMass:
        if (!event->leptons().empty() || !event->lightJets().empty()) {
            value = transverseVector(join(event->leptons(), event->lightJets()), event->MET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMassMET:
        if (!event->leptons().empty() || !event->lightJets().empty()) {
            value = transverseVector(join(event->leptons(), event->lightJets()), event->MET()).M() + event->MET()->Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMassLep:
        if (!event->leptons().empty()) {
            value = transverseVector(event->leptons(), event->MET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMassLepMET:
        if (!event->leptons().empty()) {
            value = transverseVector(event->leptons(), event->MET()).M() + event->MET()->Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMassl1:
        if (!event->leptons().empty()) {
            value = transverseVector({event->leptons()[0]}, event->MET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMassl2:
        if (event->leptons().size() >= 2) {
            value = transverseVector({event->leptons()[1]}, event->MET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMassl3:
        if (event->leptons().size() >= 3) {
            value = transverseVector({event->leptons()[2]}, event->MET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMassl4:
        if (event->leptons().size() >= 4) {
            value = transverseVector({event->leptons()[3]}, event->MET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMassb1l1:
        if (!event->bJets().empty() && !event->leptons().empty()) {
            value = transverseVector({event->bJets()[0], event->leptons()[0]}, event->MET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMassb2l1:
        if (event->bJets().size() >= 2 && !event->leptons().empty()) {
            value = transverseVector({event->bJets()[1], event->leptons()[0]}, event->MET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMassblMax:
        if (!event->bJets().empty() && !event->leptons().empty()) {
            value = DBL_MIN;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const double mt = transverseVector({b, l}, event->MET()).M();
                    value = std::max(mt, value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TransverseMassblMin:
        if (!event->bJets().empty() && !event->leptons().empty()) {
            value = DBL_MAX;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const double mt = transverseVector({b, l}, event->MET()).M();
                    value = std::min(mt, value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::MT2_2l:
        if (event->leptons().size() >= 2) {
            value = MT2::compute(event->leptons()[0], event->leptons()[1], *event->MET(), 0., 0.);
        } else {
            localValid = false;
        }
        break;
    case Quantity::aMT2_2t:
        if (event->bJets().size() >= 2 && !event->leptons().empty()) {
            const double mt2a = MT2::compute(event->bJets()[0] + event->leptons()[0], event->bJets()[1], *event->MET(), 0., WBosonMass);
            const double mt2b = MT2::compute(event->bJets()[1] + event->leptons()[0], event->bJets()[0], *event->MET(), 0., WBosonMass);
            value = std::min(mt2a, mt2b);
        } else {
            localValid = false;
        }
        break;
    case Quantity::Aplanarity:
        if (event->allJets().size() >= 2) {
            const EventShapeVariables shape(event->allJets());
            value = shape.aplanarity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::MassMinimax:
        if (event->bJets().size() >= 2 && event->leptons().size() >= 2) {
            const LorentzChargeVector vl1j1 = event->leptons()[0] + event->bJets()[0];
            const LorentzChargeVector vl2j2 = event->leptons()[1] + event->bJets()[1];
            const LorentzChargeVector vl1j2 = event->leptons()[0] + event->bJets()[1];
            const LorentzChargeVector vl2j1 = event->leptons()[1] + event->bJets()[0];

            value = std::min(std::max(vl1j1.M(), vl2j2.M()), std::max(vl1j2.M(), vl2j1.M()));
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass2lMET:
        if (event->leptons().size() >= 2) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1];
            value = v.M() + event->MET()->Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass3lMET:
        if (event->leptons().size() >= 3) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2];
            value = v.M() + event->MET()->Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass4lMET:
        if (event->leptons().size() >= 4) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2] + event->leptons()[3];
            value = v.M() + event->MET()->Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Mass5lMET:
        if (event->leptons().size() > 4) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2] + event->leptons()[3] + event->leptons()[4];
            value = v.M() + event->MET()->Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::MET:
        value = event->MET()->Pt();
        break;
    case Quantity::METPhi:
        value = event->MET()->Phi();
        break;
    case Quantity::METPerpLep:
        value = event->MET()->Pt() * std::sin(std::abs(DeltaPhi(*event->MET(), event->leptons()[0])));
        break;
    case Quantity::METSigHT:
        value = event->MET()->Pt() / sqrt(calculateHt(event->leptons(), event->allJets()));
        break;
    case Quantity::Ht:
        value = calculateHt(event->leptons(), event->allJets());
        break;
    case Quantity::HtMET:
        value = (calculateHt(event->leptons(), event->allJets()) + event->MET()->Pt());
        break;
    case Quantity::HtLep:
        value = calculateHt(event->leptons(), {});
        break;
    case Quantity::HtLepMET:
        value = (calculateHt(event->leptons(), {}) + event->MET()->Pt());
        break;
    case Quantity::HtLep2j:
        if (event->lightJets().size() >= 2) {
            value = calculateHt(event->leptons(), {event->lightJets()[0], event->lightJets()[1]});
        } else {
            localValid = false;
        }
        break;
    case Quantity::HtLep2jMET:
        if (event->lightJets().size() >= 2) {
            value = (calculateHt(event->leptons(), {event->lightJets()[0], event->lightJets()[1]}) + event->MET()->Pt());
        } else {
            localValid = false;
        }
        break;
    case Quantity::HtLep2b:
        if (event->bJets().size() >= 2) {
            value = calculateHt(event->leptons(), {event->bJets()[0], event->bJets()[1]});
        } else {
            localValid = false;
        }
        break;
    case Quantity::HtLep2bMET:
        if (event->bJets().size() >= 2) {
            value = (calculateHt(event->leptons(), {event->bJets()[0], event->bJets()[1]}) + event->MET()->Pt());
        } else {
            localValid = false;
        }
        break;
    case Quantity::HtJets:
        value = calculateHt({}, event->allJets());
        break;
    case Quantity::HtLightJets:
        value = calculateHt({}, event->lightJets());
        break;
    case Quantity::HtBJets:
        value = calculateHt({}, event->bJets());
        break;
    case Quantity::Ht2l:
        if (event->leptons().size() >= 2) {
            value = calculateHt({event->leptons()[0], event->leptons()[1]}, {});
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ht2j:
        if (event->lightJets().size() >= 2) {
            value = calculateHt({}, {event->lightJets()[0], event->lightJets()[1]});
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ht2b:
        if (event->bJets().size() >= 2) {
            value = calculateHt({}, {event->bJets()[0], event->bJets()[1]});
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtWbWb:
        if (event->leptons().size() == 1 && event->lightJets().size() >= 2 && event->bJets().size() >= 2) {
            const LorentzChargeVector v = event->leptons()[0] + event->lightJets()[0] + event->lightJets()[1] + event->bJets()[0] + event->bJets()[1] + *event->MET();
            value = v.Pt();
        } else if (event->leptons().size() >= 2 && event->bJets().size() >= 2) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->bJets()[0] + event->bJets()[1] + *event->MET();
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtWbWbNoMET:
        if (event->leptons().size() == 1 && event->lightJets().size() >= 2 && event->bJets().size() >= 2) {
            const LorentzChargeVector v = event->leptons()[0] + event->lightJets()[0] + event->lightJets()[1] + event->bJets()[0] + event->bJets()[1];
            value = v.Pt();
        } else if (event->leptons().size() >= 2 && event->bJets().size() >= 2) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->bJets()[0] + event->bJets()[1];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pt2l:
        if (event->leptons().size() >= 2) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pt3l:
        if (event->leptons().size() >= 3) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pt4l:
        if (event->leptons().size() >= 4) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2] + event->leptons()[3];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptl1:
        if (!event->leptons().empty()) {
            value = event->leptons()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptl2:
        if (event->leptons().size() >= 2) {
            value = event->leptons()[1].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptl3:
        if (event->leptons().size() >= 3) {
            value = event->leptons()[2].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptl4:
        if (event->leptons().size() >= 4) {
            value = event->leptons()[3].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pt2j:
        if (event->lightJets().size() >= 2) {
            const LorentzChargeVector v = event->lightJets()[0] + event->lightJets()[1];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pta1:
        if (!event->allJets().empty()) {
            value = event->allJets()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pta2:
        if (event->allJets().size() >= 2) {
            value = event->allJets()[1].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pta3:
        if (event->allJets().size() >= 3) {
            value = event->allJets()[2].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pta4:
        if (event->allJets().size() >= 4) {
            value = event->allJets()[3].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pta5:
        if (event->allJets().size() >= 5) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            value = event->allJets()[4].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pta6:
        if (event->allJets().size() >= 6) {   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            value = event->allJets()[5].Pt(); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pta7:
        if (event->allJets().size() >= 7) {
            value = event->allJets()[6].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pta8:
        if (event->allJets().size() >= 8) {
            value = event->allJets()[7].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pta9:
        if (event->allJets().size() >= 9) {
            value = event->allJets()[8].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pta10:
        if (event->allJets().size() >= 10) {
            value = event->allJets()[9].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaa1:
        if (!event->allJets().empty()) {
            value = event->allJets()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaa2:
        if (event->allJets().size() >= 2) {
            value = event->allJets()[1].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaa3:
        if (event->allJets().size() >= 3) {
            value = event->allJets()[2].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaa4:
        if (event->allJets().size() >= 4) {
            value = event->allJets()[3].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaa5:
        if (event->allJets().size() >= 5) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            value = event->allJets()[4].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaa6:
        if (event->allJets().size() >= 6) {   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            value = event->allJets()[5].Eta(); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaa7:
        if (event->allJets().size() >= 7) {
            value = event->allJets()[6].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaa8:
        if (event->allJets().size() >= 8) {
            value = event->allJets()[7].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaa9:
        if (event->allJets().size() >= 9) {
            value = event->allJets()[8].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaa10:
        if (event->allJets().size() >= 10) {
            value = event->allJets()[9].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phia1:
        if (!event->allJets().empty()) {
            value = event->allJets()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phia2:
        if (event->allJets().size() >= 2) {
            value = event->allJets()[1].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phia3:
        if (event->allJets().size() >= 3) {
            value = event->allJets()[2].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phia4:
        if (event->allJets().size() >= 4) {
            value = event->allJets()[3].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phia5:
        if (event->allJets().size() >= 5) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            value = event->allJets()[4].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phia6:
        if (event->allJets().size() >= 6) {   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            value = event->allJets()[5].Phi(); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phia7:
        if (event->allJets().size() >= 7) {
            value = event->allJets()[6].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phia8:
        if (event->allJets().size() >= 8) {
            value = event->allJets()[7].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phia9:
        if (event->allJets().size() >= 9) {
            value = event->allJets()[8].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phia10:
        if (event->allJets().size() >= 10) {
            value = event->allJets()[9].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ea1:
        if (!event->allJets().empty()) {
            value = event->allJets()[0].E();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ea2:
        if (event->allJets().size() >= 2) {
            value = event->allJets()[1].E();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ea3:
        if (event->allJets().size() >= 3) {
            value = event->allJets()[2].E();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ea4:
        if (event->allJets().size() >= 4) {
            value = event->allJets()[3].E();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ea5:
        if (event->allJets().size() >= 5) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            value = event->allJets()[4].E();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ea6:
        if (event->allJets().size() >= 6) {   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            value = event->allJets()[5].E(); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ea7:
        if (event->allJets().size() >= 7) {
            value = event->allJets()[6].E();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ea8:
        if (event->allJets().size() >= 8) {
            value = event->allJets()[7].E();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ea9:
        if (event->allJets().size() >= 9) {
            value = event->allJets()[8].E();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ea10:
        if (event->allJets().size() >= 10) {
            value = event->allJets()[9].E();
        } else {
            localValid = false;
        }
        break;

    case Quantity::Pthc1:
      if (event->higgsCjets().size() > 1){
	value = event->higgsCjets()[0].Pt();
      } else {
	localValid = false;
      }
      break;
    case Quantity::Pthc2:
      if (event->higgsCjets().size() > 1){
	value = event->higgsCjets()[1].Pt();
      } else {
	localValid = false;
      }
      break; 

    case Quantity::Etahc1:
      if (event->higgsCjets().size() > 1){
	value = event->higgsCjets()[0].Eta();
      } else {
	localValid = false;
      }
      break;
    case Quantity::Etahc2:
      if (event->higgsCjets().size() > 1){
	value = event->higgsCjets()[1].Eta();
      } else {
	localValid = false;
      }
      break; 

    case Quantity::Phihc1:
      if (event->higgsCjets().size() > 1){
	value = event->higgsCjets()[0].Phi();
      } else {
	localValid = false;
      }
      break;
    case Quantity::Phihc2:
      if (event->higgsCjets().size() > 1){
	value = event->higgsCjets()[1].Phi();
      } else {
	localValid = false;
      }
      break; 

    case Quantity::Ehc1:
      if (event->higgsCjets().size() > 1){
	value = event->higgsCjets()[0].E();
      } else {
	localValid = false;
      }
      break;
    case Quantity::Ehc2:
      if (event->higgsCjets().size() > 1){
	value = event->higgsCjets()[1].E();
      } else {
	localValid = false;
      }
      break; 

	
    case Quantity::Ptj1:
        if (!event->lightJets().empty()) {
            value = event->lightJets()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptj2:
        if (event->lightJets().size() >= 2) {
            value = event->lightJets()[1].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptj3:
        if (event->lightJets().size() >= 3) {
            value = event->lightJets()[2].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptj4:
        if (event->lightJets().size() >= 4) {
            value = event->lightJets()[3].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptb1:
        if (!event->bJets().empty()) {
            value = event->bJets()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Pt2b:
        if (event->bJets().size() >= 2) {
            const LorentzChargeVector v = event->bJets()[0] + event->bJets()[1];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptb2:
        if (event->bJets().size() >= 2) {
            value = event->bJets()[1].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptb1b2Asymmetry:
        if (event->bJets().size() >= 2) {
            value = (event->bJets()[0].Pt() - event->bJets()[1].Pt()) / (event->bJets()[0].Pt() + event->bJets()[1].Pt());
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptb1b2Fraction:
        if (event->bJets().size() >= 2) {
            value = (event->bJets()[0].Pt() + event->bJets()[1].Pt()) / calculateHt({}, event->allJets());
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtOWj1:
        if (!getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW()).empty()) {
            value = getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW())[0].Pt();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::PtOWj2:
        if (getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW()).size() >= 2) {
            value = getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW())[1].Pt();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::Ptbjj:
        if (!event->bJets().empty() && event->lightJets().size() >= 2) {
            double pt{};
            for (size_t i{}; i < event->bJets().size(); i++) {
                for (size_t j{}; j < event->lightJets().size() - 1; j++) {
                    for (size_t k{j + 1}; k < event->lightJets().size(); k++) {
                        const LorentzChargeVector v = event->bJets()[i] + event->lightJets()[j] + event->lightJets()[k];
                        pt = std::max(v.Pt(), pt);
                    }
                }
            }
            value = pt;
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtblSelected:
        if (!event->leptonicTops().empty()) {
            value = event->leptonicTops()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtbWhadSelected:
        if (!event->hadronicTops().empty()) {
            value = event->hadronicTops()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtWhadbbl:
        if (!event->hadronicW().empty() && event->bJets().size() >= 2 && !event->leptons().empty()) {
            const LorentzChargeVector v = event->hadronicW()[0] + event->bJets()[0] + event->bJets()[1] + event->leptons()[0];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtWhad:
    case Quantity::PtWhadForParticle:
        if (!event->hadronicW().empty()) {
            value = event->hadronicW()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtWhadForParticleOneJet:
        if (!event->hadronicW().empty() && event->hadronicW().size() <= 2) {
            value = event->hadronicW()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtWhadForParticleTwoJet:
        if (event->hadronicW().size() > 2) {
            value = event->hadronicW()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtWlep:
    case Quantity::PtWlepForParticle:
        if (!event->leptonicW().empty()) {
            value = event->leptonicW()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtWj1:
        if (event->hadronicW().size() >= 2) {
            value = event->hadronicW()[1].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtWj2:
        if (event->hadronicW().size() >= 3) {
            value = event->hadronicW()[2].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PtTop:
        if (!event->hadronicTops().empty()) {
            value = event->hadronicTops()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Ptph1:
        if (!event->photons().empty()) {
            value = event->photons()[0].Pt();
        } else {
            value = 0;
        }
        break;
    case Quantity::Eta2l:
        if (event->leptons().size() >= 2) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Eta3l:
        if (event->leptons().size() >= 3) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Eta4l:
        if (event->leptons().size() >= 4) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2] + event->leptons()[3];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etal1:
        if (!event->leptons().empty()) {
            value = event->leptons()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etal2:
        if (event->leptons().size() >= 2) {
            value = event->leptons()[1].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etal3:
        if (event->leptons().size() >= 3) {
            value = event->leptons()[2].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etal4:
        if (event->leptons().size() >= 4) {
            value = event->leptons()[3].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Eta2j:
        if (event->lightJets().size() >= 2) {
            const LorentzChargeVector v = event->lightJets()[0] + event->lightJets()[1];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaj1:
        if (!event->lightJets().empty()) {
            value = event->lightJets()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaj2:
        if (event->lightJets().size() >= 2) {
            value = event->lightJets()[1].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaj3:
        if (event->lightJets().size() >= 3) {
            value = event->lightJets()[2].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaj4:
        if (event->lightJets().size() >= 4) {
            value = event->lightJets()[3].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etab1:
        if (!event->bJets().empty()) {
            value = event->bJets()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Eta2b:
        if (event->bJets().size() >= 2) {
            const LorentzChargeVector v = event->bJets()[0] + event->bJets()[1];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etab2:
        if (event->bJets().size() >= 2) {
            value = event->bJets()[1].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::EtaOWj1:
        if (!getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW()).empty()) {
            value = getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW())[0].Eta();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::EtaOWj2:
        if (getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW()).size() >= 2) {
            value = getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW())[1].Eta();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::EtablSelected:
        if (!event->leptonicTops().empty()) {
            value = event->leptonicTops()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::EtabWhadSelected:
        if (!event->hadronicTops().empty()) {
            value = event->hadronicTops()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::EtaWhadbbl:
        if (!event->hadronicW().empty() && event->bJets().size() >= 2 && !event->leptons().empty()) {
            const LorentzChargeVector v = event->hadronicW()[0] + event->bJets()[0] + event->bJets()[1] + event->leptons()[0];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::EtaWhad:
    case Quantity::EtaWhadForParticle:
        if (!event->hadronicW().empty()) {
            value = event->hadronicW()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::EtaWhadForParticleOneJet:
        if (!event->hadronicW().empty() && event->hadronicW().size() <= 2) {
            value = event->hadronicW()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::EtaWhadForParticleTwoJet:
        if (event->hadronicW().size() > 2) {
            value = event->hadronicW()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::EtaWlep:
    case Quantity::EtaWlepForParticle:
        if (!event->leptonicW().empty()) {
            value = event->leptonicW()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::EtaWj1:
        if (event->hadronicW().size() >= 2) {
            value = event->hadronicW()[1].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::EtaWj2:
        if (event->hadronicW().size() >= 3) {
            value = event->hadronicW()[2].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::EtaTop:
        if (!event->hadronicTops().empty()) {
            value = event->hadronicTops()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Etaph1:
        if (!event->photons().empty()) {
            value = event->photons()[0].Eta();
        } else {
            value = 0;
        }
        break;
    case Quantity::Rapiditybl:
        if (!event->leptonicTops().empty()) {
            value = event->leptonicTops()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::RapiditybWhad:
        if (!event->hadronicTops().empty()) {
            value = event->hadronicTops()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::RapidityWhadbbl:
        if (!event->hadronicW().empty() && event->bJets().size() >= 2 && !event->leptons().empty()) {
            const LorentzChargeVector v = event->hadronicW()[0] + event->bJets()[0] + event->bJets()[1] + event->leptons()[0];
            value = v.Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::RapidityWhad:
    case Quantity::RapidityWhadForParticle:
        if (!event->hadronicW().empty()) {
            value = event->hadronicW()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::RapidityWhadForParticleOneJet:
        if (!event->hadronicW().empty() && event->hadronicW().size() <= 2) {
            value = event->hadronicW()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::RapidityWhadForParticleTwoJet:
        if (event->hadronicW().size() > 2) {
            value = event->hadronicW()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::RapidityWlep:
    case Quantity::RapidityWlepForParticle:
        if (!event->leptonicW().empty()) {
            value = event->leptonicW()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phi2l:
        if (event->leptons().size() >= 2) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1];
            value = v.Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phi3l:
        if (event->leptons().size() >= 3) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2];
            value = v.Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phi4l:
        if (event->leptons().size() >= 4) {
            const LorentzChargeVector v = event->leptons()[0] + event->leptons()[1] + event->leptons()[2] + event->leptons()[3];
            value = v.Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phil1:
        if (!event->leptons().empty()) {
            value = event->leptons()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phil2:
        if (event->leptons().size() >= 2) {
            value = event->leptons()[1].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phil3:
        if (event->leptons().size() >= 3) {
            value = event->leptons()[2].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phil4:
        if (event->leptons().size() >= 4) {
            value = event->leptons()[3].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phi2j:
        if (event->lightJets().size() >= 2) {
            const LorentzChargeVector v = event->lightJets()[0] + event->lightJets()[1];
            value = v.Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phij1:
        if (!event->lightJets().empty()) {
            value = event->lightJets()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phij2:
        if (event->lightJets().size() >= 2) {
            value = event->lightJets()[1].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phij3:
        if (event->lightJets().size() >= 3) {
            value = event->lightJets()[2].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phij4:
        if (event->lightJets().size() >= 4) {
            value = event->lightJets()[3].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phib1:
        if (!event->bJets().empty()) {
            value = event->bJets()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phi2b:
        if (event->bJets().size() >= 2) {
            const LorentzChargeVector v = event->bJets()[0] + event->bJets()[1];
            value = v.Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phib2:
        if (event->bJets().size() >= 2) {
            value = event->bJets()[1].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PhiOWj1:
        if (!getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW()).empty()) {
            value = getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW())[0].Phi();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::PhiOWj2:
        if (getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW()).size() >= 2) {
            value = getJetsOutsideWbWb(event->bJets(), event->lightJets(), event->hadronicW())[1].Phi();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::PhiWhad:
    case Quantity::PhiWhadForParticle:
        if (!event->hadronicW().empty()) {
            value = event->hadronicW()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PhiWlep:
    case Quantity::PhiWlepForParticle:
        if (!event->leptonicW().empty()) {
            value = event->leptonicW()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PhiWj1:
        if (event->hadronicW().size() >= 2) {
            value = event->hadronicW()[1].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PhiWj2:
        if (event->hadronicW().size() >= 3) {
            value = event->hadronicW()[2].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::PhiTop:
        if (!event->hadronicTops().empty()) {
            value = event->hadronicTops()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::Phiph1:
        if (!event->photons().empty()) {
            value = event->photons()[0].Phi();
        } else {
            value = 0;
        }
        break;
    case Quantity::DeltaEta2l12:
        if (event->leptons().size() >= 2) {
            value = std::abs(event->leptons()[0].Eta() - event->leptons()[1].Eta());
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaEta2l13:
        if (event->leptons().size() >= 3) {
            value = std::abs(event->leptons()[0].Eta() - event->leptons()[2].Eta());
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaEta2l23:
        if (event->leptons().size() >= 3) {
            value = std::abs(event->leptons()[1].Eta() - event->leptons()[2].Eta());
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhi2l12:
        if (event->leptons().size() >= 2) {
            value = std::abs(DeltaPhi(event->leptons()[0], event->leptons()[1]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhi2l13:
        if (event->leptons().size() >= 3) {
            value = std::abs(DeltaPhi(event->leptons()[0], event->leptons()[2]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhi2l23:
        if (event->leptons().size() >= 3) {
            value = std::abs(DeltaPhi(event->leptons()[1], event->leptons()[2]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaEta2j:
        if (event->lightJets().size() >= 2) {
            value = std::abs(event->lightJets()[0].Eta() - event->lightJets()[1].Eta());
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhi2j:
        if (event->lightJets().size() >= 2) {
            value = std::abs(DeltaPhi(event->lightJets()[0], event->lightJets()[1]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhij1l1:
        if (!event->lightJets().empty() && !event->leptons().empty()) {
            value = std::abs(DeltaPhi(event->lightJets()[0], event->leptons()[0]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2l12:
        if (event->leptons().size() >= 2) {
            value = std::abs(DeltaR(event->leptons()[0], event->leptons()[1]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2l13:
        if (event->leptons().size() >= 3) {
            value = std::abs(DeltaR(event->leptons()[0], event->leptons()[2]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2l23:
        if (event->leptons().size() >= 3) {
            value = std::abs(DeltaR(event->leptons()[1], event->leptons()[2]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2j:
        if (event->lightJets().size() >= 2) {
            value = std::abs(DeltaR(event->lightJets()[0], event->lightJets()[1]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2jCl:
        if (event->lightJets().size() >= 2 && event->leptons().size() >= 2) {
            const LorentzChargeVector v = event->lightJets()[0] + event->lightJets()[1];
            value = std::min(std::abs(DeltaR(v, event->leptons()[0])), std::abs(DeltaR(v, event->leptons()[1])));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaRj1Cl:
        if (event->lightJets().size() >= 2 && event->leptons().size() >= 2) {
            value = std::min(std::abs(DeltaR(event->lightJets()[0], event->leptons()[0])), std::abs(DeltaR(event->lightJets()[0], event->leptons()[1])));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaRj2Cl:
        if (event->lightJets().size() >= 2 && event->leptons().size() >= 2) {
            value = std::min(std::abs(DeltaR(event->lightJets()[1], event->leptons()[0])), std::abs(DeltaR(event->lightJets()[1], event->leptons()[1])));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2jW:
        if (event->hadronicW().size() >= 2) {
            value = std::abs(DeltaR(event->hadronicW()[1], event->hadronicW()[2]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2jTop:
        if (event->hadronicTops().size() >= 2) {
            value = std::abs(DeltaR(event->hadronicTops()[1], event->hadronicTops()[2]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2b:
        if (event->bJets().size() >= 2) {
            value = std::abs(DeltaR(event->bJets()[0], event->bJets()[1]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaR2bl1:
        if (event->bJets().size() >= 2 && !event->leptons().empty()) {
            value = std::abs(DeltaR(event->bJets()[0] + event->bJets()[1], event->leptons()[0]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaRb1l1:
        if (!event->bJets().empty() && !event->leptons().empty()) {
            value = std::abs(DeltaR(event->bJets()[0], event->leptons()[0]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaRb2l1:
        if (event->bJets().size() >= 2 && !event->leptons().empty()) {
            value = std::abs(DeltaR(event->bJets()[1], event->leptons()[0]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaRblC:
        if (!event->bJets().empty() && !event->leptons().empty()) {
            value = DBL_MAX;
            for (const LorentzChargeVector &l : event->leptons()) {
                for (const LorentzChargeVector &b : event->bJets()) {
                    const double dR = std::abs(DeltaR(b, l));
                    value = std::min(dR, value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaRbjj:
        if (!event->bJets().empty() && event->lightJets().size() >= 2) {
            size_t indexB{};
            size_t indexJ1{};
            size_t indexJ2{1};
            double pt{};
            for (size_t i{}; i < event->bJets().size(); i++) {
                for (size_t j{}; j < event->lightJets().size() - 1; j++) {
                    for (size_t k{j + 1}; k < event->lightJets().size(); k++) {
                        const LorentzChargeVector v = event->bJets()[i] + event->lightJets()[j] + event->lightJets()[k];
                        if (v.Pt() > pt) {
                            pt = v.Pt();
                            indexB = i;
                            indexJ1 = j;
                            indexJ2 = k;
                        }
                    }
                }
            }
            value = (std::abs(DeltaR(event->bJets()[indexB], event->lightJets()[indexJ1]))
                     + std::abs(DeltaR(event->bJets()[indexB], event->lightJets()[indexJ2]))
                     + std::abs(DeltaR(event->lightJets()[indexJ1], event->lightJets()[indexJ2])))
                    / 3;
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaRblSelected:
        if (!event->leptonicTops().empty()) {
            const LorentzChargeVector leading_lepton = event->leptonicTops()[1];
            const LorentzChargeVector selected_bjet = event->leptonicTops()[2];

            const double bl_dR = std::abs(DeltaR(leading_lepton, selected_bjet));
            value = bl_dR;
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaRbWhadSelected:
        if (!event->hadronicTops().empty()) {
            const LorentzChargeVector hadronic_W = event->hadronicTops()[1];
            const LorentzChargeVector selected_bjet = event->hadronicTops()[2];

            const double bWhad_dR = std::abs(DeltaR(hadronic_W, selected_bjet));
            value = bWhad_dR;
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMET2l:
        if (event->leptons().size() >= 2) {
            value = std::abs(DeltaPhi(*event->MET(), event->leptons()[0] + event->leptons()[1]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMET3l:
        if (event->leptons().size() >= 3) {
            value = std::abs(DeltaPhi(*event->MET(), event->leptons()[0] + event->leptons()[1] + event->leptons()[2]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMET4l:
        if (event->leptons().size() >= 4) {
            value = std::abs(DeltaPhi(*event->MET(), event->leptons()[0] + event->leptons()[1] + event->leptons()[2] + event->leptons()[3]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMETl1:
        if (!event->leptons().empty()) {
            value = std::abs(DeltaPhi(*event->MET(), event->leptons()[0]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMETl2:
        if (event->leptons().size() >= 2) {
            value = std::abs(DeltaPhi(*event->MET(), event->leptons()[1]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMETl3:
        if (event->leptons().size() >= 3) {
            value = std::abs(DeltaPhi(*event->MET(), event->leptons()[2]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMETl4:
        if (event->leptons().size() >= 4) {
            value = std::abs(DeltaPhi(*event->MET(), event->leptons()[3]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMETCl:
        if (event->leptons().size() >= 2) {
            value = std::min(std::abs(DeltaPhi(*event->MET(), event->leptons()[0])), std::abs(DeltaPhi(*event->MET(), event->leptons()[1])));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMET2j:
        if (event->lightJets().size() >= 2) {
            const LorentzChargeVector v = event->lightJets()[0] + event->lightJets()[1];
            value = std::abs(DeltaPhi(*event->MET(), v));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMETa1:
        if (!event->allJets().empty()) {
            value = std::abs(DeltaPhi(*event->MET(), event->allJets()[0]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMETa2:
        if (event->allJets().size() >= 2) {
            value = std::abs(DeltaPhi(*event->MET(), event->allJets()[1]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMETa3:
        if (event->allJets().size() >= 3) {
            value = std::abs(DeltaPhi(*event->MET(), event->allJets()[2]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::DeltaPhiMETa4:
        if (event->allJets().size() >= 4) {
            value = std::abs(DeltaPhi(*event->MET(), event->allJets()[3]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtWhad:
        if (!event->truthHadronicWs().empty()) {
            value = event->truthHadronicWs()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtParticleWhad:
        if (!event->truthHadronicParticleW().empty()) {
            value = event->truthHadronicParticleW()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtParticleWhadOneJet:
        if (!event->truthHadronicParticleW().empty() && event->truthHadronicParticleW().size() <= 2) {
            value = event->truthHadronicParticleW()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtParticleWhadTwoJet:
        if (event->truthHadronicParticleW().size() > 2) {
            value = event->truthHadronicParticleW()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtWlep:
        if (!event->truthLeptonicWs().empty()) {
            value = event->truthLeptonicWs()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtParticleWlep:
        if (!event->truthLeptonicParticleW().empty()) {
            value = event->truthLeptonicParticleW()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPt2l:
        if (event->truthLeptons().size() >= 2) {
            const LorentzChargeVector v = event->truthLeptons()[0] + event->truthLeptons()[1];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPt3l:
        if (event->truthLeptons().size() >= 3) {
            const LorentzChargeVector v = event->truthLeptons()[0] + event->truthLeptons()[1] + event->truthLeptons()[2];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPt4l:
        if (event->truthLeptons().size() >= 4) {
            const LorentzChargeVector v = event->truthLeptons()[0] + event->truthLeptons()[1] + event->truthLeptons()[2] + event->truthLeptons()[3];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtl1:
        if (!event->truthLeptons().empty()) {
            value = event->truthLeptons()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtl2:
        if (event->truthLeptons().size() >= 2) {
            value = event->truthLeptons()[1].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtl3:
        if (event->truthLeptons().size() >= 3) {
            value = event->truthLeptons()[2].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtl4:
        if (event->truthLeptons().size() >= 4) {
            value = event->truthLeptons()[3].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPt2j:
        if (event->truthLightJets().size() >= 2) {
            const LorentzChargeVector v = event->truthLightJets()[0] + event->truthLightJets()[1];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPta1:
        if (!event->truthAllJets().empty()) {
            value = event->truthAllJets()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPta2:
        if (event->truthAllJets().size() >= 2) {
            value = event->truthAllJets()[1].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPta3:
        if (event->truthAllJets().size() >= 3) {
            value = event->truthAllJets()[2].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPta4:
        if (event->truthAllJets().size() >= 4) {
            value = event->truthAllJets()[3].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPta5:
        if (event->truthAllJets().size() >= 5) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            value = event->truthAllJets()[4].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPta6:
        if (event->truthAllJets().size() >= 6) {   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            value = event->truthAllJets()[5].Pt(); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtj1:
        if (!event->truthLightJets().empty()) {
            value = event->truthLightJets()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtj2:
        if (event->truthLightJets().size() >= 2) {
            value = event->truthLightJets()[1].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtj3:
        if (event->truthLightJets().size() >= 3) {
            value = event->truthLightJets()[2].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtj4:
        if (event->truthLightJets().size() >= 4) {
            value = event->truthLightJets()[3].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtb1:
        if (!event->truthBJets().empty()) {
            value = event->truthBJets()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPt2b:
        if (event->truthBJets().size() >= 2) {
            const LorentzChargeVector v = event->truthBJets()[0] + event->truthBJets()[1];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtb2:
        if (event->truthBJets().size() >= 2) {
            value = event->truthBJets()[1].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtb1b2Asymmetry:
        if (event->truthBJets().size() >= 2) {
            value = (event->truthBJets()[0].Pt() - event->truthBJets()[1].Pt()) / (event->truthBJets()[0].Pt() + event->truthBJets()[1].Pt());
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtb1b2Fraction:
        if (event->truthBJets().size() >= 2) {
            value = (event->truthBJets()[0].Pt() + event->truthBJets()[1].Pt()) / calculateHt({}, event->truthAllJets());
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtOWj1:
        if (!getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW()).empty()) {
            value = getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW())[0].Pt();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::TruthPtOWj2:
        if (getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW()).size() >= 2) {
            value = getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW())[1].Pt();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::TruthPtParticleblSelected:
        if (!event->truthLeptonicTops().empty()) {
            value = event->truthLeptonicTops()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtParticlebWhadSelected:
        if (!event->truthHadronicTops().empty()) {
            value = event->truthHadronicTops()[0].Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPtParticleWhadbbl:
        if (!event->truthHadronicParticleW().empty() && event->truthBJets().size() >= 2 && !event->truthLeptons().empty()) {
            const LorentzChargeVector v = event->truthHadronicParticleW()[0] + event->truthBJets()[0] + event->truthBJets()[1] + event->truthLeptons()[0];
            value = v.Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaWhad:
        if (!event->truthHadronicWs().empty()) {
            value = event->truthHadronicWs()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaParticleWhad:
        if (!event->truthHadronicParticleW().empty()) {
            value = event->truthHadronicParticleW()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaParticleWhadOneJet:
        if (!event->truthHadronicParticleW().empty() && event->truthHadronicParticleW().size() <= 2) {
            value = event->truthHadronicParticleW()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaParticleWhadTwoJet:
        if (event->truthHadronicParticleW().size() > 2) {
            value = event->truthHadronicParticleW()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaWlep:
        if (!event->truthLeptonicWs().empty()) {
            value = event->truthLeptonicWs()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaParticleWlep:
        if (!event->truthLeptonicParticleW().empty()) {
            value = event->truthLeptonicParticleW()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEta2l:
        if (event->truthLeptons().size() >= 2) {
            const LorentzChargeVector v = event->truthLeptons()[0] + event->truthLeptons()[1];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEta3l:
        if (event->truthLeptons().size() >= 3) {
            const LorentzChargeVector v = event->truthLeptons()[0] + event->truthLeptons()[1] + event->truthLeptons()[2];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEta4l:
        if (event->truthLeptons().size() >= 4) {
            const LorentzChargeVector v = event->truthLeptons()[0] + event->truthLeptons()[1] + event->truthLeptons()[2] + event->truthLeptons()[3];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtal1:
        if (!event->truthLeptons().empty()) {
            value = event->truthLeptons()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtal2:
        if (event->truthLeptons().size() >= 2) {
            value = event->truthLeptons()[1].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtal3:
        if (event->truthLeptons().size() >= 3) {
            value = event->truthLeptons()[2].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtal4:
        if (event->truthLeptons().size() >= 4) {
            value = event->truthLeptons()[3].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEta2j:
        if (event->truthLightJets().size() >= 2) {
            const LorentzChargeVector v = event->truthLightJets()[0] + event->truthLightJets()[1];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaj1:
        if (!event->truthLightJets().empty()) {
            value = event->truthLightJets()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaj2:
        if (event->truthLightJets().size() >= 2) {
            value = event->truthLightJets()[1].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaj3:
        if (event->truthLightJets().size() >= 3) {
            value = event->truthLightJets()[2].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaj4:
        if (event->truthLightJets().size() >= 4) {
            value = event->truthLightJets()[3].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtab1:
        if (!event->truthBJets().empty()) {
            value = event->truthBJets()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEta2b:
        if (event->truthBJets().size() >= 2) {
            const LorentzChargeVector v = event->truthBJets()[0] + event->truthBJets()[1];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtab2:
        if (event->truthBJets().size() >= 2) {
            value = event->truthBJets()[1].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaOWj1:
        if (!getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW()).empty()) {
            value = getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW())[0].Eta();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::TruthEtaOWj2:
        if (getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW()).size() >= 2) {
            value = getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW())[1].Eta();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::TruthEtaParticleblSelected:
        if (!event->truthLeptonicTops().empty()) {
            value = event->truthLeptonicTops()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaParticlebWhadSelected:
        if (!event->truthHadronicTops().empty()) {
            value = event->truthHadronicTops()[0].Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthEtaParticleWhadbbl:
        if (!event->truthHadronicParticleW().empty() && event->truthBJets().size() >= 2 && !event->truthLeptons().empty()) {
            const LorentzChargeVector v = event->truthHadronicParticleW()[0] + event->truthBJets()[0] + event->truthBJets()[1] + event->truthLeptons()[0];
            value = v.Eta();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthRapidityWhad:
        if (!event->truthHadronicWs().empty()) {
            value = event->truthHadronicWs()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthRapidityParticleWhad:
        if (!event->truthHadronicParticleW().empty()) {
            value = event->truthHadronicParticleW()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthRapidityParticleWhadOneJet:
        if (!event->truthHadronicParticleW().empty() && event->truthHadronicParticleW().size() <= 2) {
            value = event->truthHadronicParticleW()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthRapidityParticleWhadTwoJet:
        if (event->truthHadronicParticleW().size() > 2) {
            value = event->truthHadronicParticleW()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthRapidityWlep:
        if (!event->truthLeptonicWs().empty()) {
            value = event->truthLeptonicWs()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthRapidityParticleWlep:
        if (!event->truthLeptonicParticleW().empty()) {
            value = event->truthLeptonicParticleW()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthRapidityParticlebl:
        if (!event->truthLeptonicTops().empty()) {
            value = event->truthLeptonicTops()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthRapidityParticlebWhad:
        if (!event->truthHadronicTops().empty()) {
            value = event->truthHadronicTops()[0].Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthRapidityParticleWhadbbl:
        if (!event->truthHadronicParticleW().empty() && event->truthBJets().size() >= 2 && !event->truthLeptons().empty()) {
            const LorentzChargeVector v = event->truthHadronicParticleW()[0] + event->truthBJets()[0] + event->truthBJets()[1] + event->truthLeptons()[0];
            value = v.Rapidity();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhiWhad:
        if (!event->truthHadronicWs().empty()) {
            value = event->truthHadronicWs()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhiParticleWhad:
        if (!event->truthHadronicParticleW().empty()) {
            value = event->truthHadronicParticleW()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhiWlep:
        if (!event->truthLeptonicWs().empty()) {
            value = event->truthLeptonicWs()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhiParticleWlep:
        if (!event->truthLeptonicParticleW().empty()) {
            value = event->truthLeptonicParticleW()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhi2l:
        if (event->truthLeptons().size() >= 2) {
            const LorentzChargeVector v = event->truthLeptons()[0] + event->truthLeptons()[1];
            value = v.Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhi3l:
        if (event->truthLeptons().size() >= 3) {
            const LorentzChargeVector v = event->truthLeptons()[0] + event->truthLeptons()[1] + event->truthLeptons()[2];
            value = v.Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhi4l:
        if (event->truthLeptons().size() >= 4) {
            const LorentzChargeVector v = event->truthLeptons()[0] + event->truthLeptons()[1] + event->truthLeptons()[2] + event->truthLeptons()[3];
            value = v.Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhil1:
        if (!event->truthLeptons().empty()) {
            value = event->truthLeptons()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhil2:
        if (event->truthLeptons().size() >= 2) {
            value = event->truthLeptons()[1].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhil3:
        if (event->truthLeptons().size() >= 3) {
            value = event->truthLeptons()[2].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhil4:
        if (event->truthLeptons().size() >= 4) {
            value = event->truthLeptons()[3].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhi2j:
        if (event->truthLightJets().size() >= 2) {
            const LorentzChargeVector v = event->truthLightJets()[0] + event->truthLightJets()[1];
            value = v.Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhij1:
        if (!event->truthLightJets().empty()) {
            value = event->truthLightJets()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhij2:
        if (event->truthLightJets().size() >= 2) {
            value = event->truthLightJets()[1].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhij3:
        if (event->truthLightJets().size() >= 3) {
            value = event->truthLightJets()[2].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhij4:
        if (event->truthLightJets().size() >= 4) {
            value = event->truthLightJets()[3].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhib1:
        if (!event->truthBJets().empty()) {
            value = event->truthBJets()[0].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhi2b:
        if (event->truthBJets().size() >= 2) {
            const LorentzChargeVector v = event->truthBJets()[0] + event->truthBJets()[1];
            value = v.Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhib2:
        if (event->truthBJets().size() >= 2) {
            value = event->truthBJets()[1].Phi();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthPhiOWj1:
        if (!getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW()).empty()) {
            value = getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW())[0].Phi();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::TruthPhiOWj2:
        if (getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW()).size() >= 2) {
            value = getJetsOutsideWbWb(event->truthBJets(), event->truthLightJets(), event->truthHadronicParticleW())[1].Phi();
        } else {
            value = DBL_MAX;
        }
        break;
    case Quantity::TruthMET:
        if (event->truthMET() != nullptr) {
            value = event->truthMET()->Pt();
        } else {
            value = 0;
        }
        break;
    case Quantity::TruthMETPhi:
        if (event->truthMET() != nullptr) {
            value = event->truthMET()->Phi();
        } else {
            value = 0;
        }
        break;
    case Quantity::TruthMass2b:
        if (event->truthBJets().size() >= 2) {
            const LorentzChargeVector v = event->truthBJets()[0] + event->truthBJets()[1];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassb1l1:
        if (!event->truthLeptons().empty() && !event->truthBJets().empty()) {
            const LorentzChargeVector v = event->truthLeptons()[0] + event->truthBJets()[0];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassb2l1:
        if (!event->truthLeptons().empty() && event->truthBJets().size() >= 2) {
            const LorentzChargeVector v = event->truthLeptons()[0] + event->truthBJets()[1];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassalMax:
        if (!event->truthLeptons().empty() && !event->truthAllJets().empty()) {
            value = DBL_MIN;
            for (const LorentzChargeVector &l : event->truthLeptons()) {
                for (const LorentzChargeVector &j : event->truthAllJets()) {
                    const LorentzChargeVector v = l + j;
                    value = std::max(v.M(), value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassalMin:
        if (!event->truthLeptons().empty() && !event->truthAllJets().empty()) {
            value = DBL_MAX;
            for (const LorentzChargeVector &l : event->truthLeptons()) {
                for (const LorentzChargeVector &j : event->truthAllJets()) {
                    const LorentzChargeVector v = l + j;
                    value = std::min(v.M(), value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassblMax:
        if (!event->truthLeptons().empty() && !event->truthBJets().empty()) {
            value = DBL_MIN;
            for (const LorentzChargeVector &l : event->truthLeptons()) {
                for (const LorentzChargeVector &b : event->truthBJets()) {
                    const LorentzChargeVector v = l + b;
                    value = std::max(v.M(), value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassblMin:
        if (!event->truthLeptons().empty() && !event->truthBJets().empty()) {
            value = DBL_MAX;
            for (const LorentzChargeVector &l : event->truthLeptons()) {
                for (const LorentzChargeVector &b : event->truthBJets()) {
                    const LorentzChargeVector v = l + b;
                    value = std::min(v.M(), value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassblMinJetIndex:
        if (!event->truthLeptons().empty() && !event->truthBJets().empty()) {
            double massValue = DBL_MAX;
            value = 0;
            for (size_t i{}; i < event->truthLeptons().size(); i++) {
                for (size_t j{}; j < event->truthBJets().size(); j++) {
                    const LorentzChargeVector v = event->truthBJets()[j] + event->truthLeptons()[i];
                    if (v.M() < massValue) {
                        massValue = v.M();
                        value = static_cast<int>(j);
                    }
                }
            }
        } else if (event->truthBJets().empty()) {
            value = -1;
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassblMinJetIndexDR:
        if (!event->truthLeptons().empty() && !event->truthBJets().empty()) {
            double minDR = DBL_MAX;
            value = 0;
            if (event->truthBJets().size() == event->bJets().size()) {
                for (size_t k{}; k < event->truthBJets().size(); k++) {
                    for (size_t l{}; l < event->truthBJets().size(); l++) {
                        const double dR = std::abs(DeltaR(event->bJets()[l], event->truthBJets()[k]));
                        if (dR < minDR) {
                            minDR = dR;
                            value = static_cast<int>(k);
                        }
                    }
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassParticleblSelected:
        if (!event->truthLeptonicTops().empty()) {
            value = event->truthLeptonicTops()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassParticlebWhadSelected:
        if (!event->truthHadronicTops().empty()) {
            value = event->truthHadronicTops()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassParticleWhadbbl:
        if (!event->truthHadronicParticleW().empty() && event->truthBJets().size() >= 2 && !event->truthLeptons().empty()) {
            const LorentzChargeVector v = event->truthHadronicParticleW()[0] + event->truthBJets()[0] + event->truthBJets()[1] + event->truthLeptons()[0];
            value = v.M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMinimaxParticleWhadbbl:
        if (!event->truthHadronicParticleW().empty() && event->truthBJets().size() >= 2 && !event->truthLeptons().empty()) {
            const double whad_b_leading_M = (event->truthHadronicParticleW()[0] + event->truthBJets()[0]).M();
            const double whad_b_subleading_M = (event->truthHadronicParticleW()[0] + event->truthBJets()[1]).M();
            const double lepton_b_leading_M = (event->truthLeptons()[0] + event->truthBJets()[0]).M();
            const double lepton_b_subleading_M = (event->truthLeptons()[0] + event->truthBJets()[1]).M();

            const double max_1 = std::max(whad_b_leading_M, lepton_b_subleading_M);
            const double max_2 = std::max(whad_b_subleading_M, lepton_b_leading_M);
            value = std::min(max_1, max_2);
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassWhad:
        if (!event->truthHadronicWs().empty()) {
            value = event->truthHadronicWs()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassParticleWhad:
        if (!event->truthHadronicParticleW().empty()) {
            value = event->truthHadronicParticleW()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassParticleWhadOneJet:
        if (!event->truthHadronicParticleW().empty() && event->truthHadronicParticleW().size() <= 2) {
            value = event->truthHadronicParticleW()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassParticleWhadTwoJet:
        if (event->truthHadronicParticleW().size() > 2) {
            value = event->truthHadronicParticleW()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassWlep:
        if (!event->truthLeptonicWs().empty()) {
            value = event->truthLeptonicWs()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthMassParticleWlep:
        if (!event->truthLeptonicParticleW().empty()) {
            value = event->truthLeptonicParticleW()[0].M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthTransverseMass:
        if (!event->truthLeptons().empty() || !event->truthLightJets().empty()) {
            value = transverseVector(join(event->truthLeptons(), event->truthLightJets()), event->truthMET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthTransverseMassMET:
        if (!event->truthLeptons().empty() || !event->truthLightJets().empty()) {
            value = transverseVector(join(event->truthLeptons(), event->truthLightJets()), event->truthMET()).M() + event->truthMET()->Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthTransverseMassLep:
        if (!event->truthLeptons().empty()) {
            value = transverseVector(event->truthLeptons(), event->truthMET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthTransverseMassLepMET:
        if (!event->truthLeptons().empty()) {
            value = transverseVector(event->truthLeptons(), event->truthMET()).M() + event->truthMET()->Pt();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthTransverseMassb1l1:
        if (!event->truthBJets().empty() && !event->truthLeptons().empty()) {
            value = transverseVector({event->truthBJets()[0], event->truthLeptons()[0]}, event->truthMET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthTransverseMassb2l1:
        if (event->truthBJets().size() >= 2 && !event->truthLeptons().empty()) {
            value = transverseVector({event->truthBJets()[1], event->truthLeptons()[0]}, event->truthMET()).M();
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthTransverseMassblMax:
        if (!event->truthBJets().empty() && !event->truthLeptons().empty()) {
            value = DBL_MIN;
            for (const LorentzChargeVector &l : event->truthLeptons()) {
                for (const LorentzChargeVector &b : event->truthBJets()) {
                    const double mt = transverseVector({b, l}, event->truthMET()).M();
                    value = std::max(mt, value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthTransverseMassblMin:
        if (!event->truthBJets().empty() && !event->truthLeptons().empty()) {
            value = DBL_MAX;
            for (const LorentzChargeVector &l : event->truthLeptons()) {
                for (const LorentzChargeVector &b : event->truthBJets()) {
                    const double mt = transverseVector({b, l}, event->truthMET()).M();
                    value = std::min(mt, value);
                }
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthAMT2_2t:
        if (event->truthBJets().size() >= 2 && !event->truthLeptons().empty()) {
            const double mt2a = MT2::compute(event->truthBJets()[0] + event->truthLeptons()[0], event->truthBJets()[1], *event->truthMET(), 0., WBosonMass);
            const double mt2b = MT2::compute(event->truthBJets()[1] + event->truthLeptons()[0], event->truthBJets()[0], *event->truthMET(), 0., WBosonMass);
            value = std::min(mt2a, mt2b);
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthDeltaR2b:
        if (event->truthBJets().size() >= 2) {
            value = std::abs(DeltaR(event->truthBJets()[0], event->truthBJets()[1]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthDeltaR2bl1:
        if (event->truthBJets().size() >= 2 && !event->truthLeptons().empty()) {
            value = std::abs(DeltaR(event->truthBJets()[0] + event->truthBJets()[1], event->truthLeptons()[0]));
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthDeltaRParticleblSelected:
        if (!event->truthLeptonicTops().empty()) {
            const LorentzChargeVector leading_lepton = event->truthLeptonicTops()[1];
            const LorentzChargeVector selected_bjet = event->truthLeptonicTops()[2];

            const double bl_dR = std::abs(DeltaR(leading_lepton, selected_bjet));
            value = bl_dR;
        } else {
            localValid = false;
        }
        break;
    case Quantity::TruthDeltaRParticlebWhadSelected:
        if (!event->truthHadronicTops().empty()) {
            const LorentzChargeVector hadronic_W = event->truthHadronicTops()[1];
            const LorentzChargeVector selected_bjet = event->truthHadronicTops()[2];

            const double bWhad_dR = std::abs(DeltaR(hadronic_W, selected_bjet));
            value = bWhad_dR;
        } else {
            localValid = false;
        }
        break;
    case Quantity::NLeptons:
        value = static_cast<double>(event->leptons().size());
        break;
    case Quantity::NElectrons:
        value = static_cast<double>(event->electrons().size());
        break;
    case Quantity::NMuons:
        value = static_cast<double>(event->muons().size());
        break;
    case Quantity::NPhotons:
        value = static_cast<double>(event->photons().size());
        break;
    case Quantity::NJets:
        value = static_cast<double>(event->allJets().size());
        break;
    case Quantity::NLightJets:
        value = static_cast<double>(event->lightJets().size());
        break;
    case Quantity::NBJets:
        value = static_cast<double>(event->bJets().size());
        break;
    case Quantity::NCJets:
        value = static_cast<double>(event->cJets().size());
        break;
    case Quantity::NBCJets:
        value = static_cast<double>(event->bJets().size() + event->cJets().size());
        break;
    case Quantity::NJetsOutsideW:
        if (!event->allJets().empty()) {
            if (event->hadronicW().empty()) {
                value = static_cast<double>(event->allJets().size());
            } else {
                value = static_cast<double>(event->allJets().size() - (event->hadronicW().size() - 1));
            }
        } else {
            localValid = false;
        }
        break;
    case Quantity::NTopHad:
        value = event->hadronicTops().empty() ? 0 : 1;
        break;
    case Quantity::NTruthLeptons:
        value = static_cast<double>(event->truthLeptons().size());
        break;
    case Quantity::NTruthElectrons:
        value = static_cast<double>(event->truthElectrons().size());
        break;
    case Quantity::NTruthMuons:
        value = static_cast<double>(event->truthMuons().size());
        break;
    case Quantity::NTruthJets:
        value = static_cast<double>(event->truthLightJets().size() + event->truthBJets().size());
        break;
    case Quantity::NTruthLightJets:
        value = static_cast<double>(event->truthLightJets().size());
        break;
    case Quantity::NTruthBJets:
        value = static_cast<double>(event->truthBJets().size());
        break;
    case Quantity::WWClassification:
    case Quantity::JetFlavourClassification:
    case Quantity::BJetFlavourClassification:
    case Quantity::JetTruthClassification:
    case Quantity::BJetTruthClassification:
    case Quantity::LeptonClassification:
    case Quantity::ElectronClassification:
    case Quantity::MuonClassification:
    case Quantity::YieldSpecial:
    case Quantity::SysSpecial:
    case Quantity::PtResMuon:
    case Quantity::PtLep:
        localValid = false;
        break;
    // Handled in FillAlgorithm
    case Quantity::Run:
    case Quantity::Event:
    case Quantity::TruthWeight:
    case Quantity::MCEventWeight:
    case Quantity::MCChannelNumber:
    case Quantity::MCRun:
    case Quantity::MassH:
    case Quantity::Mass2lOS1:
    case Quantity::Mass2lOS2:
    case Quantity::Mass2lOS3:
    case Quantity::Mass2lOS4:
    case Quantity::Mass2lSS1:
    case Quantity::Mass2lSS2:
    case Quantity::Mass2lSS3:
    case Quantity::Mass2lSS4:
    case Quantity::MassAvgOS:
    case Quantity::MassAvgSS:
    case Quantity::Ht2lOS1:
    case Quantity::Ht2lOS2:
    case Quantity::Ht2lSS1:
    case Quantity::Ht2lSS2:
    case Quantity::Pt2lOS1:
    case Quantity::Pt2lOS2:
    case Quantity::Pt2lSS1:
    case Quantity::Pt2lSS2:
    case Quantity::PtH:
    case Quantity::PtHj1:
    case Quantity::PtHj2:
    case Quantity::DeltaR2lOS1:
    case Quantity::DeltaR2lOS2:
    case Quantity::DeltaR2lSS1:
    case Quantity::DeltaR2lSS2:
    case Quantity::DeltaR2jH:
    case Quantity::CharmQuantileHj1:
    case Quantity::CharmQuantileHj2:
    case Quantity::FlavourLabelj1:
    case Quantity::FlavourLabelj2:
    case Quantity::FlavourLabelb1:
    case Quantity::FlavourLabelb2:
    case Quantity::FlavourLabelMassblMax:
    case Quantity::FlavourLabelMassblMin:
    case Quantity::FlavourLabelTruthMassblMin:
    case Quantity::FlavourLabelTransverseMassblMax:
    case Quantity::FlavourLabelTransverseMassblMin:
    case Quantity::TruthLabelj1:
    case Quantity::TruthLabelj2:
    case Quantity::TruthLabelb1:
    case Quantity::TruthLabelb2:
    case Quantity::TruthLabelWj1:
    case Quantity::TruthLabelWj2:
    case Quantity::TruthLabelMassblMax:
    case Quantity::TruthLabelMassblMin:
    case Quantity::TruthLabelTruthMassblMin:
    case Quantity::TruthLabelTransverseMassblMax:
    case Quantity::TruthLabelTransverseMassblMin:
    case Quantity::TruthWCandidate:
    case Quantity::METSig:
    case Quantity::METTermEl:
    case Quantity::METTermMu:
    case Quantity::METTermPh:
    case Quantity::METTermJet:
    case Quantity::METTermSoft:
    case Quantity::GenFiltHT:
    case Quantity::GenFiltMET:
    case Quantity::NWBosons:
    case Quantity::NZBosonsLep:
    case Quantity::NZBosonsHad:
    case Quantity::NHBosons:
    case Quantity::NWHBosons:
    case Quantity::NTruthBJetsHF:
    case Quantity::NTruthCJetsHF:
    case Quantity::Mu:
    
    case Quantity::Pba1:
    case Quantity::Pba2:
    case Quantity::Pba3:
    case Quantity::Pba4:
    case Quantity::Pba5:
    case Quantity::Pba6:
    case Quantity::Pba7:
    case Quantity::Pba8:
    case Quantity::Pba9:
    case Quantity::Pba10:
    case Quantity::Pca1:
    case Quantity::Pca2:
    case Quantity::Pca3:
    case Quantity::Pca4:
    case Quantity::Pca5:
    case Quantity::Pca6:
    case Quantity::Pca7:
    case Quantity::Pca8:
    case Quantity::Pca9:
    case Quantity::Pca10:
    case Quantity::Pua1:
    case Quantity::Pua2:
    case Quantity::Pua3:
    case Quantity::Pua4:
    case Quantity::Pua5:
    case Quantity::Pua6:
    case Quantity::Pua7:
    case Quantity::Pua8:
    case Quantity::Pua9:
    case Quantity::Pua10:
    case Quantity::Ptaua1:
    case Quantity::Ptaua2:
    case Quantity::Ptaua3:
    case Quantity::Ptaua4:
    case Quantity::Ptaua5:
    case Quantity::Ptaua6:
    case Quantity::Ptaua7:
    case Quantity::Ptaua8:
    case Quantity::Ptaua9:
    case Quantity::Ptaua10:
    case Quantity::TruthFlava1:
    case Quantity::TruthFlava2:
    case Quantity::TruthFlava3:
    case Quantity::TruthFlava4:
    case Quantity::TruthFlava5:
    case Quantity::TruthFlava6:
    case Quantity::TruthFlava7:
    case Quantity::TruthFlava8:
    case Quantity::TruthFlava9:
    case Quantity::TruthFlava10:
    // Not handled
    case Quantity::METTight:
    case Quantity::METLoose:
    case Quantity::METStrictlyLoose:
    case Quantity::PtTight:
    case Quantity::PtLoose:
    case Quantity::PtStrictlyLoose:
    case Quantity::EtaTight:
    case Quantity::EtaLoose:
    case Quantity::EtaStrictlyLoose:
    case Quantity::EtaCCTight:
    case Quantity::EtaCCLoose:
    case Quantity::EtaCCStrictlyLoose:
    case Quantity::MLScore:
    case Quantity::MLMass:
    case Quantity::SecondaryMLMass:
    case Quantity::FakeRateSpecial:
    case Quantity::FakeFactorSpecial:
    case Quantity::TruthIgnored:
    case Quantity::EventWeight:
        throw QuantityError(Quantity::name(quantity));
    case Quantity::Unknown:
        throw QuantityError("unknown");
    }

    if (valid != nullptr) {
        *valid &= localValid;
    }

    return value;
}

} // namespace TNAnalysis
