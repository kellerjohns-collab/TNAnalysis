#include "common/Constants.h"
#include "common/histograms/H2D.h"

#include <TH1.h>
#include <TH2.h>

#include <catch2/catch_test_macros.hpp>

#include <cstdlib>
#include <iostream>
#include <memory>
#include <vector>

namespace TNAnalysis
{

TEST_CASE("Rebinning", "[rebinning]")
{
    SECTION("TH2D Simple")
    {
        std::vector<double> binsXFull{0, 2, 4};       // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        std::vector<double> binsYFull{0, 1, 2, 3, 4}; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        std::vector<double> binsX{0, 4};              // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        std::vector<double> binsY{0, 2, 4};           // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

        auto matrixOrig = std::make_unique<TH2D>("matrix", "", binsXFull.size() - 1, binsXFull.data(), binsYFull.size() - 1, binsYFull.data());
        auto histX = std::make_unique<TH1D>("x", "", binsXFull.size() - 1, binsXFull.data());
        auto histY = std::make_unique<TH1D>("y", "", binsYFull.size() - 1, binsYFull.data());
        matrixOrig->Fill(0.5, 0.5, 1); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histX->Fill(0.5, 1);           // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histY->Fill(0.5, 1);           // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        matrixOrig->Fill(2.5, 2.5, 2); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histX->Fill(2.5, 2);           // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histY->Fill(2.5, 2);           // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        matrixOrig->Fill(-1, -1, 5);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histX->Fill(-1, 5);            // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histY->Fill(-1, 5);            // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        matrixOrig->Fill(10, 10, 10);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histX->Fill(10, 10);           // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histY->Fill(10, 10);           // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        matrixOrig->Fill(-1, 3.5, 5);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histX->Fill(-1, 5);            // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histY->Fill(3.5, 5);           // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        matrixOrig->Fill(1.5, 10, 10); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histX->Fill(1.5, 10);          // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        histY->Fill(10, 10);           // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

        const std::unique_ptr<TH2> matrix = Histograms::H2D::rebin(matrixOrig.get(), binsX, binsY);
        const auto recoMatched = std::unique_ptr<TH1>(histX->Rebin(static_cast<int>(binsX.size() - 1), "testX", binsX.data()));
        const auto truthMatched = std::unique_ptr<TH1>(histY->Rebin(static_cast<int>(binsY.size() - 1), "testY", binsY.data()));

        // validate rebinned matrix
        auto projectionXPlain = std::unique_ptr<TH1>(matrix->ProjectionX());
        auto projectionYPlain = std::unique_ptr<TH1>(matrix->ProjectionY());
        for (int i = 1; i <= matrix->GetNbinsX(); i++) {
            const double valueDiff = std::abs(projectionXPlain->GetBinContent(i) - recoMatched->GetBinContent(i)) / recoMatched->GetBinContent(i);
            const double errorDiff = std::abs(projectionXPlain->GetBinError(i) - recoMatched->GetBinError(i)) / recoMatched->GetBinError(i);
            if (valueDiff > EpsilonComparison || errorDiff > EpsilonComparison) {
                std::cerr << "Error: Reco bin " << i << "/" << matrix->GetNbinsX() << " of TEST does not match:"
                          << " " << projectionXPlain->GetBinContent(i) << " " << recoMatched->GetBinContent(i) << " " << valueDiff
                          << " " << projectionXPlain->GetBinError(i) << " " << recoMatched->GetBinError(i) << " " << errorDiff
                          << '\n';
                REQUIRE(false);
            }
        }

        for (int j = 1; j <= matrix->GetNbinsY(); j++) {
            const double valueDiff = std::abs(projectionYPlain->GetBinContent(j) - truthMatched->GetBinContent(j)) / truthMatched->GetBinContent(j);
            const double errorDiff = std::abs(projectionYPlain->GetBinError(j) - truthMatched->GetBinError(j)) / truthMatched->GetBinError(j);
            if (valueDiff > EpsilonComparison || errorDiff > EpsilonComparison) {
                std::cerr << "Error: Truth bin " << j << "/" << matrix->GetNbinsY() << " of TEST does not match:"
                          << " " << projectionYPlain->GetBinContent(j) << " " << truthMatched->GetBinContent(j) << " " << valueDiff
                          << " " << projectionYPlain->GetBinError(j) << " " << truthMatched->GetBinError(j) << " " << errorDiff
                          << '\n';
                REQUIRE(false);
            }
        }
    }
}

} // namespace TNAnalysis
