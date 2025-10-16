#include "fill/readers/EventReader.h"
#include "fill/readers/BaseReader.h"

#include "common/Constants.h"
#include "common/LorentzChargeVector.h"
#include "common/SystematicsHelpers.h"
#include "common/Units.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "common/enums/Systematics.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

namespace TNAnalysis
{

EventReader::EventReader(ConfigManager *config,
                         SampleInfoManager *sampleInfo,
                         SystematicsManager *systematics)
    : BaseReader(config, sampleInfo, systematics) {}

uint32_t EventReader::runNumber() const
{
    if (sampleInfo()->isTruthDerivation()) {
        return t_runNumber;
    }

    if (sampleInfo()->isMC()) {
        return t_randomRunNumber;
    }

    return t_runNumber;
}

double EventReader::luminosityWeight()
{
    double baseWeight{1.0};

    if (sampleInfo()->isMC()) {
        if (sampleInfo()->isLite()) {
            baseWeight *= getLuminosityWeight(t_runNumber, t_mcChannelNumber);
            baseWeight *= t_pileupWeight;
            baseWeight *= t_correctionWeight;
        } else if (sampleInfo()->isTruth()) {
            baseWeight *= getLuminosityWeight(t_runNumber, t_mcChannelNumber);
            t_luminosityWeight = static_cast<float>(baseWeight);
        } else {
            baseWeight *= getLuminosityWeight(t_runNumber, t_mcChannelNumber);
            t_luminosityWeight = static_cast<float>(baseWeight);

            if (std::abs(t_pileupWeight) > 1e3) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                std::cerr << " Event " << t_eventNumber << " has pile-up weight above 1000: " << t_pileupWeight << ", setting it to: 1\n";
                t_pileupWeight = 1.0;
            }

            baseWeight *= t_pileupWeight;
        }

        if (!isLegacy()) {
            baseWeight *= t_beamspotWeight;
        }

        baseWeight *= MCEventWeight();

        if (config()->globalConfig()->eventWeightThreshold() > 0 && std::abs(baseWeight) > config()->globalConfig()->eventWeightThreshold()) {
            std::cerr << " Event " << t_eventNumber << " has event weight above " << config()->globalConfig()->eventWeightThreshold() << ": " << baseWeight << ", MC event weight: " << MCEventWeight() << '\n';
            throw RuntimeError("Event weight above threshold", InternalError::UndefinedBehaviour);
        }
    }

    return baseWeight;
}

double EventReader::truthWeight()
{
    double truthWeight{1.0};

    if (sampleInfo()->isMC()) {
        truthWeight *= getLuminosityWeight(t_runNumber, t_mcChannelNumber);
        truthWeight *= MCEventWeight();
    }

    return truthWeight;
}

double EventReader::MCEventWeight(const std::string &systematics)
{
    std::unordered_map<std::string, float> *weightMap = t_generatorWeightMap != nullptr ? t_generatorWeightMap : &t_generatorWeightMapOut;

    double weight{};
    if (systematics.empty() || systematics.find("GEN_sample") != std::string::npos) {
        if (sys()->theoryHasEWK() && weightMap != nullptr && weightMap->contains(sys()->theoryNominalWeightEWK())) {
            weight = weightMap->at(sys()->theoryNominalWeightEWK());
        } else {
            weight = t_generatorWeight;
        }
    } else {
        if (sys()->theoryHasEWK() && !Systematics::isEWKTheory(systematics) && !Systematics::isPDF4LHCTheory(systematics)) {
            weight = weightMap->at(systematics) * weightMap->at(sys()->theoryNominalWeightEWK()) / weightMap->at(sys()->theoryNominalWeight());
        } else {
            weight = weightMap->at(systematics);
        }
    }

    if (sampleInfo()->isSherpaMC() && config()->globalConfig()->sherpaWeightThreshold() > 0 && std::abs(weight) > config()->globalConfig()->sherpaWeightThreshold()) {
        std::cerr << " Event " << t_eventNumber << " has Sherpa MC event weight above " << config()->globalConfig()->sherpaWeightThreshold() << ": " << weight << ", setting it to: 1\n";
        return 1;
    }

    return weight;
}

bool EventReader::acceptEvent() const
{
    // temporary dijet selection
    if (MCChannelNumber() == 364700 || MCChannelNumber() == 364701) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        return false;
    }

    // ttbar splitting
    if (sampleInfo()->isTTbar() && sampleInfo()->hfType() != HFClassification::Unknown) {

        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const int b = std::abs(t_hfClassification) / 1000; // N-jets with 1 B-hadron
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const int B = (std::abs(t_hfClassification) / 100) % 10; // N-jets with >= 2 B-hadrons
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const int c = (std::abs(t_hfClassification) / 10) % 10; // N-jets with 1 C-hadron
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const int C = std::abs(t_hfClassification) % 10; // N-jets with >= 2 C-hadrons

        HFClassification::Type hfType{HFClassification::Unknown};
        if (b == 1 && B == 0) {
            hfType = HFClassification::SingleBottom;
        } else if (b == 0 && B == 1) {
            hfType = HFClassification::DoubleBottom;
        } else if (b + B >= 2) {
            hfType = HFClassification::MultiNoDoubleBottom;
        } else if (c == 1 && C == 0) {
            hfType = HFClassification::SingleCharm;
        } else if (c == 0 && C == 1) {
            hfType = HFClassification::DoubleCharm;
        } else if (c + C >= 2) {
            hfType = HFClassification::MultiNoDoubleCharm;
        } else {
            hfType = HFClassification::Light;
        }

        if (hfType != sampleInfo()->hfType()) {
            if (sampleInfo()->hfType() == HFClassification::MultiCharm && (hfType == HFClassification::DoubleCharm || hfType == HFClassification::MultiNoDoubleCharm)) {
                // single multi-charm category
                return true;
            }
            if (sampleInfo()->hfType() == HFClassification::MultiBottom && (hfType == HFClassification::DoubleBottom || hfType == HFClassification::MultiNoDoubleBottom)) {
                // single multi-bottom category
                return true;
            }
            return false;
        }
    }

    constexpr double thresholdMET = 200. / Units::GeV; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    constexpr double thresholdHT = 600. / Units::GeV;  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    if (sampleInfo()->isMC() && config()->globalConfig()->statEnhancementTT() != StatEnhancementTT::Disabled && (t_GenFiltHT < 0 || t_GenFiltMET < 0)) {
        throw RuntimeError("Missing GenFiltHT or GenFiltMET", InternalError::UndefinedBehaviour);
    }

    // ttbar inclusive
    if (MCChannelNumber() == 410470) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        if (sampleInfo()->isFastSim()) {
            return true;
        }

        switch (config()->globalConfig()->statEnhancementTT()) {
        case StatEnhancementTT::Disabled:
            return true;
        case StatEnhancementTT::HT:
            return t_GenFiltHT < thresholdHT;
        case StatEnhancementTT::MET:
            return t_GenFiltMET < thresholdMET;
        case StatEnhancementTT::HTMET:
        case StatEnhancementTT::METHT:
            return t_GenFiltHT < thresholdHT && t_GenFiltMET < thresholdMET;
        }
    }

    if (MCChannelNumber() == 410471) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                                       // Have to explicitly veto allhadronic ttbar inclusive events from ttbar inclusive sample
                                       // - otherwise it will bleed into the region of the ttbar HT slice sample when stiching them together
        return false;
    }

    // ttbar HT slices
    if (MCChannelNumber() == 407342 || MCChannelNumber() == 407343 || MCChannelNumber() == 407344) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        switch (config()->globalConfig()->statEnhancementTT()) {
        case StatEnhancementTT::Disabled:
        case StatEnhancementTT::MET:
            return false;
        case StatEnhancementTT::HTMET:
            return t_GenFiltMET < thresholdMET && t_GenFiltHT >= thresholdHT;
        case StatEnhancementTT::HT:
        case StatEnhancementTT::METHT:
            return t_GenFiltHT >= thresholdHT;
        }
    }

    // ttbar MET slices
    if (MCChannelNumber() == 407345 || MCChannelNumber() == 407346 || MCChannelNumber() == 407347) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        switch (config()->globalConfig()->statEnhancementTT()) {
        case StatEnhancementTT::Disabled:
        case StatEnhancementTT::HT:
            return false;
        case StatEnhancementTT::MET:
        case StatEnhancementTT::HTMET:
            return t_GenFiltMET >= thresholdMET;
        case StatEnhancementTT::METHT:
            return t_GenFiltHT < thresholdHT && t_GenFiltMET >= thresholdMET;
        }
    }

    // ttH splitting
    if (sampleInfo()->isTTH() && sampleInfo()->ttHType() != HiggsClassification::Unknown) {
        if (t_higgsClassification != sampleInfo()->ttHType()) {
            // still return true for Unknown when processing Other
            return sampleInfo()->ttHType() == HiggsClassification::Other && t_higgsClassification == HiggsClassification::Unknown;
        }
    }

    return true;
}

void EventReader::setCorrectionWeight(double weight)
{
    t_correctionWeight = static_cast<float>(weight);
}

LorentzChargeVector EventReader::createVector(size_t /* index */) const
{
    return {0, 0, 0, 0, 0};
}

void EventReader::setBranches(TChain *chain,
                              std::vector<TBranch *> *branches)
{
    setBranch(chain, branches, "runNumber", &t_runNumber);
    setBranch(chain, branches, "eventNumber", &t_eventNumber);
    if (!sampleInfo()->isTruth()) {
        setBranch(chain, branches, "averageMuScaled", &t_averageMuScaled);
        setBranch(chain, branches, "actualMuScaled", &t_actualMuScaled);
    }

    if (sampleInfo()->isMC()) {
        if (!sampleInfo()->isTruth()) {
            setBranch(chain, branches, sys()->branchName(isLegacy() ? "pileupWeight" : "weight_pileup", Systematics::PileUpWeight, sampleInfo()->isLite()), &t_pileupWeight);
        }
        if (!sampleInfo()->isTruthDerivation()) {
            setBranch(chain, branches, "randomRunNumber", &t_randomRunNumber);
        }
        setBranch(chain, branches, "mcChannelNumber", &t_mcChannelNumber);

        const std::string generatorWeightBranch = isLegacy() ? "generatorWeight" : "weight_mc";
        setBranch(chain, branches, sys()->branchName(generatorWeightBranch, Systematics::TheoryWeight, sampleInfo()->isLite()), &t_generatorWeight);
        if ((sys()->current().tree == Systematics::TreeNominal || sys()->theoryHasEWK()) && !sys()->theoryNominalOnly()) {
            if (!sampleInfo()->isLite()) {
                for (const Systematics::Info &sys : sys()->getSet(Systematics::Theory)) {
                    if (sys.name.empty() || sys.name.find("GEN_sample") != std::string::npos) {
                        continue;
                    }
                    t_generatorWeightMapOut.emplace(sys.name, 0.);
                    if (chain->FindBranch((generatorWeightBranch + "_" + sys.name).c_str()) != nullptr) {
                        setBranch(chain, branches, generatorWeightBranch + "_" + sys.name, &t_generatorWeightMapOut.at(sys.name));
                    } else {
                        std::cerr << "Warning: missing branch '" << generatorWeightBranch << "'" << sys.name << "'\n";
                    }
                }
            } else {
                setBranch(chain, branches, "generatorWeightMap", &t_generatorWeightMap);
            }
        }

        if (sampleInfo()->isLite()) {
            setBranch(chain, branches, "correctionWeight", &t_correctionWeight);
            setBranch(chain, branches, "luminosityWeight", &t_luminosityWeight);
        }

        if (sampleInfo()->isTTH()) {
            setBranch(chain, branches, "higgsClassification", &t_higgsClassification);
        }

        if (sampleInfo()->isTTbar() && chain->FindBranch("hfClassification") != nullptr) {
            setBranch(chain, branches, "hfClassification", &t_hfClassification);
        }

        if (chain->FindBranch("GenFiltHT") != nullptr) {
            setBranch(chain, branches, "GenFiltHT", &t_GenFiltHT);
        }
        if (chain->FindBranch("GenFiltMET") != nullptr) {
            setBranch(chain, branches, "GenFiltMET", &t_GenFiltMET);
        }

        if (chain->FindBranch("truthWWClassification") != nullptr) {
            setBranch(chain, branches, "truthWWClassification", &t_WWClasssification);
        }

        if (chain->FindBranch(sys()->branchName("crackVetoCleaning", Systematics::ElectronCrackVeto, sampleInfo()->isLite()).c_str()) != nullptr) {
            setBranch(chain, branches, sys()->branchName("crackVetoCleaning", Systematics::ElectronCrackVeto, sampleInfo()->isLite()), &t_crackVetoCleaning);
        }

        if (!isLegacy()) {
            setBranch(chain, branches, "weight_beamspot", &t_beamspotWeight);
        }
    }
}

void EventReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    setPreselectionBranch(tree, "runNumber", &t_runNumber);
    setPreselectionBranch(tree, "eventNumber", &t_eventNumber);
    setPreselectionBranch(tree, "averageMuScaled", &t_averageMuScaled);
    setPreselectionBranch(tree, "actualMuScaled", &t_actualMuScaled);

    if (sampleInfo()->isMC()) {
        if (!sampleInfo()->isTruthDerivation()) {
            setPreselectionBranch(tree, "randomRunNumber", &t_randomRunNumber);
        }
        setPreselectionBranch(tree, "mcChannelNumber", &t_mcChannelNumber);

        setPreselectionBranch(tree, "generatorWeight", &t_generatorWeight);
        setPreselectionBranch(tree, "generatorWeightMap", &t_generatorWeightMapOut);
        setPreselectionBranch(tree, "pileupWeight", &t_pileupWeight);
        setPreselectionBranch(tree, "correctionWeight", &t_correctionWeight);
        setPreselectionBranch(tree, "luminosityWeight", &t_luminosityWeight);

        if (!isLegacy()) {
            setPreselectionBranch(tree, "weight_beamspot", &t_beamspotWeight);
        }

        setPreselectionBranch(tree, "GenFiltHT", &t_GenFiltHT);
        setPreselectionBranch(tree, "GenFiltMET", &t_GenFiltMET);
    } else {
        setPreselectionBranch(tree, "correctionWeight", &t_correctionWeight);
    }
}

} // namespace TNAnalysis
