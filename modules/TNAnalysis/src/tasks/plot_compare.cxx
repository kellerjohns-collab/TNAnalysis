#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/ToolHelpers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Plotting.h"
#include "common/errors/ConfigError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/H1D.h"
#include "common/histograms/Helpers.h"
#include "common/histograms/Source.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "plot/Elements.h"
#include "plot/Plot.h"
#include "plot/Plot1D.h"
#include "plot/Setup.h"

#include <TCanvas.h>
#include <TH1.h>

#include <docopt/docopt_value.h>

#include <cstddef>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis plot_compare

Usage:
  tn_plot_compare <config> <inputFolder> <outputBase> <outputPlots>
  tn_plot_compare (-h | --help)
  tn_plot_compare --version

Options:
  -h --help             Show help screen.
     --version          Show version.
)";

constexpr float RATIO_MIN = 0.75;
constexpr float RATIO_MAX = 1.05;

constexpr float LEGEND_X = 0.6;
constexpr float LEGEND_Y = 0.88;
} // namespace

int main(int argc, char **argv)
{
    namespace TN = TNAnalysis;

    std::string config;
    std::string inputFolder;
    std::string outputBase;
    std::string outputPlots;

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        inputFolder = args["<inputFolder>"].asString();
        outputBase = args["<outputBase>"].asString();
        outputPlots = args["<outputPlots>"].asString();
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

    TN::Histograms::Options options;
    options.disableOverflow = configMgr->jobConfig()->disableOverflow();
    options.divideByBinWidth = configMgr->jobConfig()->divideByBinWidth();
    options.lineOnly = true;
    const std::vector<TN::Histograms::H1D> &histogramsList = configMgr->jobConfig()->histograms1D();
    std::vector<TN::Histograms::Source> sources = TN::joinWithMove(configMgr->jobConfig()->samples(), configMgr->jobConfig()->signals());

    const size_t total = histogramsList.size() / configMgr->jobConfig()->variations().size();

    int status{};
    for (TN::Histograms::Source &source : sources) {
        TN::FS::openFiles(&source, inputFolder, false, false, &status);
    }
    if (status != 0) {
        return status;
    }

    const std::string tree{TN::Systematics::TreeNominal};
    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        std::string vName = configMgr->id();
        if (!v.name.empty()) {
            vName += "_" + v.name;
        }

        unsigned int k = 0;
        size_t totalCurrent = total;
        for (const TN::Histograms::H1D &hist : histogramsList) {
            if (hist.variation != &v) {
                continue;
            }

            if (hist.fit) {
                totalCurrent--;
                continue;
            }

            std::vector<std::unique_ptr<TH1>> histList;
            std::vector<TH1 *> histListRawPtr;
            for (const TN::Histograms::Source &source : sources) {
                histList.emplace_back(hist.retrieveAndProcess(source, options, tree));
                histListRawPtr.push_back(histList.back().get());
            }

            std::stringstream label;
            if (!v.label.empty()) {
                for (const char *multiplicity : {"(ll)", "(lll)", "(llll)"}) {
                    if (v.label.find(multiplicity) != std::string::npos) {
                        label << TN::replaceAll(v.label, multiplicity, "(" + TN::replaceAll(TN::LeptonChannel::latex_sign(v.channel, v.sign), "\\", "#") + ")");
                    }
                }
            }

            std::unique_ptr<TCanvas> canvas = TN::createCanvas(TN::PlotSize::Square);
            TN::draw1D(canvas.get(), histListRawPtr, "hist", TN::Ratio::Normal, TN::Quantity::title(hist.quantity, v.channel), "Events", "Ratio", RATIO_MIN, RATIO_MAX, hist.logx, hist.logy);
            TN::drawLegend(canvas.get(), histListRawPtr, TN::Legend::Fill, LEGEND_X, LEGEND_Y, TN::Ratio::Normal);
            TN::drawLabels(TN::Ratio::Normal, canvas.get(), configMgr->globalConfig()->publication(), label.str(), "", "", configMgr->globalConfig()->sqrtS());

            const std::string plotName = std::string(outputPlots).append("/").append(hist.name);
            canvas->SaveAs((plotName + ".eps").c_str());

            const std::string baseName = std::string(outputBase).append("/").append(vName);
            if (total > 1 && k == 0) {
                canvas->SaveAs((baseName + ".pdf(").c_str());
            } else if (total > 1 && k == totalCurrent - 1) {
                canvas->SaveAs((baseName + ".pdf)").c_str());
            } else {
                canvas->SaveAs((baseName + ".pdf").c_str());
            }

            k++;
        }
    }

    return 0;
}
