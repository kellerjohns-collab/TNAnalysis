#include "plot/PlotSpecial.h"

#include "common/Quantity.h"
#include "common/enums/Particles.h"

#include <TAxis.h>
#include <TH1.h>
#include <THStack.h>

#include <iostream>
#include <string>

namespace TNAnalysis
{

bool leptonClassificationPlot(Quantity::Type quantity,
                              THStack *stack)
{
    if (quantity != Quantity::LeptonClassification && quantity != Quantity::ElectronClassification && quantity != Quantity::MuonClassification) {
        return false;
    }

    stack->GetYaxis()->SetTitle("Events Fraction");

    TAxis *x = stack->GetXaxis();
    x->SetTitle("");
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    x->SetLabelSize(0.025);
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    x->SetLabelOffset(0.005);

    std::cout << Quantity::title(quantity) << '\n';
    auto *hist = dynamic_cast<TH1 *>(stack->GetStack()->Last());
    for (int i = 0; i < hist->GetNbinsX(); i++) {
        const std::string label = quantity == Quantity::LeptonClassification ? IFF::label(static_cast<IFF::Count>(i)) : IFF::label(static_cast<IFF::Type>(i));

        if (hist->GetBinContent(i + 1) != 0) {
            std::cout << " - " << label << ": " << hist->GetBinContent(i + 1) << '\n';
        }

        if (label != "ERROR") {
            x->SetBinLabel(i + 1, label.c_str());
        } else {
            x->SetBinLabel(i + 1, "");
        }
    }

    return true;
}

bool jetTruthClassificationPlot(Quantity::Type quantity,
                                THStack *stack)
{
    if (quantity != Quantity::JetTruthClassification && quantity != Quantity::BJetTruthClassification
        && quantity != Quantity::TruthLabelj1 && quantity != Quantity::TruthLabelj2 && quantity != Quantity::TruthLabelb1 && quantity != Quantity::TruthLabelb2 && quantity != Quantity::TruthLabelWj1 && quantity != Quantity::TruthLabelWj2
        && quantity != Quantity::TruthLabelMassblMax && quantity != Quantity::TruthLabelMassblMin && quantity != Quantity::TruthLabelTransverseMassblMax && quantity != Quantity::TruthLabelTransverseMassblMin) {
        return false;
    }

    stack->GetYaxis()->SetTitle("Events Fraction");

    TAxis *x = stack->GetXaxis();
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    x->SetLabelSize(0.04);
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    x->SetLabelOffset(0.005);

    std::cout << Quantity::title(quantity) << '\n';
    auto *hist = dynamic_cast<TH1 *>(stack->GetStack()->Last());
    for (int i = 0; i < hist->GetNbinsX(); i++) {
        const std::string label = JetTruthClassification::label(static_cast<JetTruthClassification::Type>(i));

        if (hist->GetBinContent(i + 1) != 0) {
            std::cout << " - " << label << ": " << hist->GetBinContent(i + 1) << '\n';
        }

        if (label != "ERROR") {
            x->SetBinLabel(i + 1, label.c_str());
        } else {
            x->SetBinLabel(i + 1, "");
        }
    }

    return true;
}

bool jetFlavourClassificationPlot(Quantity::Type quantity,
                                  THStack *stack)
{
    if (quantity != Quantity::JetFlavourClassification && quantity != Quantity::BJetFlavourClassification
        && quantity != Quantity::FlavourLabelj1 && quantity != Quantity::FlavourLabelj2 && quantity != Quantity::FlavourLabelb1 && quantity != Quantity::FlavourLabelb2
        && quantity != Quantity::FlavourLabelMassblMax && quantity != Quantity::FlavourLabelMassblMin && quantity != Quantity::FlavourLabelTransverseMassblMax && quantity != Quantity::FlavourLabelTransverseMassblMin) {
        return false;
    }

    stack->GetYaxis()->SetTitle("Events Fraction");

    TAxis *x = stack->GetXaxis();
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    x->SetLabelSize(0.04);
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    x->SetLabelOffset(0.005);

    std::cout << Quantity::title(quantity) << '\n';
    auto *hist = dynamic_cast<TH1 *>(stack->GetStack()->Last());
    for (int i = 0; i < hist->GetNbinsX(); i++) {
        const std::string label = JetFlavourClassification::label(static_cast<JetFlavourClassification::Type>(i));

        if (hist->GetBinContent(i + 1) != 0) {
            std::cout << " - " << label << ": " << hist->GetBinContent(i + 1) << '\n';
        }

        if (label != "ERROR") {
            x->SetBinLabel(i + 1, label.c_str());
        } else {
            x->SetBinLabel(i + 1, "");
        }
    }

    return true;
}

bool WWClassificationPlot(Quantity::Type quantity,
                          THStack *stack)
{
    if (quantity != Quantity::WWClassification) {
        return false;
    }

    stack->GetYaxis()->SetTitle("Events Fraction");

    TAxis *x = stack->GetXaxis();
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    x->SetLabelSize(0.04);
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    x->SetLabelOffset(0.005);

    std::cout << Quantity::title(quantity) << '\n';
    auto *hist = dynamic_cast<TH1 *>(stack->GetStack()->Last());
    for (int i = 0; i < hist->GetNbinsX(); i++) {
        const std::string label = WWClassification::label(static_cast<WWClassification::Type>(i));

        if (hist->GetBinContent(i + 1) != 0) {
            std::cout << " - " << label << ": " << hist->GetBinContent(i + 1) << '\n';
        }

        if (label != "ERROR") {
            x->SetBinLabel(i + 1, label.c_str());
        } else {
            x->SetBinLabel(i + 1, "");
        }
    }

    return true;
}

} // namespace TNAnalysis
