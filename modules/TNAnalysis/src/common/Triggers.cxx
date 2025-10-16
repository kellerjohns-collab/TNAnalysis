#include "common/Triggers.h"

#include "common/Constants.h"
#include "common/Helpers.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"

#include <cfloat>
#include <climits>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace
{

constexpr double ptBaselineLow = 10;
constexpr double pt10 = 11;
constexpr double pt12 = 13;
constexpr double pt14 = 15;
constexpr double pt15 = 16;
constexpr double pt17 = 18;
constexpr double pt18 = 19;
constexpr double pt20 = 21;
constexpr double pt22 = 23;
constexpr double pt24 = 25;
constexpr double pt26 = 27;
constexpr double pt28 = 29;
constexpr double pt60 = 65;
constexpr double pt70 = 75;
constexpr double pt80 = 85;
constexpr double pt100 = 105;
constexpr double pt120 = 126;
constexpr double pt140 = 147;
constexpr double pt160 = 168;
constexpr double ptUnprescaledEl = 315;
constexpr double ptUnprescaledMu = 53;

} // namespace

namespace TNAnalysis::Trigger
{

RunInfo::RunInfo(std::vector<std::string> triggers_,
                 uint32_t min_run_,
                 uint32_t max_run_,
                 double min_pt_,
                 double max_pt_,
                 double prescale_)
    : triggers(std::move(triggers_)),
      min_run(min_run_), max_run(max_run_),
      min_pt(min_pt_), max_pt(max_pt_),
      prescale(prescale_) {}

std::vector<RunInfo> get(Type type, bool legacy)
{
    std::vector<RunInfo> list;

    switch (type) {
    case SingleLepton:
        // 2015
        if (legacy) {
            list.emplace_back(RunInfo({"HLT_e24_lhmedium_L1EM20VH", "HLT_e60_lhmedium", "HLT_e120_lhloose", "HLT_mu20_iloose_L1MU15", "HLT_mu50"}, 0, RunNumber2016));
        } else {
            list.emplace_back(RunInfo({"HLT_e24_lhmedium_L1EM20VH", "HLT_e60_lhmedium", "HLT_e120_lhloose", "HLT_mu20_iloose_L1MU15", "HLT_mu40"}, 0, RunNumber2016));
        }
        // 2016+2017+2018
        list.emplace_back(RunInfo({"HLT_e26_lhtight_nod0_ivarloose", "HLT_e60_lhmedium_nod0", "HLT_e140_lhloose_nod0", "HLT_mu26_ivarmedium", "HLT_mu50"}, RunNumber2016, INT_MAX));
        break;

    case DiLepton:
        // 2015
        list.emplace_back(RunInfo({"HLT_2e12_lhloose_L12EM10VH", "HLT_mu18_mu8noL1", "HLT_e17_lhloose_mu14"}, 0, RunNumber2016));
        // 2016
        list.emplace_back(RunInfo({"HLT_2e17_lhvloose_nod0", "HLT_mu22_mu8noL1", "HLT_e17_lhloose_nod0_mu14"}, RunNumber2016, RunNumber2017));
        // 2017 before prescale
        list.emplace_back(RunInfo({"HLT_2e24_lhvloose_nod0", "HLT_2e17_lhvloose_nod0_L12EM15VHI", "HLT_mu22_mu8noL1", "HLT_e17_lhloose_nod0_mu14"}, RunNumber2017, RunNumber2017PrescaleStart));
        // 2017 during prescale
        list.emplace_back(RunInfo({"HLT_2e24_lhvloose_nod0", "HLT_mu22_mu8noL1", "HLT_e17_lhloose_nod0_mu14"}, RunNumber2017PrescaleStart, RunNumber2017PrescaleEnd));
        // 2017 after prescale + 2018
        list.emplace_back(RunInfo({"HLT_2e24_lhvloose_nod0", "HLT_2e17_lhvloose_nod0_L12EM15VHI", "HLT_mu22_mu8noL1", "HLT_e17_lhloose_nod0_mu14"}, RunNumber2017PrescaleEnd, INT_MAX));
        break;

    case SingleElectron:
        // 2015
        list.emplace_back(RunInfo({"HLT_e24_lhmedium_L1EM20VH", "HLT_e60_lhmedium", "HLT_e120_lhloose"}, 0, RunNumber2016));
        // 2016+2017+2018
        list.emplace_back(RunInfo({"HLT_e26_lhtight_nod0_ivarloose", "HLT_e60_lhmedium_nod0", "HLT_e140_lhloose_nod0"}, RunNumber2016, INT_MAX));
        break;

    case SingleElectronFakes:
        // 2015
        list.emplace_back(RunInfo({"HLT_e5_lhvloose"}, 0, RunNumber2016, ptBaselineLow, pt10));
        list.emplace_back(RunInfo({"HLT_e10_lhvloose_L1EM7"}, 0, RunNumber2016, pt10, pt12));
        list.emplace_back(RunInfo({"HLT_e12_lhvloose_L1EM10VH"}, 0, RunNumber2016, pt12, pt15));
        list.emplace_back(RunInfo({"HLT_e15_lhvloose_L1EM13VH"}, 0, RunNumber2016, pt15, pt17));
        list.emplace_back(RunInfo({"HLT_e17_lhvloose"}, 0, RunNumber2016, pt17, pt20));
        list.emplace_back(RunInfo({"HLT_e20_lhvloose"}, 0, RunNumber2016, pt20, pt26));
        list.emplace_back(RunInfo({"HLT_e26_lhvloose_nod0_L1EM20VH"}, 0, RunNumber2016, pt26, pt60));
        list.emplace_back(RunInfo({"HLT_e60_lhvloose_nod0"}, 0, RunNumber2016, pt60, ptUnprescaledEl));
        list.emplace_back(RunInfo({"HLT_e200_etcut"}, 0, RunNumber2016, ptUnprescaledEl, DBL_MAX, 1.0));
        // 2016
        list.emplace_back(RunInfo({"HLT_e5_lhvloose_nod0"}, RunNumber2016, RunNumber2017, ptBaselineLow, pt12));
        list.emplace_back(RunInfo({"HLT_e12_lhvloose_nod0_L1EM10VH"}, RunNumber2016, RunNumber2017, pt12, pt17));
        list.emplace_back(RunInfo({"HLT_e17_lhvloose_nod0"}, RunNumber2016, RunNumber2017, pt17, pt20));
        list.emplace_back(RunInfo({"HLT_e20_lhvloose_nod0"}, RunNumber2016, RunNumber2017, pt20, pt24));
        list.emplace_back(RunInfo({"HLT_e24_lhvloose_nod0_L1EM18VH"}, RunNumber2016, RunNumber2017, pt24, pt26));
        list.emplace_back(RunInfo({"HLT_e26_lhvloose_nod0_L1EM20VH"}, RunNumber2016, RunNumber2017, pt26, pt60));
        list.emplace_back(RunInfo({"HLT_e60_lhvloose_nod0"}, RunNumber2016, RunNumber2017, pt60, pt120));
        list.emplace_back(RunInfo({"HLT_e120_lhvloose_nod0"}, RunNumber2016, RunNumber2017, pt120, ptUnprescaledEl));
        list.emplace_back(RunInfo({"HLT_e300_etcut"}, RunNumber2016, RunNumber2017, ptUnprescaledEl, DBL_MAX));
        // 2017
        list.emplace_back(RunInfo({"HLT_e5_lhvloose_nod0"}, RunNumber2017, RunNumber2018, ptBaselineLow, pt12));
        list.emplace_back(RunInfo({"HLT_e12_lhvloose_nod0_L1EM10VH"}, RunNumber2017, RunNumber2018, pt12, pt17));
        list.emplace_back(RunInfo({"HLT_e17_lhvloose_nod0"}, RunNumber2017, RunNumber2018, pt17, pt20));
        list.emplace_back(RunInfo({"HLT_e20_lhvloose_nod0"}, RunNumber2017, RunNumber2018, pt20, pt28));
        list.emplace_back(RunInfo({"HLT_e28_lhvloose_nod0_L1EM20VH"}, RunNumber2017, RunNumber2018, pt28, pt60));
        list.emplace_back(RunInfo({"HLT_e60_lhvloose_nod0"}, RunNumber2017, RunNumber2018, pt60, pt140));
        list.emplace_back(RunInfo({"HLT_e140_lhvloose_nod0"}, RunNumber2017, RunNumber2018, pt140, pt160));
        list.emplace_back(RunInfo({"HLT_e160_lhvloose_nod0"}, RunNumber2017, RunNumber2018, pt160, ptUnprescaledEl));
        list.emplace_back(RunInfo({"HLT_e300_etcut"}, RunNumber2017, RunNumber2018, ptUnprescaledEl, DBL_MAX));
        // 2018
        list.emplace_back(RunInfo({"HLT_e5_lhvloose_nod0"}, RunNumber2018, INT_MAX, ptBaselineLow, pt10));
        list.emplace_back(RunInfo({"HLT_e10_lhvloose_nod0_L1EM7"}, RunNumber2018, INT_MAX, pt10, pt12));
        list.emplace_back(RunInfo({"HLT_e12_lhvloose_nod0_L1EM10VH"}, RunNumber2018, INT_MAX, pt12, pt15));
        list.emplace_back(RunInfo({"HLT_e15_lhvloose_nod0_L1EM7"}, RunNumber2018, INT_MAX, pt15, pt17));
        list.emplace_back(RunInfo({"HLT_e17_lhvloose_nod0"}, RunNumber2018, INT_MAX, pt17, pt20));
        list.emplace_back(RunInfo({"HLT_e20_lhvloose_nod0"}, RunNumber2018, INT_MAX, pt20, pt28));
        list.emplace_back(RunInfo({"HLT_e28_lhvloose_nod0_L1EM22VH"}, RunNumber2018, INT_MAX, pt28, pt60));
        list.emplace_back(RunInfo({"HLT_e60_lhvloose_nod0"}, RunNumber2018, INT_MAX, pt60, pt70));
        list.emplace_back(RunInfo({"HLT_e70_lhvloose_nod0"}, RunNumber2018, INT_MAX, pt70, pt80));
        list.emplace_back(RunInfo({"HLT_e80_lhvloose_nod0"}, RunNumber2018, INT_MAX, pt80, pt100));
        list.emplace_back(RunInfo({"HLT_e100_lhvloose_nod0"}, RunNumber2018, INT_MAX, pt100, pt120));
        list.emplace_back(RunInfo({"HLT_e120_lhvloose_nod0"}, RunNumber2018, INT_MAX, pt120, pt140));
        list.emplace_back(RunInfo({"HLT_e140_lhvloose_nod0"}, RunNumber2018, INT_MAX, pt140, pt160));
        list.emplace_back(RunInfo({"HLT_e160_lhvloose_nod0"}, RunNumber2018, INT_MAX, pt160, ptUnprescaledEl));
        list.emplace_back(RunInfo({"HLT_e300_etcut"}, RunNumber2018, INT_MAX, ptUnprescaledEl, DBL_MAX));
        break;

    case DiElectron:
        // 2015
        list.emplace_back(RunInfo({"HLT_2e12_lhloose_L12EM10VH"}, 0, RunNumber2016));
        // 2016
        list.emplace_back(RunInfo({"HLT_2e17_lhvloose_nod0"}, RunNumber2016, RunNumber2017));
        // 2017 before prescale
        list.emplace_back(RunInfo({"HLT_2e24_lhvloose_nod0", "HLT_2e17_lhvloose_nod0_L12EM15VHI"}, RunNumber2017, RunNumber2017PrescaleStart));
        // 2017 during prescale
        list.emplace_back(RunInfo({"HLT_2e24_lhvloose_nod0"}, RunNumber2017PrescaleStart, RunNumber2017PrescaleEnd));
        // 2017 after prescale + 2018
        list.emplace_back(RunInfo({"HLT_2e24_lhvloose_nod0", "HLT_2e17_lhvloose_nod0_L12EM15VHI"}, RunNumber2017PrescaleEnd, INT_MAX));
        break;

    case SingleMuon:
        // 2015
        if (legacy) {
            list.emplace_back(RunInfo({"HLT_mu20_iloose_L1MU15", "HLT_mu50"}, 0, RunNumber2016));
        } else {
            list.emplace_back(RunInfo({"HLT_mu20_iloose_L1MU15", "HLT_mu40"}, 0, RunNumber2016));
        }
        // 2016+2017+2018
        list.emplace_back(RunInfo({"HLT_mu26_ivarmedium", "HLT_mu50"}, RunNumber2016, INT_MAX));
        break;

    case SingleMuonFakes:
        // 2015
        list.emplace_back(RunInfo({"HLT_mu6"}, 0, RunNumber2016, ptBaselineLow, pt10));
        list.emplace_back(RunInfo({"HLT_mu10"}, 0, RunNumber2016, pt10, pt14));
        list.emplace_back(RunInfo({"HLT_mu14"}, 0, RunNumber2016, pt14, pt18));
        list.emplace_back(RunInfo({"HLT_mu18"}, 0, RunNumber2016, pt18, pt24));
        list.emplace_back(RunInfo({"HLT_mu24"}, 0, RunNumber2016, pt24, ptUnprescaledMu));
        list.emplace_back(RunInfo({"HLT_mu50"}, 0, RunNumber2016, ptUnprescaledMu, DBL_MAX));
        // 2016
        list.emplace_back(RunInfo({"HLT_mu6"}, RunNumber2016, RunNumber2017, ptBaselineLow, pt10));
        list.emplace_back(RunInfo({"HLT_mu10"}, RunNumber2016, RunNumber2017, pt10, pt14));
        list.emplace_back(RunInfo({"HLT_mu14"}, RunNumber2016, RunNumber2017, pt14, pt18));
        list.emplace_back(RunInfo({"HLT_mu18"}, RunNumber2016, RunNumber2017, pt18, pt20));
        list.emplace_back(RunInfo({"HLT_mu20"}, RunNumber2016, RunNumber2017, pt20, pt22));
        list.emplace_back(RunInfo({"HLT_mu22"}, RunNumber2016, RunNumber2017, pt22, pt24));
        list.emplace_back(RunInfo({"HLT_mu24"}, RunNumber2016, RunNumber2017, pt24, ptUnprescaledMu));
        list.emplace_back(RunInfo({"HLT_mu50"}, RunNumber2016, RunNumber2017, ptUnprescaledMu, DBL_MAX));
        // 2017
        list.emplace_back(RunInfo({"HLT_mu6"}, RunNumber2017, RunNumber2018, ptBaselineLow, pt14));
        list.emplace_back(RunInfo({"HLT_mu14"}, RunNumber2017, RunNumber2018, pt14, pt20));
        list.emplace_back(RunInfo({"HLT_mu20"}, RunNumber2017, RunNumber2018, pt20, pt22));
        list.emplace_back(RunInfo({"HLT_mu22"}, RunNumber2017, RunNumber2018, pt22, pt24));
        list.emplace_back(RunInfo({"HLT_mu24"}, RunNumber2017, RunNumber2018, pt24, ptUnprescaledMu));
        list.emplace_back(RunInfo({"HLT_mu50"}, RunNumber2017, RunNumber2018, ptUnprescaledMu, DBL_MAX));
        // 2018
        list.emplace_back(RunInfo({"HLT_mu6"}, RunNumber2018, INT_MAX, ptBaselineLow, pt14));
        list.emplace_back(RunInfo({"HLT_mu14"}, RunNumber2018, INT_MAX, pt14, pt20));
        list.emplace_back(RunInfo({"HLT_mu20"}, RunNumber2018, INT_MAX, pt20, pt22));
        list.emplace_back(RunInfo({"HLT_mu22"}, RunNumber2018, INT_MAX, pt22, pt24));
        list.emplace_back(RunInfo({"HLT_mu24"}, RunNumber2018, INT_MAX, pt24, ptUnprescaledMu));
        list.emplace_back(RunInfo({"HLT_mu50"}, RunNumber2018, INT_MAX, ptUnprescaledMu, DBL_MAX));
        break;

    case DiMuon:
        // 2015
        list.emplace_back(RunInfo({"HLT_mu18_mu8noL1"}, 0, RunNumber2016));
        // 2016+2018
        list.emplace_back(RunInfo({"HLT_mu22_mu8noL1"}, RunNumber2016, INT_MAX));
        break;

    case DiLeptonElectronMuon:
        // 2015
        list.emplace_back(RunInfo({"HLT_e17_lhloose_mu14"}, 0, RunNumber2016));
        // 2016+2017+2018
        list.emplace_back(RunInfo({"HLT_e17_lhloose_nod0_mu14"}, RunNumber2016, INT_MAX));
        break;

    case DiTau:
        //  2015
        list.emplace_back(RunInfo({"HLT_tau35_medium1_tracktwo_tau25_medium1_tracktwo_L1TAU20IM_2TAU12IM"}, 0, RunNumber2016));

        // 2016
        list.emplace_back(RunInfo({"HLT_tau35_medium1_tracktwo_tau25_medium1_tracktwo",
                                   "HLT_tau80_medium1_tracktwo_L1TAU60_tau50_medium1_tracktwo_L1TAU12"},
                                  RunNumber2016,
                                  RunNumber2017));

        //  2017
        list.emplace_back(RunInfo({"HLT_tau80_medium1_tracktwo_L1TAU60_tau50_medium1_tracktwo_L1TAU12",
                                   "HLT_tau80_medium1_tracktwo_L1TAU60_tau60_medium1_tracktwo_L1TAU40",
                                   "HLT_tau80_medium1_tracktwo_L1TAU60_tau35_medium1_tracktwo_L1TAU12IM_L1TAU60_DR_TAU20ITAU12I",
                                   "HLT_tau35_medium1_tracktwo_tau25_medium1_tracktwo_L1DR_TAU20ITAU12I_J25"},
                                  RunNumber2017,
                                  RunNumber2018));

        //  2018
        list.emplace_back(RunInfo({"HLT_tau35_medium1_tracktwoEF_tau25_medium1_tracktwoEF_L1DR_TAU20ITAU12I_J25",
                                   "HLT_tau35_mediumRNN_tracktwoMVA_tau25_mediumRNN_tracktwoMVA_L1DR_TAU20ITAU12I_J25",
                                   "HLT_tau80_medium1_tracktwoEF_L1TAU60_tau60_medium1_tracktwoEF_L1TAU40",
                                   "HLT_tau80_mediumRNN_tracktwoMVA_L1TAU60_tau60_mediumRNN_tracktwoMVA_L1TAU40",
                                   "HLT_tau80_medium1_tracktwoEF_L1TAU60_tau35_medium1_tracktwoEF_L1TAU12IM_L1TAU60_DR_TAU20ITAU12I",
                                   "HLT_tau80_mediumRNN_tracktwoMVA_L1TAU60_tau35_mediumRNN_tracktwoMVA_L1TAU12IM_L1TAU60_DR_TAU20ITAU12I"},
                                  RunNumber2018,
                                  INT_MAX));

        break;

    case Multijet:
        // 2015
        list.emplace_back(RunInfo({"HLT_j360"}, 0, RunNumber2016));
        list.emplace_back(RunInfo({"HLT_3j175", "HLT_4j85", "HLT_5j60", "HLT_6j45", "HLT_7j45"}, 0, RunNumber2016));
        list.emplace_back(RunInfo({"HLT_j225_bloose", "HLT_j150_bmedium_j50_bmedium"}, 0, RunNumber2016));
        list.emplace_back(RunInfo({"HLT_2j35_btight_2j35_L13J25.0ETA23", "HLT_2j45_bmedium_2j45_L13J25.0ETA23"}, 0, RunNumber2016));
        list.emplace_back(RunInfo({"HLT_j65_btight_3j65_L13J25.0ETA23", "HLT_j70_bmedium_3j70_L13J25.0ETA23", "HLT_j100_2j55_bmedium"}, 0, RunNumber2016));
        // 2016
        list.emplace_back(RunInfo({"HLT_j340"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_j380"}, RunNumber2016BStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_3j175"}, RunNumber2016, RunNumber2016FStart));
        list.emplace_back(RunInfo({"HLT_3j200"}, RunNumber2016FStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_4j85", "HLT_5j55", "HLT_6j45"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_4j100", "HLT_5j70_L14J15", "HLT_6j60"}, RunNumber2016BStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_7j45"}, RunNumber2016, RunNumber2016D4Start));
        list.emplace_back(RunInfo({"HLT_7j45_L14J15"}, RunNumber2016D4Start, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_j175_bmv2c2040_split"}, RunNumber2016, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_j225_bmv2c2060_split", "HLT_j275_bmv2c2070_split", "HLT_j300_bmv2c2077_split", "HLT_j360_bmv2c2085_split"}, RunNumber2016D4Start, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_j65_bmv2c2070_split_3j65_L14J15"}, RunNumber2016, RunNumber2016D4Start));
        list.emplace_back(RunInfo({"HLT_j75_bmv2c2070_split_3j75_L14J15.0ETA25"}, RunNumber2016D4Start, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_j100_2j55_bmv2c2077_split"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_j100_2j55_bmv2c2060_split"}, RunNumber2016BStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_j150_bmv2c2077_split_j50_bmv2c2077_split", "HLT_2j35_bmv2c2060_split_2j35_L14J15.0ETA25"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_j150_bmv2c2060_split_j50_bmv2c2060_split", "HLT_2j35_bmv2c2060_split_2j35_L14J15.0ETA25"}, RunNumber2016BStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_2j45_bmv2c2077_split_3j45_L14J15.0ETA25"}, RunNumber2016D4Start, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_j55_bmv2c2060_split_ht500_L14J15"}, RunNumber2016, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_2j55_bmv2c2070_split_ht300_L14J15"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_2j55_bmv2c2060_split_ht300_L14J15"}, RunNumber2016BStart, RunNumber2017));
        // 2017
        list.emplace_back(RunInfo({"HLT_j450"}, RunNumber2017, RunNumber2017CStart));
        list.emplace_back(RunInfo({"HLT_j420"}, RunNumber2017CStart, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_j225_gsc440_boffperf_split"}, RunNumber2017, RunNumber2017CStart));
        list.emplace_back(RunInfo({"HLT_j225_gsc420_boffperf_split"}, RunNumber2017CStart, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_4j120", "HLT_7j45_L14J150ETA25"}, RunNumber2017, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_4j60_gsc115_boffperf_split", "HLT_6j50_gsc70_boffperf_split", "HLT_6j50_gsc70_boffperf_split_L14J150ETA25", "HLT_7j25_gsc45_boffperf_split_L14J20", "HLT_7j25_gsc45_boffperf_split_L14J150ETA25"}, RunNumber2017, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_3j225", "HLT_5j90", "HLT_5j90_L14J150ETA25", "HLT_6j70", "HLT_7j45_L14J20"}, RunNumber2017, RunNumber2017CStart));
        list.emplace_back(RunInfo({"HLT_3j200", "HLT_5j85_L14J15", "HLT_6j70_L14J15", "HLT_7j45_L14J15"}, RunNumber2017CStart, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_5j60_gsc90_boffperf_split", "HLT_5j60_gsc90_boffperf_split_L14J150ETA25"}, RunNumber2017, RunNumber2017CStart));
        list.emplace_back(RunInfo({"HLT_5j60_gsc85_boffperf_split", "HLT_5j60_gsc85_boffperf_split_L14J150ETA25"}, RunNumber2017CStart, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_j225_gsc275_bmv2c1070_split", "HLT_j225_gsc300_bmv2c1077_split", "HLT_j225_gsc360_bmv2c1085_split"}, RunNumber2017B2Start, RunNumber2017B8Start));
        list.emplace_back(RunInfo({"HLT_j225_gsc275_bmv2c1060_split", "HLT_j225_gsc300_bmv2c1070_split", "HLT_j225_gsc360_bmv2c1077_split"}, RunNumber2017B8Start, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_j60_gsc85_bmv2c1050_split_3j60_gsc85_boffperf_split", "HLT_j35_gsc55_bmv2c1050_split_ht700_L1HT190-J15s5.ETA21", "HLT_2j35_gsc55_bmv2c1050_split_ht300_L1HT190-J15s5.ETA21", "HLT_2j35_gsc55_bmv2c1060_split_ht300_L1HT190-J15s5.ETA21"}, RunNumber2017, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_j110_gsc150_boffperf_split_2j35_gsc55_bmv2c1077_split_L1J85_3J30", "HLT_j150_gsc175_bmv2c1070_split_j45_gsc60_bmv2c1070_split", "HLT_2j15_gsc35_bmv2c1050_split_2j15_gsc35_boffperf_split_L14J15.0ETA25", "HLT_2j15_gsc35_bmv2c1060_split_3j15_gsc35_boffperf_split"}, RunNumber2017B3Start, RunNumber2017B8Start));
        list.emplace_back(RunInfo({"HLT_j110_gsc150_boffperf_split_2j35_gsc55_bmv2c1070_split_L1J85_3J30", "HLT_j150_gsc175_bmv2c1060_split_j45_gsc60_bmv2c1060_split", "HLT_2j15_gsc35_bmv2c1040_split_2j15_gsc35_boffperf_split_L14J15.0ETA25", "HLT_2j25_gsc45_bmv2c1060_split_3j25_gsc45_boffperf_split", "HLT_2j35_gsc55_bmv2c1060_split_2j35_gsc55_boffperf_split_L14J15.0ETA25"}, RunNumber2017B8Start, RunNumber2018));
        // 2018
        list.emplace_back(RunInfo({"HLT_j420"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_j225_gsc420_boffperf_split"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_3j200", "HLT_4j120", "HLT_5j85_L14J15", "HLT_6j70_L14J15", "HLT_7j45_L14J15"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_4j85_gsc115_boffperf_split", "HLT_5j60_gsc85_boffperf_split_L14J15", "HLT_6j50_gsc70_boffperf_split_L14J15", "HLT_7j35_gsc45_boffperf_split_L14J15"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_j225_gsc275_bmv2c1060_split", "HLT_j225_gsc300_bmv2c1070_split", "HLT_j225_gsc360_bmv2c1077_split"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_j60_gsc85_bmv2c1050_split_3j60_gsc85_boffperf_split", "HLT_j110_gsc150_boffperf_split_2j45_gsc55_bmv2c1070_split_L1J85_3J30", "HLT_j150_gsc175_bmv2c1060_split_j45_gsc60_bmv2c1060_split"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_2j35_bmv2c1060_split_2j35_L14J15.0ETA25", "HLT_2j45_gsc55_bmv2c1060_split_2j45_gsc55_boffperf_split_L14J15.0ETA25", "HLT_2j35_bmv2c1060_split_3j35", "HLT_2j35_gsc45_bmv2c1060_split_3j35_gsc45_boffperf_split"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_j45_gsc55_bmv2c1050_split_ht700_L1HT190-J15s5.ETA21", "HLT_2j45_gsc55_bmv2c1050_split_ht300_L1HT190-J15s5.ETA21"}, RunNumber2018, INT_MAX));
        break;

    case JetAll:
        // 2015
        list.emplace_back(RunInfo({"HLT_j360"}, 0, RunNumber2016));
        list.emplace_back(RunInfo({"HLT_3j175", "HLT_4j85", "HLT_5j60", "HLT_6j45", "HLT_7j45"}, 0, RunNumber2016));
        // 2016
        list.emplace_back(RunInfo({"HLT_j340"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_j380"}, RunNumber2016BStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_3j175"}, RunNumber2016, RunNumber2016FStart));
        list.emplace_back(RunInfo({"HLT_3j200"}, RunNumber2016FStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_4j85", "HLT_5j55", "HLT_6j45"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_4j100", "HLT_5j70_L14J15", "HLT_6j60"}, RunNumber2016BStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_7j45"}, RunNumber2016, RunNumber2016D4Start));
        list.emplace_back(RunInfo({"HLT_7j45_L14J15"}, RunNumber2016D4Start, RunNumber2017));
        // 2017
        list.emplace_back(RunInfo({"HLT_j450"}, RunNumber2017, RunNumber2017CStart));
        list.emplace_back(RunInfo({"HLT_j420"}, RunNumber2017CStart, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_j225_gsc440_boffperf_split"}, RunNumber2017, RunNumber2017CStart));
        list.emplace_back(RunInfo({"HLT_j225_gsc420_boffperf_split"}, RunNumber2017CStart, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_4j120", "HLT_7j45_L14J150ETA25"}, RunNumber2017, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_4j60_gsc115_boffperf_split", "HLT_6j50_gsc70_boffperf_split", "HLT_6j50_gsc70_boffperf_split_L14J150ETA25", "HLT_7j25_gsc45_boffperf_split_L14J20", "HLT_7j25_gsc45_boffperf_split_L14J150ETA25"}, RunNumber2017, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_3j225", "HLT_5j90", "HLT_5j90_L14J150ETA25", "HLT_6j70", "HLT_7j45_L14J20"}, RunNumber2017, RunNumber2017CStart));
        list.emplace_back(RunInfo({"HLT_3j200", "HLT_5j85_L14J15", "HLT_6j70_L14J15", "HLT_7j45_L14J15"}, RunNumber2017CStart, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_5j60_gsc90_boffperf_split", "HLT_5j60_gsc90_boffperf_split_L14J150ETA25"}, RunNumber2017, RunNumber2017CStart));
        list.emplace_back(RunInfo({"HLT_5j60_gsc85_boffperf_split", "HLT_5j60_gsc85_boffperf_split_L14J150ETA25"}, RunNumber2017CStart, RunNumber2018));
        // 2018
        list.emplace_back(RunInfo({"HLT_j420"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_j225_gsc420_boffperf_split"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_3j200", "HLT_4j120", "HLT_5j85_L14J15", "HLT_6j70_L14J15", "HLT_7j45_L14J15"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_4j85_gsc115_boffperf_split", "HLT_5j60_gsc85_boffperf_split_L14J15", "HLT_6j50_gsc70_boffperf_split_L14J15", "HLT_7j35_gsc45_boffperf_split_L14J15"}, RunNumber2018, INT_MAX));
        break;

    case JetLooseOnly:
        // 2015
        list.emplace_back(RunInfo({"HLT_j360"}, 0, RunNumber2016));
        list.emplace_back(RunInfo({"HLT_3j175", "HLT_4j85", "HLT_5j60", "HLT_6j45", "HLT_7j45"}, 0, RunNumber2016));
        // 2016
        list.emplace_back(RunInfo({"HLT_j340"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_j380"}, RunNumber2016BStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_3j175"}, RunNumber2016, RunNumber2016FStart));
        list.emplace_back(RunInfo({"HLT_3j200"}, RunNumber2016FStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_4j85", "HLT_5j55", "HLT_6j45"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_4j100", "HLT_5j70_L14J15", "HLT_6j60"}, RunNumber2016BStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_7j45"}, RunNumber2016, RunNumber2016D4Start));
        list.emplace_back(RunInfo({"HLT_7j45_L14J15"}, RunNumber2016D4Start, RunNumber2017));
        // 2017
        list.emplace_back(RunInfo({"HLT_j450"}, RunNumber2017, RunNumber2017CStart));
        list.emplace_back(RunInfo({"HLT_j420"}, RunNumber2017CStart, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_4j120", "HLT_7j45_L14J150ETA25"}, RunNumber2017, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_3j225", "HLT_5j90", "HLT_5j90_L14J150ETA25", "HLT_6j70", "HLT_7j45_L14J20"}, RunNumber2017, RunNumber2017CStart));
        list.emplace_back(RunInfo({"HLT_3j200", "HLT_5j85_L14J15", "HLT_6j70_L14J15", "HLT_7j45_L14J15"}, RunNumber2017CStart, RunNumber2018));
        // 2018
        list.emplace_back(RunInfo({"HLT_j420"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_j225_gsc420_boffperf_split"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_3j200", "HLT_4j120", "HLT_5j85_L14J15", "HLT_6j70_L14J15", "HLT_7j45_L14J15"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_4j85_gsc115_boffperf_split", "HLT_5j60_gsc85_boffperf_split_L14J15", "HLT_6j50_gsc70_boffperf_split_L14J15", "HLT_7j35_gsc45_boffperf_split_L14J15"}, RunNumber2018, INT_MAX));
        break;

    case BJetAll:
        // 2015
        list.emplace_back(RunInfo({"HLT_j225_bloose", "HLT_j150_bmedium_j50_bmedium"}, 0, RunNumber2016));
        list.emplace_back(RunInfo({"HLT_2j35_btight_2j35_L13J25.0ETA23", "HLT_2j45_bmedium_2j45_L13J25.0ETA23"}, 0, RunNumber2016));
        list.emplace_back(RunInfo({"HLT_j65_btight_3j65_L13J25.0ETA23", "HLT_j70_bmedium_3j70_L13J25.0ETA23", "HLT_j100_2j55_bmedium"}, 0, RunNumber2016));
        // 2016
        list.emplace_back(RunInfo({"HLT_j175_bmv2c2040_split"}, RunNumber2016, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_j225_bmv2c2060_split", "HLT_j275_bmv2c2070_split", "HLT_j300_bmv2c2077_split", "HLT_j360_bmv2c2085_split"}, RunNumber2016D4Start, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_j65_bmv2c2070_split_3j65_L14J15"}, RunNumber2016, RunNumber2016D4Start));
        list.emplace_back(RunInfo({"HLT_j75_bmv2c2070_split_3j75_L14J15.0ETA25"}, RunNumber2016D4Start, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_j100_2j55_bmv2c2077_split"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_j100_2j55_bmv2c2060_split"}, RunNumber2016BStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_j150_bmv2c2077_split_j50_bmv2c2077_split", "HLT_2j35_bmv2c2060_split_2j35_L14J15.0ETA25"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_j150_bmv2c2060_split_j50_bmv2c2060_split", "HLT_2j35_bmv2c2060_split_2j35_L14J15.0ETA25"}, RunNumber2016BStart, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_2j45_bmv2c2077_split_3j45_L14J15.0ETA25"}, RunNumber2016D4Start, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_j55_bmv2c2060_split_ht500_L14J15"}, RunNumber2016, RunNumber2017));
        list.emplace_back(RunInfo({"HLT_2j55_bmv2c2070_split_ht300_L14J15"}, RunNumber2016, RunNumber2016BStart));
        list.emplace_back(RunInfo({"HLT_2j55_bmv2c2060_split_ht300_L14J15"}, RunNumber2016BStart, RunNumber2017));
        // 2017
        list.emplace_back(RunInfo({"HLT_j225_gsc275_bmv2c1070_split", "HLT_j225_gsc300_bmv2c1077_split", "HLT_j225_gsc360_bmv2c1085_split"}, RunNumber2017B2Start, RunNumber2017B8Start));
        list.emplace_back(RunInfo({"HLT_j225_gsc275_bmv2c1060_split", "HLT_j225_gsc300_bmv2c1070_split", "HLT_j225_gsc360_bmv2c1077_split"}, RunNumber2017B8Start, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_j60_gsc85_bmv2c1050_split_3j60_gsc85_boffperf_split", "HLT_j35_gsc55_bmv2c1050_split_ht700_L1HT190-J15s5.ETA21", "HLT_2j35_gsc55_bmv2c1050_split_ht300_L1HT190-J15s5.ETA21", "HLT_2j35_gsc55_bmv2c1060_split_ht300_L1HT190-J15s5.ETA21"}, RunNumber2017, RunNumber2018));
        list.emplace_back(RunInfo({"HLT_j110_gsc150_boffperf_split_2j35_gsc55_bmv2c1077_split_L1J85_3J30", "HLT_j150_gsc175_bmv2c1070_split_j45_gsc60_bmv2c1070_split", "HLT_2j15_gsc35_bmv2c1050_split_2j15_gsc35_boffperf_split_L14J15.0ETA25", "HLT_2j15_gsc35_bmv2c1060_split_3j15_gsc35_boffperf_split"}, RunNumber2017B3Start, RunNumber2017B8Start));
        list.emplace_back(RunInfo({"HLT_j110_gsc150_boffperf_split_2j35_gsc55_bmv2c1070_split_L1J85_3J30", "HLT_j150_gsc175_bmv2c1060_split_j45_gsc60_bmv2c1060_split", "HLT_2j15_gsc35_bmv2c1040_split_2j15_gsc35_boffperf_split_L14J15.0ETA25", "HLT_2j25_gsc45_bmv2c1060_split_3j25_gsc45_boffperf_split", "HLT_2j35_gsc55_bmv2c1060_split_2j35_gsc55_boffperf_split_L14J15.0ETA25"}, RunNumber2017B8Start, RunNumber2018));
        // 2018
        list.emplace_back(RunInfo({"HLT_j225_gsc275_bmv2c1060_split", "HLT_j225_gsc300_bmv2c1070_split", "HLT_j225_gsc360_bmv2c1077_split"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_j60_gsc85_bmv2c1050_split_3j60_gsc85_boffperf_split", "HLT_j110_gsc150_boffperf_split_2j45_gsc55_bmv2c1070_split_L1J85_3J30", "HLT_j150_gsc175_bmv2c1060_split_j45_gsc60_bmv2c1060_split"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_2j35_bmv2c1060_split_2j35_L14J15.0ETA25", "HLT_2j45_gsc55_bmv2c1060_split_2j45_gsc55_boffperf_split_L14J15.0ETA25", "HLT_2j35_bmv2c1060_split_3j35", "HLT_2j35_gsc45_bmv2c1060_split_3j35_gsc45_boffperf_split"}, RunNumber2018, INT_MAX));
        list.emplace_back(RunInfo({"HLT_j45_gsc55_bmv2c1050_split_ht700_L1HT190-J15s5.ETA21", "HLT_2j45_gsc55_bmv2c1050_split_ht300_L1HT190-J15s5.ETA21"}, RunNumber2018, INT_MAX));
        break;

    case Disabled:
        // no triggers
        break;

    case Unknown:
        throw RuntimeError("", InternalError::UndefinedBehaviour);
    }

    return list;
}

Type type(const std::string &trigger)
{
    if (trigger.starts_with("HLT_2e")) {
        return DiElectron;
    }
    if (trigger.starts_with("HLT_2mu")
        || (trigger.starts_with("HLT_mu") && trigger.find("_mu8noL1") != std::string::npos)) {
        return DiMuon;
    }
    if (trigger.starts_with("HLT_e") && trigger.find("_mu") != std::string::npos) {
        return DiLeptonElectronMuon;
    }
    if (trigger.starts_with("HLT_e")) {
        return SingleElectron;
    }
    if (trigger.starts_with("HLT_mu")) {
        return SingleMuon;
    }
    if (trigger.starts_with("HLT_tau") && trigger.find("_tau", trigger.find("_tau") + 1) != std::string::npos) {
        return DiTau;
    }
    if (trigger.starts_with("HLT_j") || trigger.starts_with("HLT_2j") || trigger.starts_with("HLT_3j") || trigger.starts_with("HLT_4j") || trigger.starts_with("HLT_5j") || trigger.starts_with("HLT_6j") || trigger.starts_with("HLT_7j")) {
        return Multijet;
    }

    return Unknown;
}

const RunInfo *find(const std::vector<RunInfo> &vector,
                    const std::string &trigger,
                    uint32_t runNumber)
{
    for (const RunInfo &t : vector) {
        if (!contains(t.triggers, trigger)) {
            continue;
        }

        if (t.min_run <= runNumber && runNumber < t.max_run) {
            return &t;
        }
    }

    return nullptr;
}

} // namespace TNAnalysis::Trigger
