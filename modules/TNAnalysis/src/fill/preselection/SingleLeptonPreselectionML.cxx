#include "fill/preselection/SingleLeptonPreselectionML.h"
#include "fill/preselection/MultiLeptonPreselection.h"

#include "common/Triggers.h"
#include "common/enums/Config.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/EventReader.h"
#include "fill/readers/MuonReader.h"
#include "fill/readers/TriggerReader.h"

#include <memory>
#include <utility>

namespace TNAnalysis
{

SingleLeptonPreselectionML::SingleLeptonPreselectionML(ConfigManager *config,
                                                       SampleInfoManager *sampleInfo,
                                                       SystematicsManager *systematics,
                                                       std::unique_ptr<TChain> chain)
    : MultiLeptonPreselection(config, sampleInfo, systematics, std::move(chain)) {}

void SingleLeptonPreselectionML::init()
{
    trigger()->configure(Trigger::SingleLepton);
}

void SingleLeptonPreselectionML::processEvent(double weight)
{
    const double baseWeight = weight;
    double correctionWeight = 1;

    if (!validateJets(&correctionWeight)) {
        return;
    }
    addToCutFlow("number_of_jets", baseWeight * correctionWeight);

    if (event()->crackVetoCleaning()) {
        return;
    }
    addToCutFlow("crack_veto_cleaning", baseWeight * correctionWeight);

    const LeptonChannel::Type channel = validateChannel(Fill::SingleLeptonPreselection, &correctionWeight, baseWeight);
    if (channel == LeptonChannel::Unknown) {
        return;
    }

    if (!hasFakeLeptons() && !hasFakesManager()) {
        addToCutFlow("one_tight_lepton", baseWeight * correctionWeight);

        processTrueEvent(channel, baseWeight, correctionWeight);
    } else if (hasFakesManager()
               && electrons()->looseFakes().empty()
               && muons()->looseFakes().empty()) {
        processFakeEvent(channel, baseWeight, correctionWeight);
    }
}

} // namespace TNAnalysis
