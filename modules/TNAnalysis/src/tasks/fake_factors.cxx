#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/ToolHelpers.h"
#include "common/Variation.h"
#include "common/enums/Colors.h"
#include "common/enums/Config.h"
#include "common/enums/Plotting.h"
#include "common/errors/ConfigError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/H3D.h"
#include "common/histograms/Source.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "plot/Elements.h"
#include "plot/Errors.h"
#include "plot/Plot.h"
#include "plot/Plot1D.h"
#include "plot/PlotConstants.h"
#include "plot/Setup.h"

#include <TAttMarker.h>
#include <TCanvas.h>
#include <TDirectory.h>
#include <TFile.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <TH3.h>

#include <docopt/docopt_value.h>

#include <gsl/span>

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis fake_factors

Usage:
  tn_fake_factors <config> <inputFolder> <outputBase> <outputPlots> [--no-pub]
  tn_fake_factors (-h | --help)
  tn_fake_factors --version

Options:
  -h --help        Show help screen.
     --version     Show version.
     --no-pub      Do not add publication label.
)";

constexpr double SYS_MC_SCALE_DOWN = 0.9;
constexpr double SYS_MC_SCALE_UP = 1.1;

constexpr float LEGEND_POSITION_PROJ = 0.65;
constexpr float LEGEND_POSITION_X = 0.60;
constexpr float LEGEND_POSITION_Y = 0.88;
} // namespace

int main(int argc, char **argv)
{
    namespace TN = TNAnalysis;

    std::string config;
    std::string inputFolder;
    std::string outputBase;
    std::string outputPlots;
    bool noPublicationLabel{false};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        inputFolder = args["<inputFolder>"].asString();
        outputBase = args["<outputBase>"].asString();
        outputPlots = args["<outputPlots>"].asString();
        noPublicationLabel = args["--no-pub"].asBool();
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    TN::setupPlotting();

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(config, "", TN::Config::Plot);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }
    if (noPublicationLabel) {
        configMgr->globalConfig()->setPublication(TN::Publication::NoLabel);
    }

    const std::vector<TN::LeptonChannel::Type> &channels = configMgr->jobConfig()->channels();
    std::vector<TN::Variation> variations = configMgr->jobConfig()->variations();
    const std::vector<TN::Histograms::H3D> &histogramsList = configMgr->jobConfig()->histograms3D();
    std::vector<TN::Histograms::Source> predictions = configMgr->jobConfig()->samples();
    TN::Histograms::Source data = TN::JobConfig::data();

    if (channels.size() != 1 || (channels[0] != TN::LeptonChannel::SingleElectron && channels[0] != TN::LeptonChannel::SingleMuon)) {
        return TN::returnError(TN::ConfigError::IncorrectLeptonChannelSingleLepton);
    }

    if (configMgr->jobConfig()->exportId().empty()) {
        return TN::returnError(TN::ConfigError::ExportIdMissing);
    }

    int status{};
    TN::FS::openFiles(&data, inputFolder, false, false, &status);
    for (TN::Histograms::Source &source : predictions) {
        if (source.sample->id == "fakes") {
            continue;
        }
        TN::FS::openFiles(&source, inputFolder, false, false, &status);
    }
    if (status != 0) {
        return status;
    }

    // Specials
    variations.emplace_back("nominal_mc_up", TN::LeptonSign::AnySign, channels[0], "MC up 10 %");
    variations.emplace_back("nominal_mc_down", TN::LeptonSign::AnySign, channels[0], "MC down 10 %");

    // for projections
    std::vector<double> pEdges = histogramsList[0].binEdgesX;
    std::vector<double> etaEdges = histogramsList[0].binEdgesY;
    std::vector<double> metEdges = histogramsList[0].binEdgesZ;
    double max{0.4};                 // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    bool logX = pEdges.back() > 300; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    std::vector<std::unique_ptr<TH3>> fake_factors_vec;
    for (const TN::Variation &v : variations) {
        std::cout << "Doing variation: " << v.name << '\n';

        double scale = -1.0;
        if (v.name == TN::LeptonChannel::id(v.channel) + "_nominal_mc_up") {
            scale = -SYS_MC_SCALE_UP;
        } else if (v.name == TN::LeptonChannel::id(v.channel) + "_nominal_mc_down") {
            scale = -SYS_MC_SCALE_DOWN;
        }

        std::unique_ptr<TH3> tight;
        std::unique_ptr<TH3> strictlyloose;
        for (const TN::Histograms::H3D &hist : histogramsList) {
            if (!v.name.empty() && (v.name != hist.prefix && (v.name.find("nominal") == std::string::npos || hist.prefix != TN::LeptonChannel::id(v.channel) + "_nominal"))) {
                continue;
            }

            std::unique_ptr<TH3> tmp3D = std::unique_ptr<TH3>(dynamic_cast<TH3 *>(data.files.back()->Get<TH3>((std::string(TN::Systematics::TreeNominal) + "/hist/" + hist.name).c_str())->Clone((hist.name + v.name).c_str())));
            for (const TN::Histograms::Source &source : predictions) {
                if (source.sample->id == "fakes") {
                    continue;
                }
                TH3 *tmp = source.files.back()->Get<TH3>((std::string(TN::Systematics::TreeNominal) + "/hist/" + hist.name).c_str());
                tmp3D->Add(tmp, scale);
            }

            if (hist.name.find("tight") != std::string::npos) {
                tight = std::move(tmp3D);
            } else if (hist.name.find("strictly") != std::string::npos) {
                strictlyloose = std::move(tmp3D);
            }
        }

        // Output
        std::unique_ptr<TFile> out = TN::FS::createFile(outputBase + "/fake_factors_" + v.name + ".root", false, &status);
        if (status != 0) {
            return status;
        }

        //****************************************************************
        // Do smart rebinning
        if (v.name == TN::LeptonChannel::id(v.channel) + "_nominal") {
            if (TN::equidistantScale(histogramsList[0].binEdgesX)) {
                double maxError = configMgr->jobConfig()->fakesMaxError();

                const std::unique_ptr<TH3> &h0 = tight;
                const std::unique_ptr<TH3> &h1 = strictlyloose;

                std::vector<double> pEdgesOld = histogramsList[0].binEdgesXOrig;
                std::vector<double> pEdgesNew;
                pEdgesNew.push_back(pEdgesOld[0]);

                int i = 1;
                while (i <= h1->GetNbinsX()) {
                    int i_new = i;
                    bool removeLast = false;

                    for (int j = 1; j <= h1->GetNbinsY(); j++) {
                        for (int k = 1; k <= h1->GetNbinsZ(); k++) {
                            int i_curr = i - 1;
                            double error{};

                            double c0{};
                            double c1{};
                            double e0sq{};
                            double e1sq{};

                            while (error > maxError || i_curr < i_new) {
                                i_curr++;

                                if (pEdgesOld[i_curr] >= 300) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                                    maxError = configMgr->jobConfig()->fakesMaxErrorHighPt();
                                }

                                if (i_curr > h1->GetNbinsX()) {
                                    i_curr = h1->GetNbinsX();
                                    removeLast = true;
                                    break;
                                }

                                c0 += h0->GetBinContent(i_curr, j, k);
                                c1 += h1->GetBinContent(i_curr, j, k);
                                const double c1sq = c1 * c1;
                                const double e0 = h0->GetBinError(i_curr, j, k);
                                e0sq += e0 * e0;
                                const double e1 = h1->GetBinError(i_curr, j, k);
                                e1sq += e1 * e1;

                                if (e1sq == 0) {
                                    error = 0;
                                } else {
                                    error = (e0sq * c1sq + e1sq * c0 * c0) / (c1sq * c1sq);
                                }
                            }

                            i_new = i_curr;
                        }
                    }

                    if (removeLast) {
                        pEdgesNew.pop_back();
                    }

                    pEdgesNew.push_back(pEdgesOld[i_new]);
                    i = i_new + 1;
                }

                bool first{true};
                for (const double a : pEdgesNew) {
                    if (!first) {
                        std::cout << ", ";
                    } else {
                        first = false;
                    }
                    std::cout << a;
                }
                std::cout << '\n';

                std::cout << pEdgesNew.size() << "/" << pEdges.size() << '\n';

                pEdges = pEdgesNew;
                logX = pEdges.back() > 300; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            }
        }

        //****************************************************************
        // rebinning
        const std::unique_ptr<TH3> tight_rebinned = TN::Histograms::H3D::rebin(tight.get(), pEdges, etaEdges, metEdges);
        const std::unique_ptr<TH3> strictlyloose_rebinned = TN::Histograms::H3D::rebin(strictlyloose.get(), pEdges, etaEdges, metEdges);

        //****************************************************************

        // Direct fake factor
        std::unique_ptr<TH3> result_direct_ff(dynamic_cast<TH3 *>(tight_rebinned->Clone("FF_direct")));
        result_direct_ff->Divide(strictlyloose_rebinned.get());
        for (int i = 1; i <= result_direct_ff->GetNbinsX(); i++) {
            for (int j = 1; j <= result_direct_ff->GetNbinsY(); j++) {
                for (int k = 1; k <= result_direct_ff->GetNbinsZ(); k++) {
                    if (v.channel == TN::LeptonChannel::SingleElectron && etaEdges[j - 1] == TN::ElCrackEtaMin) { // remove gap
                        result_direct_ff->SetBinContent(i, j, k, 0);
                        result_direct_ff->SetBinError(i, j, k, 0);
                    } else {
                        if (result_direct_ff->GetBinContent(i, j, k) < 0) {
                            result_direct_ff->SetBinContent(i, j, k, 0);
                        }
                        max = std::max(max, result_direct_ff->GetBinContent(i, j, k));
                    }
                }
            }
        }
        result_direct_ff->Write();

        std::vector<std::vector<std::unique_ptr<TH1>>> projections(metEdges.size() - 1);
        std::vector<std::vector<TH1 *>> projectionsRawPtr(metEdges.size() - 1);
        for (size_t k = 0; k < metEdges.size() - 1; k++) {
            std::stringstream output;
            std::stringstream label;
            output << outputPlots << "/" << v.name
                   << "_fake_factors_direct_projected_met_" << metEdges[k]
                   << ".eps";
            if (metEdges.size() > 2) {
                label << metEdges[k] << " GeV < "
                      << "E_{T}^{miss}";
                if (k + 1 != metEdges.size() - 1) {
                    label << " < " << metEdges[k + 1] << " GeV";
                }
            }

            const auto kb = static_cast<int>(k + 1);
            for (size_t i = 0; i < etaEdges.size() - 1; i++) {
                if (v.channel == TN::LeptonChannel::SingleElectron && etaEdges[i] == TN::ElCrackEtaMin) { // remove gap
                    continue;
                }

                const auto ib = static_cast<int>(i + 1);

                std::stringstream name;
                std::stringstream title;
                name << "projection_ff_direct_met_" << metEdges[k] << "_eta_" << etaEdges[i];
                title << etaEdges[i] << " < |"
                      << "#eta"
                      << "| < " << etaEdges[i + 1];

                projections[k].emplace_back(std::make_unique<TH1D>(name.str().c_str(), title.str().c_str(), pEdges.size() - 1, pEdges.data()));
                projectionsRawPtr[k].push_back(projections[k].back().get());
                projections[k].back()->SetYTitle(TN::Quantity::title(TN::Quantity::FakeFactorSpecial, v.channel).c_str());
                projections[k].back()->SetMinimum(0);
                projections[k].back()->SetMaximum(max * 1.4); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                for (int j = 1; j <= result_direct_ff->GetNbinsX(); j++) {
                    projections[k].back()->SetBinContent(j, std::max(result_direct_ff->GetBinContent(j, ib, kb), 0.));
                    projections[k].back()->SetBinError(j, std::max(result_direct_ff->GetBinError(j, ib, kb), 0.));
                }
                projections[k].back()->Write();
            }
            for (size_t i = 0; i < projections[k].size(); i++) {
                projections[k][i]->SetMarkerColor(TN::LINE_COLORS[i]);
                projections[k][i]->SetLineColor(TN::LINE_COLORS[i]);
            }

            std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
            TN::draw1D(canvas.get(),
                       projectionsRawPtr[k],
                       "",
                       TN::Ratio::Disabled,
                       TN::Quantity::title(TN::Quantity::Ptl1, v.channel),
                       TN::Quantity::title(TN::Quantity::FakeFactorSpecial, v.channel),
                       "Ratio",
                       TN::RATIO_DEFAULT_RANGE_MIN_LARGE,
                       TN::RATIO_DEFAULT_RANGE_MAX_LARGE,
                       logX,
                       false,
                       false);
            TN::drawLegend(canvas.get(), projectionsRawPtr[k], LEGEND_POSITION_PROJ);
            TN::drawLabels(TN::Ratio::Disabled,
                           canvas.get(),
                           configMgr->globalConfig()->publication(),
                           v.label,
                           label.str(),
                           "",
                           configMgr->globalConfig()->sqrtS());

            canvas->SaveAs(output.str().c_str());

            if (metEdges.size() > 2 && k == 0) {
                canvas->SaveAs((outputBase + "/fake_factors_" + v.name + ".pdf(").c_str());
            } else if (metEdges.size() > 2 && k == metEdges.size() - 2) {
                canvas->SaveAs((outputBase + "/fake_factors_" + v.name + ".pdf)").c_str());
            } else {
                canvas->SaveAs((outputBase + "/fake_factors_" + v.name + ".pdf").c_str());
            }
        }

        fake_factors_vec.emplace_back(dynamic_cast<TH3 *>(result_direct_ff->Clone(("FF_" + v.name).c_str())));

        out->Close();
    }

    // Output
    std::unique_ptr<TFile> out = TN::FS::createFile(outputBase + "/fake_factors_final.root", false, &status);
    if (status != 0) {
        return status;
    }

    TDirectory *outDirectory = out->mkdir(TN::LeptonChannel::id(channels[0]).c_str());
    outDirectory = outDirectory->mkdir(configMgr->jobConfig()->exportId().c_str());
    outDirectory->cd();

    std::unique_ptr<TH3> FF_final(dynamic_cast<TH3 *>(fake_factors_vec[0]->Clone("FF")));
    std::unique_ptr<TH3> FF_final_up(dynamic_cast<TH3 *>(fake_factors_vec[0]->Clone("FF_1up")));
    std::unique_ptr<TH3> FF_final_down(dynamic_cast<TH3 *>(fake_factors_vec[0]->Clone("FF_1down")));

    // Projections
    std::vector<std::vector<std::vector<std::unique_ptr<TH1>>>> projections(metEdges.size() - 1);
    std::vector<std::vector<std::vector<TH1 *>>> projectionsRawPtr(metEdges.size() - 1);
    for (size_t k = 0; k < metEdges.size() - 1; k++) {
        projections[k].resize(etaEdges.size() - 1);
        projectionsRawPtr[k].resize(etaEdges.size() - 1);

        const auto kb = static_cast<int>(k + 1);
        for (size_t i = 0; i < etaEdges.size() - 1; i++) {
            if (channels[0] == TN::LeptonChannel::SingleElectron && etaEdges[i] == TN::ElCrackEtaMin) { // remove gap
                continue;
            }

            std::stringstream plot;
            std::stringstream title;
            std::stringstream label;
            std::stringstream label2;
            plot << "fake_factors_final_projected_met_" << metEdges[k] << "_eta_" << etaEdges[i];
            std::string plotString = plot.str();
            const auto removed = std::ranges::remove(plotString, '.');
            plotString.erase(removed.begin(), removed.end());
            plot.str(plotString);
            if (!configMgr->jobConfig()->label().empty()) {
                title << configMgr->jobConfig()->label();
            }
            if (metEdges.size() > 2) {
                label << metEdges[k] << " GeV < "
                      << "E_{T}^{miss}";
                if (k + 1 != metEdges.size() - 1) {
                    label << " < " << metEdges[k + 1] << " GeV";
                }
                label2 << etaEdges[i] << " < |"
                       << "#eta"
                       << "| < " << etaEdges[i + 1];
            } else {
                label << etaEdges[i] << " < |"
                      << "#eta"
                      << "| < " << etaEdges[i + 1];
            }

            size_t color{};
            const auto ib = static_cast<int>(i + 1);
            for (size_t v = 0; v < variations.size(); v++) {
                std::vector<std::string> nameSplit = TN::stringSplit(variations[v].name, '_');
                std::string baseName = variations[v].name;
                if (nameSplit.size() > 2) {
                    const std::vector<std::string> baseSplit(nameSplit.begin(), nameSplit.end() - 1);
                    baseName = TN::stringJoin(baseSplit, "_");
                }

                std::stringstream name;
                name << "projection_ff_met_" << metEdges[k] << "_eta_" << etaEdges[i] << "_" << variations[v].name;

                projections[k][i].emplace_back(std::make_unique<TH1D>(name.str().c_str(), title.str().c_str(), pEdges.size() - 1, pEdges.data()));
                projectionsRawPtr[k][i].push_back(projections[k][i].back().get());
                projections[k][i].back()->SetTitle(variations[v].label.c_str());
                projections[k][i].back()->SetYTitle(TN::Quantity::title(TN::Quantity::FakeFactorSpecial, channels[0]).c_str());
                projections[k][i].back()->SetMinimum(0);
                projections[k][i].back()->SetMaximum(max * 1.4); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                if (variations[v].name.find("nominal") == std::string::npos) {
                    projections[k][i].back()->SetMarkerColor(TN::LINE_COLORS[color]);
                    if (v + 1 < variations.size() && variations[v + 1].name.find(baseName) == std::string::npos) {
                        color++;
                    }
                    if (variations[v - 1].name.starts_with(baseName)) {
                        projections[k][i][v - 1]->SetMarkerStyle(kFullTriangleUp);
                        projections[k][i].back()->SetMarkerStyle(kFullTriangleDown);
                    }
                } else if (variations[v].name == TN::LeptonChannel::id(variations[v].channel) + "_nominal_mc_up") {
                    projections[k][i].back()->SetMarkerStyle(kFullTriangleUp);
                } else if (variations[v].name == TN::LeptonChannel::id(variations[v].channel) + "_nominal_mc_down") {
                    projections[k][i].back()->SetMarkerStyle(kFullTriangleDown);
                }

                for (int j = 1; j <= fake_factors_vec[v]->GetNbinsX(); j++) {
                    projections[k][i].back()->SetBinContent(j, std::max(fake_factors_vec[v]->GetBinContent(j, ib, kb), 0.));
                    projections[k][i].back()->SetBinError(j, std::max(fake_factors_vec[v]->GetBinError(j, ib, kb), 0.));
                }
            }

            std::unique_ptr<TGraphAsymmErrors> uncertaintyBand = TN::createUncertaintyBand(projectionsRawPtr[k][i], "Stat. & Sys. Unc.", true);
            uncertaintyBand->SetFillStyle(TN::FillStyle::UncertaintyBandFull);
            uncertaintyBand->SetFillColor(TN::FillColor::UncertaintyBandFull);
            uncertaintyBand->SetLineColor(TN::FillLineColor::UncertaintyBandFull);

            std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
            TN::draw1DRatio(canvas.get(),
                            projectionsRawPtr[k][i],
                            uncertaintyBand.get(),
                            TN::Quantity::title(TN::Quantity::Ptl1, channels[0]),
                            TN::Quantity::title(TN::Quantity::FakeFactorSpecial, channels[0]),
                            "Ratio",
                            TN::RATIO_DEFAULT_RANGE_MIN_LARGE,
                            TN::RATIO_DEFAULT_RANGE_MAX_LARGE,
                            logX);
            TN::drawLegend(canvas.get(),
                           projectionsRawPtr[k][i],
                           TN::Legend::Points,
                           LEGEND_POSITION_X,
                           LEGEND_POSITION_Y,
                           1,
                           TN::Ratio::Normal,
                           false,
                           uncertaintyBand.get());
            TN::drawLabels(TN::Ratio::Normal,
                           canvas.get(),
                           configMgr->globalConfig()->publication(),
                           title.str(),
                           label.str(),
                           label2.str(),
                           configMgr->globalConfig()->sqrtS());

            canvas->SaveAs((outputPlots + "/" + plot.str() + ".eps").c_str());

            const bool multiple = metEdges.size() > 2 || etaEdges.size() > 2;
            if (multiple && (i + k) == 0) {
                canvas->SaveAs((outputBase + "/fake_factors_final.pdf(").c_str());
            } else if (multiple && (k * (etaEdges.size() - 1) + i) == ((etaEdges.size() - 1) * (metEdges.size() - 1) - 1)) {
                canvas->SaveAs((outputBase + "/fake_factors_final.pdf)").c_str());
            } else {
                canvas->SaveAs((outputBase + "/fake_factors_final.pdf").c_str());
            }

            const auto EYhigh = gsl::span<double>(uncertaintyBand->GetEYhigh(), uncertaintyBand->GetN());
            const auto EYlow = gsl::span<double>(uncertaintyBand->GetEYlow(), uncertaintyBand->GetN());

            for (int j = 1; j <= FF_final->GetNbinsX(); j++) {
                FF_final_up->SetBinContent(j, ib, kb, std::max(FF_final->GetBinContent(j, ib, kb) + EYhigh[j - 1], 0.));
                FF_final_down->SetBinContent(j, ib, kb, std::max(FF_final->GetBinContent(j, ib, kb) - EYlow[j - 1], 0.));
            }
        }
    }

    for (int k = 1; k <= FF_final->GetNbinsZ(); k++) {
        std::cout << std::fixed << std::setprecision(0) << '\n'
                  << "MET interval: " << metEdges[k - 1] << "-" << metEdges[k] << '\n'
                  << "      |  ";
        for (int j = 1; j <= FF_final->GetNbinsX(); j++) {
            if (pEdges[j - 1] < 10) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                std::cout << pEdges[j - 1] << "      ";
            } else if (pEdges[j - 1] < 100) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                std::cout << pEdges[j - 1] << "     ";
            } else {
                std::cout << pEdges[j - 1] << "    ";
            }
        }
        std::cout << '\n'
                  << "________";
        for (int j = 1; j <= FF_final->GetNbinsX(); j++) {
            std::cout << "_______";
        }
        std::cout << '\n';
        for (int i = 1; i <= FF_final->GetNbinsY(); i++) {
            std::cout << std::fixed << std::setprecision(2) << etaEdges[i - 1] << "  |  ";
            for (int j = 1; j <= FF_final->GetNbinsX(); j++) {
                std::cout << std::fixed << std::setprecision(3) << FF_final->GetBinContent(j, i, k) << "  ";
            }
            std::cout << '\n';
        }
    }

    FF_final->Write();
    FF_final_up->Write();
    FF_final_down->Write();

    out->Close();

    return 0;
}
