#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
#include "common/ToolHelpers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/errors/ConfigError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/H1D.h"
#include "common/histograms/H2D.h"
#include "common/histograms/Helpers.h"
#include "config/ConfigManager.h"
#include "config/JobConfig.h"
#include "fill/SampleInfoManager.h"

#include <TDirectory.h>
#include <TH1.h>
#include <TH2.h>

#include <docopt/docopt_value.h>

#include <filesystem>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis postprocess_cross_section

Usage:
  tn_postprocess_cross_section <config> <xsec> <sample> <metadataFile> <inputPath> <outputFile> [--truth] [--unfolding-signal]
  tn_postprocess_cross_section (-h | --help)
  tn_postprocess_cross_section --version

Options:
  -h --help                     Show help screen.
     --version                  Show version.
     --truth                    Truth tree postprocessing.
     --unfolding-signal         The input sample is an unfolding signal.
)";
} // namespace

int main(int argc, char **argv)
{
    namespace TN = TNAnalysis;

    std::string config;
    std::string xsec;
    std::string sample;
    std::string metadataFile;
    std::string inputPath;
    std::string outputFile;
    bool truth{};
    bool unfoldingSignal{};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        xsec = args["<xsec>"].asString();
        sample = args["<sample>"].asString();
        metadataFile = args["<metadataFile>"].asString();
        inputPath = args["<inputPath>"].asString();
        outputFile = args["<outputFile>"].asString();
        truth = args["--truth"].asBool();
        unfoldingSignal = args["--unfolding-signal"].asBool();
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(config, xsec, TN::Config::Fit);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

    const std::unordered_map<std::string, std::tuple<double, double, bool>> &crossSectionSys = configMgr->jobConfig()->crossSectionSys();
    auto it = crossSectionSys.find(sample);
    if (it == crossSectionSys.end()) {
        return 0;
    }

    const std::tuple<double, double, bool> &sysInfo = it->second;

    int status{};
    std::unique_ptr<TFile> inMetadata = TN::FS::openFile(metadataFile, &status);
    std::unique_ptr<TFile> outFile = TN::FS::createFile(outputFile, false, &status);
    if (status != 0) {
        return status;
    }

    // Correlate signal systematics
    std::string sysSuffix = sample;
    if (unfoldingSignal) {
        sysSuffix = "signal";
    }
    std::cout << "Sample: " << sample << '\n';
    std::cout << "Suffix: " << sysSuffix << '\n';

    // Sample info
    auto infoMgr = std::make_unique<TN::SampleInfoManager>(configMgr->xsections(), inMetadata.get(), true, sample);
    infoMgr->setTruth(truth);
    configMgr->jobConfig()->filterVariations(infoMgr.get());
    std::cout << "Variations:";
    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        std::cout << " " << v.name;
    }
    std::cout << '\n';

    // Now close the metadata file
    inMetadata->Close();
    inMetadata.reset();

    // Find inputs
    const std::vector<std::filesystem::path> files = TN::FS::findFiles(sample, inputPath);
    std::string fileName;
    for (const std::filesystem::path &file : files) {
        if (file.filename().string().find(".Nominal.") == std::string::npos) {
            continue;
        }

        fileName = file.string();
        std::cout << "Using file: " << file.filename() << '\n';
        break;
    }

    if (fileName.empty()) {
        return TN::returnError(TN::ConfigError::GenericConfigurationError);
    }

    const std::unique_ptr<TFile> file = TN::FS::openFile(fileName, &status);
    if (status != 0) {
        return status;
    }

    // Histograms
    TN::Histograms::Options options;
    options.disableOverflow = configMgr->jobConfig()->disableOverflow();
    const std::vector<TN::Histograms::H1D> &histograms1D = configMgr->jobConfig()->histograms1D({}, false, true, true);
    std::vector<TN::Histograms::H2D> histograms2D = configMgr->jobConfig()->histograms2D({}, false, true);
    if (!unfoldingSignal) {
        histograms2D.clear();
    }

    const std::string treeSys = std::string(TN::Systematics::OutTheoryCrossSection) + "_" + sysSuffix;
    const std::string treePrediction = std::string(TN::Systematics::OutTheoryCrossSectionPrediction) + "_" + sysSuffix;
    const std::string nominalTree(TN::Systematics::TreeNominal);

    TDirectory *histFolderSysUp = outFile->mkdir((treeSys + "__1up").c_str());
    histFolderSysUp = histFolderSysUp->mkdir("hist");
    TDirectory *histFolderPredictionUp = outFile->mkdir((treePrediction + "__1up").c_str());
    histFolderPredictionUp = histFolderPredictionUp->mkdir("hist");
    TDirectory *histFolderSysDown = outFile->mkdir((treeSys + "__1down").c_str());
    histFolderSysDown = histFolderSysDown->mkdir("hist");
    TDirectory *histFolderPredictionDown = outFile->mkdir((treePrediction + "__1down").c_str());
    histFolderPredictionDown = histFolderPredictionDown->mkdir("hist");

    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        std::cout << '\n'
                  << "  " << v.name << '\n';

        // 1D histograms
        for (const TN::Histograms::H1D &hist : histograms1D) {
            if (hist.variation != &v) {
                continue;
            }

            if (!hist.systematics || hist.logyAuto) {
                continue;
            }

            std::cout << "    " << hist.name << '\n';

            std::unique_ptr<TH1> hist1up = hist.retrieveAndProcess(file, options, nominalTree);
            hist1up->SetName(hist.name.c_str());
            hist1up->Scale(1.0 + std::get<0>(sysInfo));

            std::unique_ptr<TH1> hist1down = hist.retrieveAndProcess(file, options, nominalTree);
            hist1down->SetName(hist.name.c_str());
            hist1down->Scale(1.0 + std::get<1>(sysInfo));

            if (std::get<2>(sysInfo)) {
                histFolderSysDown->cd();
                hist1up->Write();

                histFolderSysUp->cd();
                hist1down->Write();
            } else {
                histFolderSysUp->cd();
                hist1up->Write();

                histFolderSysDown->cd();
                hist1down->Write();
            }

            histFolderPredictionUp->cd();
            hist1up->Write();

            histFolderPredictionDown->cd();
            hist1down->Write();
        }

        // 2D histograms
        for (const TN::Histograms::H2D &hist : histograms2D) {
            if (hist.variation != &v) {
                continue;
            }

            if (!hist.systematics) {
                continue;
            }

            std::cout << "    " << hist.name << '\n';

            std::unique_ptr<TH2> hist1up = hist.retrieveAndProcess(file, options, nominalTree);
            hist1up->SetName(hist.name.c_str());
            hist1up->Scale(1.0 + std::get<0>(sysInfo));

            std::unique_ptr<TH2> hist1down = hist.retrieveAndProcess(file, options, nominalTree);
            hist1down->SetName(hist.name.c_str());
            hist1down->Scale(1.0 + std::get<1>(sysInfo));

            if (std::get<2>(sysInfo)) {
                histFolderSysDown->cd();
                hist1up->Write();

                histFolderSysUp->cd();
                hist1down->Write();
            } else {
                histFolderSysUp->cd();
                hist1up->Write();

                histFolderSysDown->cd();
                hist1down->Write();
            }

            histFolderPredictionUp->cd();
            hist1up->Write();

            histFolderPredictionDown->cd();
            hist1down->Write();
        }
    }

    outFile->Close();

    return 0;
}
