#include "plot/Plot2D.h"

#include "common/Helpers.h"
#include "plot/PlotConstants.h"

#include <TCanvas.h>
#include <TH2.h>
#include <TStyle.h>

#include <cstdlib>
#include <string>
#include <vector>

namespace TNAnalysis
{

void draw2D(TCanvas *canvas,
            TH2 *hist,
            const std::vector<int> &palette,
            const std::string &plotMode,
            const std::string &Xtitle,
            const std::string &Ytitle,
            const std::string &Ztitle,
            bool logX,
            bool logY)
{
    gStyle->SetPaintTextFormat("1.2f");
    const int contours = static_cast<int>(palette.size());
    std::vector<int> paletteList = palette;
    gStyle->SetNumberContours(contours);
    gStyle->SetPalette(contours, paletteList.data());

    std::string plotModeFinal = plotMode;
    if (plotModeFinal.find("text") != std::string::npos) {
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        if (hist->GetNbinsX() > 15) {
            plotModeFinal = replaceAll(plotModeFinal, "text", "text85");
        }
        for (int i = 1; i <= hist->GetNbinsX(); i++) {
            for (int j = 1; j <= hist->GetNbinsY(); j++) {
                if (std::abs(hist->GetBinContent(i, j)) < 0.01) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                    hist->SetBinContent(i, j, 0);
                }
            }
        }
    }

    canvas->cd();
    canvas->SetTopMargin(0.13);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    canvas->SetRightMargin(0.2);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    canvas->SetLeftMargin(0.13);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    canvas->SetBottomMargin(0.13); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    if (!plotModeFinal.empty() || !Ztitle.empty()) {
        canvas->SetRightMargin(0.16); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    if (logX) {
        canvas->SetLogx();
    }
    if (logY) {
        canvas->SetLogy();
    }

    hist->SetXTitle(Xtitle.c_str());
    hist->SetYTitle(Ytitle.c_str());
    hist->SetZTitle(Ztitle.c_str());

    hist->GetXaxis()->SetLabelSize(0.032);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    hist->GetXaxis()->SetLabelOffset(0.003); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    hist->GetXaxis()->SetTitleSize(TEXT_SIZE);
    hist->GetXaxis()->SetTitleOffset(1.275); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    hist->GetYaxis()->SetLabelSize(0.032);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    hist->GetYaxis()->SetTitleSize(TEXT_SIZE);
    hist->GetYaxis()->SetTitleOffset(1.275); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    hist->GetZaxis()->SetLabelSize(0.032);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    hist->GetZaxis()->SetTitleSize(TEXT_SIZE);
    hist->GetZaxis()->SetTitleOffset(1.25); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    if (!plotModeFinal.empty()) {
        hist->Draw((plotModeFinal + " same").c_str());
    } else {
        hist->Draw("same");
    }
}

void draw2DCustomLabels(TH2 *hist,
                        const std::vector<double> &binEdgesX,
                        const std::vector<double> &binEdgesY)
{
    hist->GetXaxis()->SetNdivisions(hist->GetNbinsX(), false);
    hist->GetYaxis()->SetNdivisions(hist->GetNbinsY(), false);

    for (int i = 1; i <= hist->GetNbinsX() + 1; i++) {
        if (i == 1) {
            hist->GetXaxis()->ChangeLabel(i, -1, 0);
        } else {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            if (hist->GetNbinsX() > 20) {
                // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                hist->GetXaxis()->ChangeLabel(i, 90, -1, -1, -1, -1, std::to_string(static_cast<int>(binEdgesX[i - 1])).c_str());
            } else {
                // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                hist->GetXaxis()->ChangeLabel(i, 45, -1, 30, -1, -1, std::to_string(static_cast<int>(binEdgesX[i - 1])).c_str());
            }
        }
    }

    for (int j = 1; j <= hist->GetNbinsY() + 1; j++) {
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        hist->GetYaxis()->ChangeLabel(j, -1, -1, -1, -1, -1, std::to_string(static_cast<int>(binEdgesY[j - 1])).c_str());
    }
}

} // namespace TNAnalysis
