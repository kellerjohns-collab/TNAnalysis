#ifndef TN_SYSTEMATICSHELPERS_
#define TN_SYSTEMATICSHELPERS_

#include "common/Constants.h"
#include "common/Sample.h"
#include "common/enums/Colors.h"
#include "common/enums/Systematics.h"

#include <TAttLine.h>
#include <TH1.h>
#include <TH2.h>
#include <THStack.h>

#include <cstdint>
#include <memory>
#include <ostream>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

namespace TNAnalysis::Systematics
{

struct Info {
    Info(Type type_,
         std::string name_,
         Category category_ = Generic,
         Summary summary_ = OtherSummary,
         SummaryTheory summaryTheory_ = TheoryOtherSummary,
         bool withoutSource_ = false);

    Type type;
    Summary summary;
    SummaryTheory summaryTheory;
    std::string name;
    std::string tree;
    Category category;
    bool symmetrize{};
    bool delta{};
    std::string deltaName;
    bool withoutSource{};

    bool operator<(const Info &i) const
    {
        if (type == Nominal && i.type != Nominal) {
            return "" < i.name;
        }

        if (i.type == Nominal && type != Nominal) {
            return name < "";
        }

        return name < i.name;
    }
};

struct TheoryInfo {
    explicit TheoryInfo(std::string name_);

    bool valid{false};
    Category category{Generic};
    std::string name;
    std::string tree{TreeTheory};
    bool nominalPDF{false};
    uint32_t id{};
    float mur{1.};
    float muf{1.};
    bool up{};
    bool alphaS{};

    bool operator<(const TheoryInfo &i) const;
};

std::ostream &operator<<(std::ostream &os, const TheoryInfo &i);

// Helpers
bool hasJERPseudoData(const std::set<Info> &systematicsSet);
bool isSignalTheory(const Info &sys);
bool isEWKTheory(const Info &sys);
bool isEWKTheory(const std::string &sys);
bool isPDF4LHCTheory(const Info &sys);
bool isPDF4LHCTheory(const std::string &sys);
std::set<Info> filteredSet(const std::set<Info> &systematicsSetAll);
std::set<Info> completeSet(const std::set<Info> &systematicsSetAll,
                           Type category,
                           bool silent = false);
std::string dataTree(const std::string &tree);
std::string sampleTree(const std::string &tree,
                       const Info &sys,
                       const Sample *sample);
std::string sampleTreeTruth(const std::string &tree,
                            const Info &sys,
                            const Sample *sample);
std::string sampleSuffix(const Info &sys,
                         const Sample *sample,
                         const std::string &suffix);
bool validTheorySys(const Info &sys,
                    const Sample *sample);

// Postprocessing
std::unique_ptr<TH1> pseudoData(TH1 *nominal);
std::unique_ptr<TH1> pseudoData(THStack *nominal);
std::unique_ptr<THStack> symmetrize(const THStack *nominal,
                                    const THStack *sys1up);
std::unique_ptr<TH1> symmetrize(const TH1 *nominal,
                                const TH1 *sys1up);
std::unique_ptr<TH2> symmetrize(const TH2 *nominal,
                                const TH2 *sys1up);
std::unique_ptr<TH1> symmetrizeDelta(const TH1 *delta1up);
std::unique_ptr<TH2> symmetrizeDelta(const TH2 *delta1up);

std::unique_ptr<THStack> delta(const THStack *nominal,
                               const THStack *sysA,
                               const THStack *sysB);
std::unique_ptr<TH1> delta(const TH1 *nominal,
                           const TH1 *sysA,
                           const TH1 *sysB);
std::unique_ptr<TH2> delta(const TH2 *nominal,
                           const TH2 *sysA,
                           const TH2 *sysB);

// Lists
const std::vector<Summary> summaryTypes{
    TotalSummary,
    ExpectedStatSummary,
    MCStatSummary,
    JESSummary,
    JERSummary,
    FTagEfficiencySummary,
    LeptonSummary,
    METPileUpSummary,
    FakeFactorsSummary,
    TheoryBackgroundSummary,
    TheorySignalSummary,
    WMassVarSummary,
};

const std::vector<Summary> summaryTypesUnfolded{
    TotalSummary,
    DataStatSummary,
    MCStatSummary,
    JESSummary,
    JERSummary,
    FTagEfficiencySummary,
    LeptonSummary,
    METPileUpSummary,
    FakeFactorsSummary,
    TheoryBackgroundSummary,
    TheorySignalSummary,
    WMassVarSummary,
};

const std::vector<Summary> summaryTypesGrouped{
    MCStatSummary,
    DataStatSummary,
    DetectorSummary,
    TheoryBackgroundSummary,
    TheorySignalSummary,
};

const std::vector<Summary> summaryTypesDetector{
    JESSummary,
    JERSummary,
    FTagEfficiencySummary,
    LeptonSummary,
    METPileUpSummary,
    FakeFactorsSummary,
    WMassVarSummary,
};

const std::vector<SummaryTheory> summaryTypesTheory{
    TheoryTotalSummary,
    TheoryCrossSectionSummary,
    TheoryPDFSummary,
    TheoryScaleSummary,
    TheoryISRFSRSummary,
    TheoryHdampSummary,
    TheoryPtHardSummary,
    TheoryMadSpinSummary,
    TheoryTopRecoilSummary,
    TheoryMTopSummary,
    TheoryGeneratorSummary,
    TheoryShoweringSummary,
    TheoryHeavyFlavourSummary,
    TheoryDRDSSummary,
};

const std::unordered_map<Summary, int16_t> summaryColor{
    {TotalSummary, BaseColor::Black},
    {ExpectedStatSummary, BaseColor::Black},
    {DataStatSummary, BaseColor::Black},
    {MCStatSummary, BaseColor::Black},
    {JESSummary, BaseColor::Red},
    {JERSummary, BaseColor::Red},
    {FTagEfficiencySummary, BaseColor::Green},
    {LeptonSummary, BaseColor::Cyan},
    {METPileUpSummary, BaseColor::Orange},
    {FakeFactorsSummary, BaseColor::Orange},
    {TheoryBackgroundSummary, BaseColor::Magenta},
    {TheorySignalSummary, BaseColor::Blue},
    {WMassVarSummary, BaseColor::Yellow},
    {StressTestSummary, BaseColor::Red},
};

const std::unordered_map<Summary, int16_t> summaryColorGrouped{
    {MCStatSummary, Color::AltBlue},
    {DataStatSummary, Color::AltDeepBlue},
    {DetectorSummary, Color::AltPaleYellow},
    {TheoryBackgroundSummary, Color::AltDeepRed},
    {TheorySignalSummary, Color::AltRed},
};

const std::unordered_map<Summary, int16_t> summaryColorGroupedLine{
    {MCStatSummary, Color::AltBlueDarker},
    {DataStatSummary, Color::AltDeepBlueDarker},
    {DetectorSummary, Color::AltPaleYellowDarker},
    {TheoryBackgroundSummary, Color::AltDeepRedDarker},
    {TheorySignalSummary, Color::AltRedDarker},
};

const std::unordered_map<Summary, int16_t> summaryLine{
    {TotalSummary, kSolid},
    {ExpectedStatSummary, kDotted},
    {DataStatSummary, kDotted},
    {MCStatSummary, kDashed},
    {JESSummary, kSolid},
    {JERSummary, kDashed},
    {FTagEfficiencySummary, kSolid},
    {LeptonSummary, kSolid},
    {METPileUpSummary, kSolid},
    {FakeFactorsSummary, kDashed},
    {TheoryBackgroundSummary, kSolid},
    {TheorySignalSummary, kSolid},
    {WMassVarSummary, kSolid},
    {StressTestSummary, kSolid},
};

const std::unordered_map<SummaryTheory, int16_t> summaryColorTheory{
    {TheoryTotalSummary, BaseColor::Black},
    {TheoryCrossSectionSummary, BaseColor::Red},
    {TheoryPDFSummary, BaseColor::Orange},
    {TheoryScaleSummary, BaseColor::Green},
    {TheoryISRFSRSummary, BaseColor::Green},
    {TheoryHdampSummary, BaseColor::Magenta},
    {TheoryPtHardSummary, BaseColor::Magenta},
    {TheoryMadSpinSummary, BaseColor::Magenta},
    {TheoryTopRecoilSummary, BaseColor::Orange},
    {TheoryMTopSummary, BaseColor::Blue},
    {TheoryGeneratorSummary, BaseColor::Cyan},
    {TheoryShoweringSummary, BaseColor::Cyan},
    {TheoryHeavyFlavourSummary, BaseColor::Blue},
    {TheoryDRDSSummary, BaseColor::Red},
};

const std::unordered_map<SummaryTheory, int16_t> summaryLineTheory{
    {TheoryTotalSummary, kSolid},
    {TheoryCrossSectionSummary, kDashed},
    {TheoryPDFSummary, kSolid},
    {TheoryScaleSummary, kSolid},
    {TheoryISRFSRSummary, kDashed},
    {TheoryHdampSummary, kSolid},
    {TheoryPtHardSummary, kDashed},
    {TheoryMadSpinSummary, kDashed},
    {TheoryTopRecoilSummary, kDashed},
    {TheoryMTopSummary, kSolid},
    {TheoryGeneratorSummary, kDashed},
    {TheoryShoweringSummary, kSolid},
    {TheoryHeavyFlavourSummary, kDashed},
    {TheoryDRDSSummary, kSolid},
};

} // namespace TNAnalysis::Systematics

#endif // TN_SYSTEMATICSHELPERS_
