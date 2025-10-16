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
#include "common/errors/Exceptions.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/H1D.h"
#include "common/histograms/Helpers.h"
#include "common/histograms/Source.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "plot/Comparison.h"
#include "plot/Elements.h"
#include "plot/Plot.h"
#include "plot/Setup.h"

#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <THStack.h>

#include <docopt/docopt_value.h>

#include <gsl/span>

#include <cmath>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis plot fit results

Usage:
  tn_plot_fit <config> <inputFolder> <histFolder> <outputFolder> <type> [--no-pub]
  tn_plot_fit (-h | --help)
  tn_plot_fit --version

Options:

  -h --help             Show help screen.
     --version          Show version.
     --no-pub           Do not add publication label.
)";

std::unique_ptr<TGraphAsymmErrors> postprocessErrors(const json &data,
                                                     const std::string &type,
                                                     const TNAnalysis::Histograms::H1D &hist)
{
    const TNAnalysis::Histograms::Options options;

    const size_t nbins{hist.binEdges(options).size() - 1};
    auto graph = std::make_unique<TGraphAsymmErrors>(nbins);
    graph->SetTitle("Total SM");

    json sample = data["mc"];
    if (!sample.is_object()) {
        throw TNAnalysis::RuntimeError("sample+mc", TNAnalysis::ConfigError::ConfigurationLoadError);
    }
    json bins = sample[type];
    if (!bins.is_array()) {
        throw TNAnalysis::RuntimeError("bins+mc", TNAnalysis::ConfigError::ConfigurationLoadError);
    }

    for (size_t i = 0; i < nbins; i++) {
        const json &bin = bins[i + 1];
        if (!bin.is_array()) {
            throw TNAnalysis::RuntimeError("bins+value+mc", TNAnalysis::ConfigError::ConfigurationLoadError);
        }

        const double width = (hist.binEdges(options)[i + 1] - hist.binEdges(options)[i]) / 2;
        graph->SetPoint(static_cast<int>(i), hist.binEdges(options)[i] + width, bin[0].get<double>());
        graph->SetPointError(static_cast<int>(i), width, width, bin[1].get<double>(), bin[2].get<double>());
    }

    return graph;
}

} // namespace

int main(int argc, char **argv) // NOLINT(bugprone-exception-escape)
{
    namespace TN = TNAnalysis;

    std::string config;
    std::string inputFolder;
    std::string inputFolderHist;
    std::string outputFolder;
    std::string type;
    bool noPublicationLabel{false};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        inputFolder = args["<inputFolder>"].asString();
        inputFolderHist = args["<histFolder>"].asString();
        outputFolder = args["<outputFolder>"].asString();
        type = args["<type>"].asString();
        noPublicationLabel = args["--no-pub"].asBool();
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    TN::setupPlotting();

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(config, "", TN::Config::Fit);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

    const std::string jobLabel = configMgr->jobConfig()->label();
    if (noPublicationLabel) {
        configMgr->globalConfig()->setPublication(TN::Publication::NoLabel);
    }
    const TN::Publication::Type publication = configMgr->globalConfig()->publication();

    const TN::Histograms::Options options;
    TN::Histograms::Options optionsLine;
    optionsLine.lineOnly = true;
    const std::vector<TN::Histograms::H1D> &histograms = configMgr->jobConfig()->histograms1D({}, false, false, true);
    std::vector<TN::Histograms::Source> predictions = configMgr->jobConfig()->samples();
    std::vector<TN::Histograms::Source> signals = configMgr->jobConfig()->signals();
    const TN::Histograms::Source dataSource = TN::JobConfig::data();

    // Check for samples size
    if (predictions.empty() && signals.empty()) {
        return TN::returnError(TN::ConfigError::NoSamplesConfigured);
    }

    // Take first alternative
    std::string alternative;
    std::string alternativeSuffix;
    auto it = predictions.begin();
    while (it != predictions.end()) {
        if (!it->sample->alternativeTo.empty()) {
            it = predictions.erase(it);
        } else {
            it->sample->alternative = false;
            alternative = it->sample->id;
            alternativeSuffix = it->sample->alternativeSuffix;
            ++it;
        }
    }

    // Load signal samples if needed
    int status{};
    for (TN::Histograms::Source &source : signals) {
        TN::FS::openFiles(&source, inputFolderHist, false, false, &status);
    }
    if (status != 0) {
        return status;
    }

    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        if (configMgr->jobConfig()->channels().size() > 1 && v.channel == TN::LeptonChannel::DiLepton) {
            continue;
        }

        if (v.excluded || v.truthMatch) {
            continue;
        }

        std::string variationName = !configMgr->jobConfig()->exportId().empty() ? configMgr->jobConfig()->exportId() : configMgr->id();
        if (!v.name.empty()) {
            variationName += "_" + TN::replaceAll(v.name, "_nominal", "");
        }

        for (const TN::Histograms::H1D &hist : histograms) {
            if (hist.variation != &v) {
                continue;
            }

            if (!hist.systematics || !hist.exported) {
                continue;
            }

            const std::string plotBase = TN::Quantity::name(hist.quantity, hist.suffix);
            const std::string plotBaseNoLog = TN::replaceAll(plotBase, "_log", "");
            const std::string plotName = std::string(variationName).append("_").append(plotBase).append("_").append(type);
            std::cout << plotName << '\n';

            // Read a the JSON config file
            const std::string jsonFile = std::string(inputFolder).append("/").append(variationName).append("_").append(plotBaseNoLog).append(".json");
            std::ifstream i(jsonFile);
            if (!i.is_open()) {
                std::cerr << jsonFile << '\n';
                return TN::returnError(TN::ConfigError::ConfigurationLoadError);
            }

            json yields;
            try {
                i >> yields;
            } catch (...) {
                return TN::returnError(TN::ConfigError::ConfigurationLoadError);
            }

            if (!yields.is_object()) {
                return TN::returnError(TN::ConfigError::ConfigurationLoadError);
            }

            std::unique_ptr<TH1> data;
            std::vector<std::unique_ptr<TH1>> listBackground;
            std::unique_ptr<THStack> background;
            std::vector<std::unique_ptr<TH1>> listSignal;
            listSignal.reserve(signals.size());

            if (!configMgr->jobConfig()->blinded()) {
                data = hist.retrieveAndProcess(yields, dataSource, options, type);
            }

            background = std::make_unique<THStack>("stack", "");
            for (const TN::Histograms::Source &source : predictions) {
                if (source.sample->alternative) {
                    continue;
                }

                std::unique_ptr<TH1> tmp = hist.retrieveAndProcess(yields, source, options, type);

                if (tmp->Integral() == 0) {
                    continue;
                }

                background->Add(tmp.get());

                listBackground.emplace_back(std::move(tmp));
            }

            size_t c{};
            const std::string nominalTree(TN::Systematics::TreeNominal);
            for (const TN::Histograms::Source &source : signals) {
                if (!TN::contains(configMgr->jobConfig()->finalSignals(), source.sample->id)) {
                    continue;
                }
                listSignal.emplace_back(hist.retrieveAndProcess(source, optionsLine, nominalTree));
                listSignal.back()->SetLineColor(TN::LINE_COLORS[c]);
                listSignal.back()->SetLineWidth(3);
                listSignal.back()->SetLineStyle(source.sample->lineStyle);
                if (!source.sample->long_label.empty()) {
                    listSignal.back()->SetTitle(source.sample->long_label.c_str());
                }
                c++;
            }

            std::unique_ptr<TGraphAsymmErrors> uncertaintyBand = postprocessErrors(yields, type, hist);
            uncertaintyBand->SetFillStyle(TN::FillStyle::UncertaintyBand);
            uncertaintyBand->SetFillColor(TN::FillColor::UncertaintyBand);
            uncertaintyBand->SetLineColor(TN::FillLineColor::UncertaintyBand);
            uncertaintyBand->SetLineWidth(3);

            std::stringstream label1;
            std::stringstream label2;
            std::stringstream label3;
            if (!jobLabel.empty()) {
                label1 << jobLabel;
            }
            if (!v.label.empty() && v.label != jobLabel) {
                for (const char *multiplicity : {"(ll)", "(lll)", "(llll)"}) {
                    if (v.label.find(multiplicity) != std::string::npos) {
                        label2 << TN::replaceAll(v.label, multiplicity, "(" + TN::replaceAll(TN::LeptonChannel::latex_sign(v.channel, v.sign), "\\", "#") + ")");
                    }
                }
                if (label2.str().empty()) {
                    label2 << v.label;
                }
            }
            if (type == "pre") {
                label3 << "pre-fit";
            }

            // Helper containers
            std::unordered_map<std::string, std::unique_ptr<THStack>> backgrounds;
            backgrounds.emplace("", std::move(background));
            std::unordered_map<std::string, std::unique_ptr<THStack>> backgroundsEmpty;
            backgroundsEmpty.emplace("", nullptr);
            std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> uncertaintyBands;
            uncertaintyBands.emplace("", std::move(uncertaintyBand));
            std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> expectedBands;
            expectedBands.emplace("", nullptr);

            // Make the plot
            std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            TN::drawComparison(hist, options, canvas, backgrounds, data, listSignal, uncertaintyBands, expectedBands, {""}, {{"", ""}}, TN::SignificancePlot::Disabled, TN::Quantity::title(hist.quantity, v.channel), "Events", configMgr->jobConfig()->ratioMin(), configMgr->jobConfig()->ratioMax());
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            TN::Coordinates mainLegend = TN::drawLegend(hist, canvas, publication, backgroundsEmpty, data, {}, uncertaintyBands, expectedBands, {""}, {{"", ""}}, 0.55);
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            TN::Coordinates bkgLegend = TN::drawLegend(hist, canvas, publication, backgrounds, nullptr, {}, expectedBands, expectedBands, {""}, {{"", ""}}, 0.735);
            TN::Coordinates labels = TN::drawLabels(hist.ratio, canvas.get(), publication, label1.str(), label2.str(), label3.str(), configMgr->globalConfig()->sqrtS());
            if (hist.legendSignalLeft) {
                // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                TN::drawLegendSignal(hist, canvas, listSignal, std::get<0>(labels), std::get<0>(labels) + (std::get<3>(bkgLegend) * 0.85F - std::get<0>(mainLegend)), std::get<1>(labels));
            } else {
                // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                TN::drawLegendSignal(hist, canvas, listSignal, std::get<0>(mainLegend), std::get<3>(bkgLegend) * 0.85F, std::get<1>(bkgLegend));
            }

            const std::string outName = std::string(outputFolder).append("/").append(plotName);
            canvas->SaveAs((outName + ".eps").c_str());
            canvas->SaveAs((outName + ".pdf").c_str());
            canvas->SaveAs((outName + ".png").c_str());

            if (type == "pre" || signals.empty()) {
                continue;
            }

            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            const double l = std::round(TN::LuminosityFull / 100) / 10;
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            const int s = static_cast<int>(std::round(configMgr->globalConfig()->sqrtS() * 1000));

            std::ofstream out;
            out.open(outName + ".yaml", std::ios::out | std::ios::trunc);

            // Write variation metadata
            out << "independent_variables:\n"
                << "- header: {name: '" << TN::Quantity::latex(hist.quantity) << "', units: GeV}\n"
                << "  values:\n";

            for (size_t i = 1; i < hist.binEdges(options).size(); i++) {
                out << "  - { low: " << hist.binEdges(options)[i - 1] << ", high: " << hist.binEdges(options)[i] << " }\n";
            }

            out << "dependent_variables:\n";
            if (!configMgr->jobConfig()->blinded()) {
                out << "- header: {name: Observed number of events per bin}\n"
                    << "  qualifiers:\n"
                    << "  - {name: SQRT(S), units: GeV, value: " << s << "}\n"
                    << "  - {name: LUMINOSITY, units: 'fb$^{-1}$', value: " << l << "}\n"
                    << "  values:\n";
                for (int i = 1; i <= data->GetNbinsX(); i++) {
                    out << "  - value: " << data->GetBinContent(i) << '\n';
                }
            }

            auto *totalMC = dynamic_cast<TH1 *>(backgrounds[""]->GetStack()->Last());
            out << "- header: {name: Expected number of background events per bin}\n"
                << "  qualifiers:\n"
                << "  - {name: SQRT(S), units: GeV, value: " << s << "}\n"
                << "  - {name: LUMINOSITY, units: 'fb$^{-1}$', value: " << l << "}\n"
                << "  values:\n";
            const auto EYhigh = gsl::span<double>(uncertaintyBands[""]->GetEYhigh(), uncertaintyBands[""]->GetN());
            const auto EYlow = gsl::span<double>(uncertaintyBands[""]->GetEYlow(), uncertaintyBands[""]->GetN());
            for (int i = 1; i <= totalMC->GetNbinsX(); i++) {
                out << "  - value: " << totalMC->GetBinContent(i) << '\n';
                if (totalMC->GetBinContent(i) > 0) {
                    out << "    errors:\n"
                        << "    - {asymerror: {plus: " << EYhigh[i - 1] << ", minus: " << -EYlow[i - 1] << "}}\n";
                }
            }

            for (std::unique_ptr<TH1> &hist : listSignal) {
                std::string title = hist->GetTitle();
                title = TN::replaceAll(title, "#pm", R"(\pm)");
                out << "- header: {name: 'Expected number of signal events per bin (" << title << ")'}\n"
                    << "  qualifiers:\n"
                    << "  - {name: SQRT(S), units: GeV, value: " << s << "}\n"
                    << "  - {name: LUMINOSITY, units: 'fb$^{-1}$', value: " << l << "}\n"
                    << "  values:\n";
                for (int i = 1; i <= hist->GetNbinsX(); i++) {
                    out << "  - value: " << hist->GetBinContent(i) << '\n';
                    if (hist->GetBinContent(i) > 0) {
                        out << "    errors:\n"
                            << "    - {symerror: " << hist->GetBinError(i) << "}\n";
                    }
                }
            }
        }
    }

    return 0;
}
