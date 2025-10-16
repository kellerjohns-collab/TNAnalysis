#include "tools/FakesManager.h"

#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "common/errors/Exceptions.h"
#include "common/errors/IOError.h"

#include <TFile.h>
#include <TH3.h>

#include <algorithm>
#include <cstdlib>
#include <map>
#include <memory>

namespace TNAnalysis
{

FakesManager::FakesManager(const std::unique_ptr<TFile> &file)
{
    _fakes_lowPt[Particle::Electron] = std::map<int, std::unique_ptr<TH3>>();
    _fakes_lowPt[Particle::Muon] = std::map<int, std::unique_ptr<TH3>>();

    // Electrons
    _fakes_lowPt[Particle::Electron][0] = std::unique_ptr<TH3>(file->Get<TH3>("e/lowPt_anyjet/FF"));
    _fakes_lowPt[Particle::Electron][1] = std::unique_ptr<TH3>(file->Get<TH3>("e/lowPt_anyjet/FF_1down"));
    _fakes_lowPt[Particle::Electron][2] = std::unique_ptr<TH3>(file->Get<TH3>("e/lowPt_anyjet/FF_1up"));

    _fakes_highPt[Particle::Electron][0] = std::unique_ptr<TH3>(file->Get<TH3>("e/highPt_anyjet/FF"));
    _fakes_highPt[Particle::Electron][1] = std::unique_ptr<TH3>(file->Get<TH3>("e/highPt_anyjet/FF_1down"));
    _fakes_highPt[Particle::Electron][2] = std::unique_ptr<TH3>(file->Get<TH3>("e/highPt_anyjet/FF_1up"));

    _fakes_lowPt_dijet[Particle::Electron][0] = std::unique_ptr<TH3>(file->Get<TH3>("e/lowPt_dijet/FF"));
    _fakes_lowPt_dijet[Particle::Electron][1] = std::unique_ptr<TH3>(file->Get<TH3>("e/lowPt_dijet/FF_1down"));
    _fakes_lowPt_dijet[Particle::Electron][2] = std::unique_ptr<TH3>(file->Get<TH3>("e/lowPt_dijet/FF_1up"));

    _fakes_highPt_dijet[Particle::Electron][0] = std::unique_ptr<TH3>(file->Get<TH3>("e/highPt_dijet/FF"));
    _fakes_highPt_dijet[Particle::Electron][1] = std::unique_ptr<TH3>(file->Get<TH3>("e/highPt_dijet/FF_1down"));
    _fakes_highPt_dijet[Particle::Electron][2] = std::unique_ptr<TH3>(file->Get<TH3>("e/highPt_dijet/FF_1up"));

    // Muons
    _fakes_lowPt[Particle::Muon][0] = std::unique_ptr<TH3>(file->Get<TH3>("m/lowPt_anyjet/FF"));
    _fakes_lowPt[Particle::Muon][1] = std::unique_ptr<TH3>(file->Get<TH3>("m/lowPt_anyjet/FF_1down"));
    _fakes_lowPt[Particle::Muon][2] = std::unique_ptr<TH3>(file->Get<TH3>("m/lowPt_anyjet/FF_1up"));

    _fakes_highPt[Particle::Muon][0] = std::unique_ptr<TH3>(file->Get<TH3>("m/highPt_anyjet/FF"));
    _fakes_highPt[Particle::Muon][1] = std::unique_ptr<TH3>(file->Get<TH3>("m/highPt_anyjet/FF_1down"));
    _fakes_highPt[Particle::Muon][2] = std::unique_ptr<TH3>(file->Get<TH3>("m/highPt_anyjet/FF_1up"));

    _fakes_lowPt_dijet[Particle::Muon][0] = std::unique_ptr<TH3>(file->Get<TH3>("m/lowPt_dijet/FF"));
    _fakes_lowPt_dijet[Particle::Muon][1] = std::unique_ptr<TH3>(file->Get<TH3>("m/lowPt_dijet/FF_1down"));
    _fakes_lowPt_dijet[Particle::Muon][2] = std::unique_ptr<TH3>(file->Get<TH3>("m/lowPt_dijet/FF_1up"));

    _fakes_highPt_dijet[Particle::Muon][0] = std::unique_ptr<TH3>(file->Get<TH3>("m/highPt_dijet/FF"));
    _fakes_highPt_dijet[Particle::Muon][1] = std::unique_ptr<TH3>(file->Get<TH3>("m/highPt_dijet/FF_1down"));
    _fakes_highPt_dijet[Particle::Muon][2] = std::unique_ptr<TH3>(file->Get<TH3>("m/highPt_dijet/FF_1up"));
}

void FakesManager::validate()
{
    if (_mode == FakeEstimation::Unknown) {
        throw RuntimeError("unknown", IOError::IncorrectFakeFactorsHistNames);
    }

    if (_mode == FakeEstimation::HighPt || _mode == FakeEstimation::HighPtElectrons || _mode == FakeEstimation::Hybrid) {
        for (int i = 0; i <= 2; i++) {
            if (_jetPreselection >= 2) {
                if (!_fakes_highPt_dijet.at(Particle::Electron).at(i)) {
                    throw RuntimeError("electron_highPt_dijet", IOError::IncorrectFakeFactorsHistNames);
                }
                _fakesThreshold = _fakes_highPt_dijet.at(Particle::Electron).at(i)->GetXaxis()->GetBinLowEdge(1);
            } else {
                if (!_fakes_highPt.at(Particle::Electron).at(i)) {
                    throw RuntimeError("electron_highPt_anyjet", IOError::IncorrectFakeFactorsHistNames);
                }
                _fakesThreshold = _fakes_highPt.at(Particle::Electron).at(i)->GetXaxis()->GetBinLowEdge(1);
            }
        }
    }

    if (_mode == FakeEstimation::LowPt || _mode == FakeEstimation::LowPtElectrons || _mode == FakeEstimation::Hybrid) {
        for (int i = 0; i <= 2; i++) {
            if (_jetPreselection >= 2) {
                if (!_fakes_lowPt_dijet.at(Particle::Electron).at(i)) {
                    throw RuntimeError("electron_lowPt_dijet", IOError::IncorrectFakeFactorsHistNames);
                }
            } else {
                if (!_fakes_lowPt.at(Particle::Electron).at(i)) {
                    throw RuntimeError("electron_lowPt_anyjet", IOError::IncorrectFakeFactorsHistNames);
                }
            }
        }
    }

    if (_mode == FakeEstimation::HighPt || _mode == FakeEstimation::HighPtMuons || _mode == FakeEstimation::Hybrid) {
        for (int i = 0; i <= 2; i++) {
            if (_jetPreselection >= 2) {
                if (!_fakes_highPt_dijet.at(Particle::Muon).at(i)) {
                    throw RuntimeError("muon_highPt_dijet", IOError::IncorrectFakeFactorsHistNames);
                }
                _fakesThreshold = _fakes_highPt_dijet.at(Particle::Muon).at(i)->GetXaxis()->GetBinLowEdge(1);
            } else {
                if (!_fakes_highPt.at(Particle::Muon).at(i)) {
                    throw RuntimeError("muon_highPt_anyjet", IOError::IncorrectFakeFactorsHistNames);
                }
                _fakesThreshold = _fakes_highPt.at(Particle::Muon).at(i)->GetXaxis()->GetBinLowEdge(1);
            }
        }
    }

    if (_mode == FakeEstimation::LowPt || _mode == FakeEstimation::LowPtMuons || _mode == FakeEstimation::Hybrid) {
        for (int i = 0; i <= 2; i++) {
            if (_jetPreselection >= 2) {
                if (!_fakes_lowPt_dijet.at(Particle::Muon).at(i)) {
                    throw RuntimeError("muon_lowPt_dijet", IOError::IncorrectFakeFactorsHistNames);
                }
            } else {
                if (!_fakes_lowPt.at(Particle::Muon).at(i)) {
                    throw RuntimeError("muon_lowPt_anyjet", IOError::IncorrectFakeFactorsHistNames);
                }
            }
        }
    }
}

double FakesManager::getWeight(Particle::Type lepton,
                               double pt,
                               double eta,
                               double met,
                               int variation) const
{
    if (_mode == FakeEstimation::Unknown) {
        throw RuntimeError("unknown", IOError::IncorrectFakeFactorsHistNames);
    }

    const std::map<Particle::Type, std::map<int, std::unique_ptr<TH3>>> *selected{};

    if (_mode == FakeEstimation::LowPt || _mode == FakeEstimation::LowPtElectrons || _mode == FakeEstimation::LowPtMuons) {
        if (_jetPreselection >= 2) {
            selected = &_fakes_lowPt_dijet;
        } else {
            selected = &_fakes_lowPt;
        }
    } else if (_mode == FakeEstimation::HighPt || _mode == FakeEstimation::HighPtElectrons || _mode == FakeEstimation::HighPtMuons) {
        if (_jetPreselection >= 2) {
            selected = &_fakes_highPt_dijet;
        } else {
            selected = &_fakes_highPt;
        }
    } else {
        if (_jetPreselection >= 2) {
            if (pt < _fakesThreshold) {
                selected = &_fakes_lowPt_dijet;
            } else {
                selected = &_fakes_highPt_dijet;
            }
        } else {
            if (pt < _fakesThreshold) {
                selected = &_fakes_lowPt;
            } else {
                selected = &_fakes_highPt;
            }
        }
    }

    const double maxPt = selected->at(lepton).at(variation)->GetXaxis()->GetBinCenter(selected->at(lepton).at(variation)->GetNbinsX());
    const double minMet = selected->at(lepton).at(variation)->GetZaxis()->GetBinCenter(1);
    const double maxMet = selected->at(lepton).at(variation)->GetZaxis()->GetBinCenter(selected->at(lepton).at(variation)->GetNbinsZ());
    const int bin = selected->at(lepton).at(variation)->FindBin(std::min(pt, maxPt), std::abs(eta), std::max(std::min(met, maxMet), minMet));

    return -selected->at(lepton).at(variation)->GetBinContent(bin);
}

void FakesManager::setEstimationMode(FakeEstimation::Mode mode,
                                     int jets)
{
    _mode = mode;
    _jetPreselection = jets;

    validate();
}

} // namespace TNAnalysis
