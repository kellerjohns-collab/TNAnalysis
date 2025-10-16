#include "fill/mode/DiLeptonFill.h"
#include "fill/mode/MultiLeptonFill.h"

#include "common/Triggers.h"
#include "common/enums/Config.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/EventReader.h"
#include "fill/readers/JetReader.h"
#include "fill/readers/MuonReader.h"
#include "fill/readers/TriggerReader.h"

#include <memory>
#include <utility>

namespace TNAnalysis
{

DiLeptonFill::DiLeptonFill(ConfigManager *config,
                           SampleInfoManager *sampleInfo,
                           SystematicsManager *systematics,
                           std::unique_ptr<TChain> chain)
    : MultiLeptonFill(config, sampleInfo, systematics, std::move(chain)) {}

void DiLeptonFill::init()
{
    trigger()->configure(Trigger::DiLepton);
}

void DiLeptonFill::processEvent(double weight)
{
    double baseWeight = weight;

    if (!validateJets(&baseWeight)) {
        return;
    }
    addToCutFlow("number_of_jets", baseWeight);

    if (event()->crackVetoCleaning()) {
        return;
    }
    addToCutFlow("crack_veto_cleaning", baseWeight);

    const LeptonChannel::Type channel = validateChannel(Fill::DiLepton, &baseWeight);
    if (channel == LeptonChannel::Unknown) {
        return;
    }

    if (!hasFakeLeptons()) {
        addToCutFlow("two_tight_leptons", baseWeight);

        processTrueEvent(channel, baseWeight);
    } else if (hasFakesManager()
               && electrons()->looseFakes().empty()
               && muons()->looseFakes().empty()) {
        processFakeEvent(channel, baseWeight);
    }
}

} // namespace TNAnalysis
