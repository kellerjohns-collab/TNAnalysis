#ifndef TN_FAKESMANAGER_
#define TN_FAKESMANAGER_

#include "common/enums/Config.h"
#include "common/enums/Particles.h"

#include <TFile.h>
#include <TGraph.h>
#include <TH3.h>

#include <map>
#include <memory>

namespace TNAnalysis
{

class FakesManager
{
public:
    explicit FakesManager(const std::unique_ptr<TFile> &file);

    void validate();
    [[nodiscard]] double getWeight(Particle::Type lepton,
                                   double pt,
                                   double eta,
                                   double met,
                                   int variation = 0) const;

    void setEstimationMode(FakeEstimation::Mode mode,
                           int jets);

private:
    std::map<Particle::Type, std::map<int, std::unique_ptr<TH3>>> _fakes_lowPt;
    std::map<Particle::Type, std::map<int, std::unique_ptr<TH3>>> _fakes_highPt;

    std::map<Particle::Type, std::map<int, std::unique_ptr<TH3>>> _fakes_lowPt_dijet;
    std::map<Particle::Type, std::map<int, std::unique_ptr<TH3>>> _fakes_highPt_dijet;

    FakeEstimation::Mode _mode = FakeEstimation::Unknown;
    int _jetPreselection{};
    double _fakesThreshold{};
};

}; // namespace TNAnalysis

#endif // TN_FAKESMANAGER_
