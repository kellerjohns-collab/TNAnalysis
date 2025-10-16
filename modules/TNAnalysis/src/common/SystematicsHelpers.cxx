#include "common/SystematicsHelpers.h"

#include "common/Constants.h"
#include "common/Helpers.h"
#include "common/Sample.h"
#include "common/enums/Systematics.h"

#include <TH1.h>
#include <TH2.h>
#include <THStack.h>
#include <TList.h>
#include <TObject.h>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <set>
#include <string>
#include <utility>

namespace TNAnalysis::Systematics
{

Info::Info(Type type_,
           std::string name_,
           Category category_,
           Summary summary_,
           SummaryTheory summaryTheory_,
           bool withoutSource_)
    : type(type_),
      summaryTheory(summaryTheory_),
      name(std::move(name_)),
      category(category_),
      withoutSource(withoutSource_)
{
    if (type == Theory) {
        tree = TreeNominal;
    } else {
        tree = name;
    }

    if (summary_ == OtherSummary) {
        summary = typeToSummary(type_);
    } else {
        summary = summary_;
    }

    if (name.starts_with("MET_SoftTrk_Reso")) {
        symmetrize = true;
        if (withoutSource) {
            name.append("__1down"); // fix naming
        } else {
            name.append("__1up"); // fix naming
        }
    }

    if (name.starts_with(OutTheoryGeneratorAMCatNLO)
        || name.starts_with(OutTheoryShoweringHerwig7)
        || name.starts_with(OutTheoryHdamp)
        || name.starts_with(OutTheoryPtHard)
        || name.starts_with(OutTheoryMadSpin)
        || name.starts_with(OutTheoryTopRecoil)
        || name.starts_with(OutTheoryDRDS)
        || name.starts_with(OutTheoryHeavyFlavourB)
        || name.starts_with(OutTheoryHeavyFlavourC)) {
        symmetrize = true;
        if (withoutSource) {
            name = replaceAll(name, "__1up", "__1down");
        }
    }

    if (name.find("PseudoData") != std::string::npos) {
        delta = true;
        deltaName = replaceAll(name, "_PseudoData", "");
    }

    if (type == StressTest) {
        symmetrize = true;
    }
}

bool hasJERPseudoData(const std::set<Info> &systematicsSet)
{
    return std::ranges::any_of(systematicsSet, [](const Info &sys) { return sys.name.find("PseudoData") != std::string::npos; });
}

bool isSignalTheory(const Info &sys)
{
    return sys.type == Theory && (sys.summary == TheorySignalSummary || sys.name.find("signal") != std::string::npos);
}

bool isEWKTheory(const Info &sys)
{
    return sys.type == Theory && isEWKTheory(sys.name);
}

bool isEWKTheory(const std::string &sys)
{
    return sys.find("SSEW") != std::string::npos;
}

bool isPDF4LHCTheory(const Info &sys)
{
    return sys.type == Theory && isPDF4LHCTheory(sys.name);
}

bool isPDF4LHCTheory(const std::string &sys)
{
    return sys.find("PDF9") != std::string::npos;
}

std::set<Info> filteredSet(const std::set<Info> &systematicsSetAll)
{
    std::set<Info> systematicsSetFiltered;
    // Pseudo data handling
    const bool pseudoData = hasJERPseudoData(systematicsSetAll);
    // Filtered list
    for (Info sys : systematicsSetAll) {
        if (pseudoData && sys.name.starts_with("JET_JER") && sys.name.find("PseudoData") == std::string::npos) {
            continue;
        }
        if (sys.name.starts_with("GEN")) {
            continue;
        }
        systematicsSetFiltered.insert(std::move(sys));
    }
    return systematicsSetFiltered;
}

std::set<Info> completeSet(const std::set<Info> &systematicsSetAll,
                           Type category,
                           bool silent)
{
    std::set<Info> systematicsSet;
    // Processed list
    for (Info sys : filteredSet(systematicsSetAll)) {
        if (sys.name == TreeNominal) {
            continue;
        }
        sys.name = replaceAll(sys.name, "__1up", "");
        sys.name = replaceAll(sys.name, "__1down", "");
        if (!sys.deltaName.empty()) {
            sys.deltaName = replaceAll(sys.deltaName, "__1up", "");
            sys.deltaName = replaceAll(sys.deltaName, "__1down", "");
        }
        systematicsSet.insert(std::move(sys));
    }

    if (!silent) {
        std::cout << "Systematics group: " << typeToString(category) << '\n';
        std::cout << "Systematics list:";
        for (const Info &sys : systematicsSet) {
            std::cout << " " << sys.name;
        }
        std::cout << '\n';
    }

    return systematicsSet;
}

std::string dataTree(const std::string &tree)
{
    if (tree != TreeNominal && tree.find("FAKES") == std::string::npos) {
        return std::string(TreeNominal);
    }
    return tree;
}

std::string sampleTree(const std::string &tree,
                       const Info &sys,
                       const Sample *sample)
{
    const std::string sampleId = sample->unfoldingSignal ? "signal" : sample->id;
    return sys.type == Theory && sys.name.find(sampleId) == std::string::npos ? std::string(TreeNominal) : tree;
}

std::string sampleTreeTruth(const std::string &tree,
                            const Info &sys,
                            const Sample *sample)
{
    if (sys.type == StressTest) {
        return tree;
    }

    if (sys.type != Theory) {
        return std::string(TreeNominal);
    }

    const std::string sampleId = sample->unfoldingSignal ? "signal" : sample->id;
    return sys.name.find(sampleId) == std::string::npos ? std::string(TreeNominal) : tree;
}

std::string sampleSuffix(const Info &sys,
                         const Sample *sample,
                         const std::string &suffix)
{
    return validTheorySys(sys, sample) ? suffix : "";
}

bool validTheorySys(const Info &sys,
                    const Sample *sample)
{
    const std::string sampleId = sample->unfoldingSignal ? "signal" : sample->id;
    return sys.type == Theory && sys.name.find(sampleId) != std::string::npos;
}

std::unique_ptr<TH1> pseudoData(TH1 *nominal)
{
    auto histNominalPseudoData = std::unique_ptr<TH1>(dynamic_cast<TH1 *>(nominal->Clone("total_pseudo")));
    histNominalPseudoData->SetTitle("Pseudo-data");
    for (int i = 1; i <= histNominalPseudoData->GetNbinsX(); i++) {
        histNominalPseudoData->SetBinError(i, std::sqrt(histNominalPseudoData->GetBinContent(i)));
    }
    return histNominalPseudoData;
}

std::unique_ptr<TH1> pseudoData(THStack *nominal)
{
    return pseudoData(dynamic_cast<TH1 *>(nominal->GetStack()->Last()));
}

std::unique_ptr<THStack> symmetrize(const THStack *nominal,
                                    const THStack *sys1up)
{
    auto stack = std::make_unique<THStack>("stack_1down", "");
    for (int i{}; i < nominal->GetHists()->GetSize(); i++) {
        auto *hist1up = dynamic_cast<TH1 *>(sys1up->GetHists()->At(i));
        auto *hist1down = dynamic_cast<TH1 *>(nominal->GetHists()->At(i)->Clone((std::string(nominal->GetHists()->At(i)->GetName()) + "_1down").c_str()));
        for (int j{}; j <= hist1down->GetNbinsX(); j++) {
            hist1down->SetBinContent(j, (hist1down->GetBinContent(j) * 2) - hist1up->GetBinContent(j));
            hist1down->SetBinError(j, hist1up->GetBinError(j));
        }
        stack->Add(hist1down);
        hist1down->SetBit(kCanDelete);
    }
    return stack;
}

std::unique_ptr<TH1> symmetrize(const TH1 *nominal,
                                const TH1 *sys1up)
{
    std::unique_ptr<TH1> output(dynamic_cast<TH1 *>(nominal->Clone((std::string(nominal->GetName()) + "_1down").c_str())));
    for (int i{}; i <= output->GetNbinsX(); i++) {
        output->SetBinContent(i, (nominal->GetBinContent(i) * 2) - sys1up->GetBinContent(i));
        output->SetBinError(i, sys1up->GetBinError(i));
    }
    return output;
}

std::unique_ptr<TH2> symmetrize(const TH2 *nominal,
                                const TH2 *sys1up)
{
    std::unique_ptr<TH2> output(dynamic_cast<TH2 *>(nominal->Clone((std::string(nominal->GetName()) + "_1down").c_str())));
    for (int i{}; i <= output->GetNbinsX(); i++) {
        for (int j{}; j <= output->GetNbinsY(); j++) {
            output->SetBinContent(i, j, (nominal->GetBinContent(i, j) * 2) - sys1up->GetBinContent(i, j));
            output->SetBinError(i, j, sys1up->GetBinError(i, j));
        }
    }
    return output;
}

std::unique_ptr<TH1> symmetrizeDelta(const TH1 *delta1up)
{
    std::unique_ptr<TH1> output(dynamic_cast<TH1 *>(delta1up->Clone((std::string(delta1up->GetName()) + "_1down").c_str())));
    for (int i{}; i <= output->GetNbinsX(); i++) {
        output->SetBinContent(i, -delta1up->GetBinContent(i));
        output->SetBinError(i, delta1up->GetBinError(i));
    }
    return output;
}

std::unique_ptr<TH2> symmetrizeDelta(const TH2 *delta1up)
{
    std::unique_ptr<TH2> output(dynamic_cast<TH2 *>(delta1up->Clone((std::string(delta1up->GetName()) + "_1down").c_str())));
    for (int i{}; i <= output->GetNbinsX(); i++) {
        for (int j{}; j <= output->GetNbinsY(); j++) {
            output->SetBinContent(i, j, -delta1up->GetBinContent(i, j));
            output->SetBinError(i, j, delta1up->GetBinError(i, j));
        }
    }
    return output;
}

std::unique_ptr<THStack> delta(const THStack *nominal,
                               const THStack *sysA,
                               const THStack *sysB)
{
    auto stack = std::make_unique<THStack>("stack_delta", "");
    for (int i{}; i < nominal->GetHists()->GetSize(); i++) {
        auto *histA = dynamic_cast<TH1 *>(sysA->GetHists()->At(i));
        auto *histB = dynamic_cast<TH1 *>(sysB->GetHists()->At(i));
        auto *hist = dynamic_cast<TH1 *>(nominal->GetHists()->At(i)->Clone(nominal->GetHists()->At(i)->GetName()));
        for (int j{}; j <= hist->GetNbinsX(); j++) {
            hist->SetBinContent(j, hist->GetBinContent(j) + histA->GetBinContent(j) - histB->GetBinContent(j));
        }
        stack->Add(hist);
        hist->SetBit(kCanDelete);
    }
    return stack;
}

std::unique_ptr<TH1> delta(const TH1 *nominal,
                           const TH1 *sysA,
                           const TH1 *sysB)
{
    std::unique_ptr<TH1> output(dynamic_cast<TH1 *>(nominal->Clone(nominal->GetName())));
    for (int i{}; i <= output->GetNbinsX(); i++) {
        output->SetBinContent(i, nominal->GetBinContent(i) + sysA->GetBinContent(i) - sysB->GetBinContent(i));
    }
    return output;
}

std::unique_ptr<TH2> delta(const TH2 *nominal,
                           const TH2 *sysA,
                           const TH2 *sysB)
{
    std::unique_ptr<TH2> output(dynamic_cast<TH2 *>(nominal->Clone(nominal->GetName())));
    for (int i{}; i <= output->GetNbinsX(); i++) {
        for (int j{}; j <= output->GetNbinsY(); j++) {
            output->SetBinContent(i, j, nominal->GetBinContent(i, j) + sysA->GetBinContent(i, j) - sysB->GetBinContent(i, j));
        }
    }
    return output;
}

} // namespace TNAnalysis::Systematics
