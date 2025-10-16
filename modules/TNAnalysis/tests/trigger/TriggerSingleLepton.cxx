#include "TestHelpers.h"

#include "common/Triggers.h"
#include "common/enums/Systematics.h"
#include "config/ConfigManager.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"
#include "fill/readers/ElectronReader.h"
#include "fill/readers/EventReader.h"
#include "fill/readers/METReader.h"
#include "fill/readers/MuonReader.h"
#include "fill/readers/TauReader.h"
#include "fill/readers/TriggerReader.h"
#include "fill/trigger/ScaleFactorTool.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <memory>
#include <vector>

namespace TNAnalysis
{

TEST_CASE("Trigger Scale Factor Tool - SingleLepton", "[trigger]")
{
    const int64_t events = 1000;

    auto configMgr = std::make_unique<ConfigManager>(Test::configSingleLepton(), Test::xsec());
    REQUIRE(configMgr->valid() == true);

    const std::unique_ptr<TFile> metadata = Test::metadataFile();
    std::unique_ptr<TChain> chain = Test::chain(Test::treeFilePath());

    auto infoMgr = std::make_unique<SampleInfoManager>(configMgr->xsections(), metadata.get(), true, "ttH");
    auto sysMgr = std::make_unique<SystematicsManager>(configMgr.get(), Systematics::Nominal, metadata.get());
    sysMgr->setCurrent(*sysMgr->getSet(Systematics::Nominal).begin());

    auto event = std::make_unique<EventReader>(configMgr.get(), infoMgr.get(), sysMgr.get());
    auto met = std::make_unique<METReader>(configMgr.get(), infoMgr.get(), sysMgr.get());
    auto electrons = std::make_unique<ElectronReader>(met.get(), configMgr.get(), infoMgr.get(), sysMgr.get());
    auto muons = std::make_unique<MuonReader>(met.get(), configMgr.get(), infoMgr.get(), sysMgr.get());

    std::vector<TBranch *> branches;
    event->setBranches(chain.get(), &branches);
    met->setBranches(chain.get(), &branches);
    electrons->setBranches(chain.get(), &branches);
    muons->setBranches(chain.get(), &branches);

    SECTION("Single electron")
    {
        auto trigger = std::make_unique<TriggerReader>(electrons.get(), muons.get(), nullptr, configMgr.get(), infoMgr.get(), sysMgr.get());
        trigger->configure(Trigger::SingleElectron);
        trigger->setBranches(chain.get(), &branches);

        for (int64_t i = 0; i < events; i++) {
            chain->GetEntry(i);
            if (electrons->groupAndCount(true) != 1) {
                continue;
            }

            trigger->setRunNumber(event->runNumber());
            if (!trigger->validate()) {
                continue;
            }

            double weight = 1;
            if (!trigger->match(electrons->loose(), {}, {}, &weight)) {
                continue;
            }

            REQUIRE(weight > 0);
        }
    }

    SECTION("Single muon")
    {
        auto trigger = std::make_unique<TriggerReader>(electrons.get(), muons.get(), nullptr, configMgr.get(), infoMgr.get(), sysMgr.get());
        trigger->configure(Trigger::SingleMuon);
        trigger->setBranches(chain.get(), &branches);

        for (int64_t i = 0; i < events; i++) {
            chain->GetEntry(i);
            if (muons->groupAndCount(true) != 1) {
                continue;
            }

            trigger->setRunNumber(event->runNumber());
            if (!trigger->validate()) {
                continue;
            }

            double weight = 1;
            if (!trigger->match({}, muons->loose(), {}, &weight)) {
                continue;
            }

            REQUIRE(weight > 0);
        }
    }
}

} // namespace TNAnalysis
