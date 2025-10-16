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
#include "fill/readers/TriggerReader.h"
#include "fill/trigger/ScaleFactorTool.h"

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace TNAnalysis
{

TEST_CASE("Trigger Scale Factor Tool - DiLepton", "[trigger]")
{
    const int64_t events = 1000;

    auto configMgr = std::make_unique<ConfigManager>(Test::configDiLeptonLegacy(), Test::xsec());
    REQUIRE(configMgr->valid() == true);

    const std::unique_ptr<TFile> metadata = Test::metadataFileLegacy();
    std::unique_ptr<TChain> chain = Test::chain(Test::treeFilePathLegacy());

    auto infoMgr = std::make_unique<SampleInfoManager>(configMgr->xsections(), metadata.get(), true, "diboson");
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

    SECTION("Two electrons + DiElectron")
    {
        auto trigger = std::make_unique<TriggerReader>(electrons.get(), muons.get(), nullptr, configMgr.get(), infoMgr.get(), sysMgr.get());
        trigger->configure(Trigger::DiElectron);
        trigger->setBranches(chain.get(), &branches);

        for (int64_t i = 0; i < events; i++) {
            chain->GetEntry(i);
            if (electrons->groupAndCount(true) != 2) {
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

    SECTION("Two muons + DiMuon")
    {
        auto trigger = std::make_unique<TriggerReader>(electrons.get(), muons.get(), nullptr, configMgr.get(), infoMgr.get(), sysMgr.get());
        trigger->configure(Trigger::DiMuon);
        trigger->setBranches(chain.get(), &branches);

        for (int64_t i = 0; i < events; i++) {
            chain->GetEntry(i);
            if (muons->groupAndCount(true) != 2) {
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

    SECTION("Two leptons + ElectronMuon")
    {
        auto trigger = std::make_unique<TriggerReader>(electrons.get(), muons.get(), nullptr, configMgr.get(), infoMgr.get(), sysMgr.get());
        trigger->configure(Trigger::DiLeptonElectronMuon);
        trigger->setBranches(chain.get(), &branches);

        for (int64_t i = 0; i < events; i++) {
            chain->GetEntry(i);
            if (electrons->groupAndCount(true) != 1 || muons->groupAndCount(true) != 1) {
                continue;
            }

            trigger->setRunNumber(event->runNumber());
            if (!trigger->validate()) {
                continue;
            }

            double weight = 1;
            if (!trigger->match(electrons->loose(), muons->loose(), {}, &weight)) {
                continue;
            }

            REQUIRE(weight > 0);
        }
    }

    SECTION("Two leptons + DiLepton")
    {
        auto trigger = std::make_unique<TriggerReader>(electrons.get(), muons.get(), nullptr, configMgr.get(), infoMgr.get(), sysMgr.get());
        trigger->configure(Trigger::DiLepton);
        trigger->setBranches(chain.get(), &branches);

        for (int64_t i = 0; i < events; i++) {
            chain->GetEntry(i);

            const size_t e = electrons->groupAndCount(true);
            const size_t m = muons->groupAndCount(true);
            if (e + m != 2) {
                continue;
            }

            trigger->setRunNumber(event->runNumber());
            if (!trigger->validate()) {
                continue;
            }

            double weight = 1;
            if (!trigger->match(electrons->loose(), muons->loose(), {}, &weight)) {
                continue;
            }

            REQUIRE(weight > 0);

            // Reference check
            if (e == 2) {
                trigger->configure(Trigger::DiElectron);
            } else if (m == 2) {
                trigger->configure(Trigger::DiMuon);
            } else if (e == 1 && m == 1) {
                trigger->configure(Trigger::DiLeptonElectronMuon);
            }

            double reference = 1;
            REQUIRE(trigger->match(electrons->loose(), muons->loose(), {}, &reference) == true);
            REQUIRE(weight == reference);
        }
    }

    SECTION("Three leptons + DiLepton")
    {
        auto trigger = std::make_unique<TriggerReader>(electrons.get(), muons.get(), nullptr, configMgr.get(), infoMgr.get(), sysMgr.get());
        trigger->configure(Trigger::DiLepton);
        trigger->setBranches(chain.get(), &branches);

        for (int64_t i = 0; i < events; i++) {
            chain->GetEntry(i);

            const size_t e = electrons->groupAndCount(true);
            const size_t m = muons->groupAndCount(true);
            if (e + m != 3) {
                continue;
            }

            trigger->setRunNumber(event->runNumber());
            if (!trigger->validate()) {
                continue;
            }

            double weight = 1;
            if (!trigger->match(electrons->loose(), muons->loose(), {}, &weight)) {
                continue;
            }

            REQUIRE(weight > 0);
        }
    }

    SECTION("Four leptons + DiLepton")
    {
        auto trigger = std::make_unique<TriggerReader>(electrons.get(), muons.get(), nullptr, configMgr.get(), infoMgr.get(), sysMgr.get());
        trigger->configure(Trigger::DiLepton);
        trigger->setBranches(chain.get(), &branches);

        for (int64_t i = 0; i < events; i++) {
            chain->GetEntry(i);

            const size_t e = electrons->groupAndCount(true);
            const size_t m = muons->groupAndCount(true);
            if (e + m != 4) {
                continue;
            }

            trigger->setRunNumber(event->runNumber());
            if (!trigger->validate()) {
                continue;
            }

            double weight = 1;
            if (!trigger->match(electrons->loose(), muons->loose(), {}, &weight)) {
                continue;
            }

            REQUIRE(weight > 0);
        }
    }
}

} // namespace TNAnalysis
