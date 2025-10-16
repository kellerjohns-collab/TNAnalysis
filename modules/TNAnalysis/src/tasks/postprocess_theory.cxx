#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/SystematicsHelpers.h"
#include "common/ToolHelpers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Systematics.h"
#include "common/errors/ConfigError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/H1D.h"
#include "common/histograms/H2D.h"
#include "common/histograms/Helpers.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"
#include "plot/Errors.h"

#include <TDirectory.h>
#include <TGraphAsymmErrors.h>
#include <TH2.h>

#include <docopt/docopt_value.h>

#include <gsl/span>

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis postprocess_theory

Usage:
  tn_postprocess_theory <config> <xsec> <systematics> <sample> <metadataFile> <inputPath> <outputFile> [--truth] [--unfolding-signal] [--alternative]
  tn_postprocess_theory (-h | --help)
  tn_postprocess_theory --version

Options:
  -h --help                     Show help screen.
     --version                  Show version.
     --truth                    Truth tree postprocessing.
     --unfolding-signal         The input sample is an unfolding signal.
     --alternative              Alternative sample so only scale and PDF variation are used.
)";

} // namespace

int main(int argc, char **argv)
{
    namespace TN = TNAnalysis;
    namespace S = TNAnalysis::Systematics;

    std::string config;
    std::string xsec;
    S::Type systematics = S::Unknown;
    std::string sample;
    std::string metadataFile;
    std::string inputPath;
    std::string outputFile;
    bool truth{};
    bool unfoldingSignal{};
    bool alternative{};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        xsec = args["<xsec>"].asString();
        systematics = S::typeToEnum(args["<systematics>"].asString());
        sample = args["<sample>"].asString();
        metadataFile = args["<metadataFile>"].asString();
        inputPath = args["<inputPath>"].asString();
        outputFile = args["<outputFile>"].asString();
        truth = args["--truth"].asBool();
        unfoldingSignal = args["--unfolding-signal"].asBool();
        alternative = args["--alternative"].asBool();
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    if (systematics != S::Theory) {
        return TN::returnError(TN::ConfigError::IncorrectSystematicsTheory);
    }

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(config, xsec, TN::Config::Fit);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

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
    if (alternative) {
        std::cout << "Processing sample as an alternative sample\n";
    }

    // Sample info
    auto infoMgr = std::make_unique<TN::SampleInfoManager>(configMgr->xsections(), inMetadata.get(), true, sample);
    infoMgr->setTruth(truth);
    configMgr->jobConfig()->filterVariations(infoMgr.get());
    std::cout << "Variations:";
    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        std::cout << " " << v.name;
    }
    std::cout << '\n';

    // Initialize systematics
    auto sysMgr = std::make_unique<TN::SystematicsManager>(configMgr.get(), systematics, inMetadata.get(), sample, false);

    // Now close the metadata file
    inMetadata->Close();
    inMetadata.reset();

    // Find inputs
    const std::vector<std::filesystem::path> files = TN::FS::findTheory(sample, inputPath);
    std::unordered_map<std::string, std::unique_ptr<TFile>> fileMap;
    std::cout << "Using files:\n";
    for (const std::filesystem::path &file : files) {
        // special handling of DR/DS
        if (file.filename().string().find(sample) == std::string::npos && file.filename().string().find("fast") == std::string::npos) {
            std::string tree = std::string(S::TreeTheory);
            if (file.filename().string().find("DR_dyn") != std::string::npos) {
                tree = std::string(S::TreeDRDyn);
            } else if (file.filename().string().find("DS_dyn") != std::string::npos) {
                tree = std::string(S::TreeDSDyn);
            } else if (file.filename().string().find("DR") != std::string::npos) {
                tree = std::string(S::TreeDR);
            } else if (file.filename().string().find("DS") != std::string::npos) {
                tree = std::string(S::TreeDS);
            }
            auto [it, inserted] = fileMap.emplace(tree, TN::FS::openFile(file, &status));
            std::cout << "  " << it->first << " " << file.filename().string() << '\n';
        } else if (file.filename().string().find("HeavyFlavour") != std::string::npos) {
            auto [it, inserted] = fileMap.emplace(std::string(S::OutTheoryHeavyFlavourB) + "__1up", TN::FS::openFile(file, &status));
            std::cout << "  " << it->first << " " << file.filename().string() << '\n';
            auto [it2, inserted2] = fileMap.emplace(std::string(S::OutTheoryHeavyFlavourC) + "__1up", TN::FS::openFile(file, &status));
            std::cout << "  " << it2->first << " " << file.filename().string() << '\n';
        } else {
            const std::string id = TN::replaceAll(file.filename().string(), ".TempTheory.root", "");
            auto [it, inserted] = fileMap.emplace(sysMgr->setupTheory(id, false), TN::FS::openFile(file, &status));
            std::cout << "  " << it->first << " " << file.filename().string() << '\n';
        }
        if (status != 0) {
            return status;
        }
    }

    // Systematics info
    sysMgr->setupTheory(sample, false);
    std::string mainTree{S::TreeTheory};
    if (alternative && fileMap.size() == 1) {
        mainTree = fileMap.begin()->first;
        if (fileMap.begin()->second->GetDirectory(mainTree.c_str()) == nullptr) {
            mainTree = S::TreeTheory;
            fileMap.emplace(mainTree, TN::FS::openFile(fileMap.begin()->second->GetName(), &status));
            if (status != 0) {
                return status;
            }
        }
    }
    const std::string nominalFastTree{S::TreeFast};
    std::unordered_map<S::Category, std::string> sysMap;
    if (sysMgr->theorySplitScale()) {
        sysMap.emplace(S::TheoryScaleRenormalisation, S::OutTheoryScaleRenormalisation);
        sysMap.emplace(S::TheoryScaleFactorisation, S::OutTheoryScaleFactorisation);
    } else {
        sysMap.emplace(S::TheoryScaleCombined, S::OutTheoryScaleCombined);
    }
    if (configMgr->globalConfig()->usePDF4LHC()) {
        sysMap.emplace(S::TheoryPDF4LHCAlphaSVariation, S::OutTheoryPDF4LHCAlphaSVariation);
    } else {
        sysMap.emplace(S::TheoryPDFChoice, S::OutTheoryPDFChoice);
        sysMap.emplace(S::TheoryPDFAlphaSVariation, S::OutTheoryPDFAlphaSVariation);
    }
    if (!alternative) {
        sysMap.emplace(S::TheoryEWK, S::OutTheoryEWK);
        if (fileMap.size() > 1) {
            if (fileMap.contains(std::string(S::TreeHdamp))) {
                sysMap.emplace(S::TheoryISR, S::OutTheoryISR);
                sysMap.emplace(S::TheoryFSR, S::OutTheoryFSR);
                sysMap.emplace(S::TheoryHdamp, S::OutTheoryHdamp);
            }
            if (fileMap.contains(std::string(S::TreePtHard))) {
                sysMap.emplace(S::TheoryPtHard, S::OutTheoryPtHard);
            }
            if (fileMap.contains(std::string(S::TreeMadSpin))) {
                sysMap.emplace(S::TheoryMadSpin, S::OutTheoryMadSpin);
            }
            if (fileMap.contains(std::string(S::TreeTopRecoil))) {
                sysMap.emplace(S::TheoryTopRecoil, S::OutTheoryTopRecoil);
            }
            if (fileMap.contains(std::string(S::TreeAMCatNLO))) {
                sysMap.emplace(S::TheoryGeneratorAMCatNLO, S::OutTheoryGeneratorAMCatNLO);
            }
            if (fileMap.contains(std::string(S::TreeHerwig7))) {
                sysMap.emplace(S::TheoryShoweringHerwig7, S::OutTheoryShoweringHerwig7);
            }
            if (fileMap.contains(std::string(S::TreeMTop172)) && fileMap.contains(std::string(S::TreeMTop173))) {
                sysMap.emplace(S::TheoryMTop, S::OutTheoryMTop);
            }
            if (sysSuffix == "signal" && (sample.find("ttbar_enhanced") != std::string::npos || sample.find("Wt_DR_dyn") != std::string::npos)) {
                sysMap.emplace(S::TheoryDRDS, S::OutTheoryDRDS);
            }
            if (configMgr->globalConfig()->enableHeavyFlavourSys() && (sample.find("ttbar_enhanced") != std::string::npos || sample.find("Wt_DR_dyn") != std::string::npos)) {
                sysMap.emplace(S::TheoryHeavyFlavourB, S::OutTheoryHeavyFlavourB);
                sysMap.emplace(S::TheoryHeavyFlavourC, S::OutTheoryHeavyFlavourC);
            }
        }
    }
    // Helper strings
    const std::string treeHFB = std::string(S::OutTheoryHeavyFlavourB) + "__1up";
    const std::string treeHFC = std::string(S::OutTheoryHeavyFlavourC) + "__1up";

    std::cout << "Processing systematics:\n";
    for (const auto &[sys, tree] : sysMap) {
        std::cout << "  " << S::categoryToString(sys) << " " << tree << '\n';
    }
    std::cout << "Main tree: " << mainTree << '\n';
    std::cout << "Nominal weight: " << sysMgr->theoryNominalWeight() << '\n';
    if (sysMgr->theoryHasEWK()) {
        std::cout << "EWK nominal weight: " << sysMgr->theoryNominalWeightEWK() << '\n';
    }
    std::cout << '\n';

    // Histograms
    TN::Histograms::Options options;
    options.disableOverflow = configMgr->jobConfig()->disableOverflow();
    const std::vector<TN::Histograms::H1D> &histograms1D = configMgr->jobConfig()->histograms1D({}, false, true, true);
    std::vector<TN::Histograms::H2D> histograms2D = configMgr->jobConfig()->histograms2D({}, false, true);
    if (!unfoldingSignal) {
        histograms2D.clear();
    }

    // Nominal histograms
    TDirectory *histFolderNominal = outFile->mkdir((std::string(S::OutTheoryNominal) + "_" + sysSuffix).c_str());
    histFolderNominal = histFolderNominal->mkdir("hist");
    histFolderNominal->cd();

    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        // 1D histograms
        for (const TN::Histograms::H1D &hist : histograms1D) {
            if (hist.variation != &v) {
                continue;
            }

            if (!hist.systematics || hist.logyAuto) {
                continue;
            }

            std::unique_ptr<TH1> nominalHist = hist.retrieveAndProcess(fileMap.at(mainTree), options, mainTree, sysMgr->theoryNominalWeight());
            nominalHist->SetName(hist.name.c_str());
            nominalHist->Write();
        }

        // 2D histograms
        for (const TN::Histograms::H2D &hist : histograms2D) {
            if (hist.variation != &v) {
                continue;
            }

            if (!hist.systematics) {
                continue;
            }

            const std::unique_ptr<TH2> nominalHist = hist.retrieveAndProcess(fileMap.at(mainTree), options, mainTree, sysMgr->theoryNominalWeight());
            nominalHist->Write();
        }
    }

    // Process systematics
    for (auto [sys, tree] : sysMap) {
        tree += "_" + sysSuffix;

        std::cout << '\n';
        std::cout << "Postprocessing theory: " << tree << '\n';

        if (sysMgr->getTheorySet(sys).empty()) {
            std::cout << "Nothing to do.\n";
            continue;
        }

        TDirectory *histFolderSpecial{};
        if (sys == S::TheoryPDF4LHCAlphaSVariation || sys == S::TheoryPDFAlphaSVariation || sys == S::TheoryEWK) {
            histFolderSpecial = outFile->mkdir(tree.c_str());
            histFolderSpecial = histFolderSpecial->mkdir("hist");
        }

        TDirectory *histFolderUp = outFile->mkdir((tree + "__1up").c_str());
        histFolderUp = histFolderUp->mkdir("hist");
        TDirectory *histFolderDown{};
        if (sys != S::TheoryGeneratorAMCatNLO && sys != S::TheoryShoweringHerwig7 && sys != S::TheoryHdamp && sys != S::TheoryPtHard && sys != S::TheoryMadSpin && sys != S::TheoryTopRecoil && sys != S::TheoryDRDS && sys != S::TheoryHeavyFlavourB && sys != S::TheoryHeavyFlavourC) {
            histFolderDown = outFile->mkdir((tree + "__1down").c_str());
            histFolderDown = histFolderDown->mkdir("hist");
        }

        for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
            // 1D histograms
            for (const TN::Histograms::H1D &hist : histograms1D) {
                if (hist.variation != &v) {
                    continue;
                }

                if (!hist.systematics || hist.logyAuto) {
                    continue;
                }

                std::vector<std::unique_ptr<TH1>> list;
                std::vector<TH1 *> listRawPtr;
                for (S::TheoryInfo theory : sysMgr->getTheorySet(sys)) {
                    if (fileMap.size() == 1) {
                        theory.tree = mainTree;
                    }
                    if ((theory.tree == S::TreeDR || theory.tree == S::TreeDRDyn || theory.tree == S::TreeDS || theory.tree == S::TreeDSDyn) && !fileMap.contains(theory.tree)) {
                        theory.tree = mainTree;
                    }
                    // TODO(tadej): temporary for missing Wt samples
                    if ((theory.tree == S::TreeMadSpin || theory.tree == S::TreeTopRecoil) && fileMap.at(theory.tree)->GetDirectory(theory.tree.c_str()) == nullptr) {
                        theory.tree = mainTree;
                    }
                    // TODO(tadej): temporary for HF uncertainty
                    if ((theory.tree == treeHFB || theory.tree == treeHFC) && fileMap.at(theory.tree)->GetDirectory(theory.tree.c_str()) == nullptr) {
                        theory.tree = mainTree;
                    }
                    std::cout << theory << " | tree: " << theory.tree << ", hist: " << hist.name << '\n';

                    if (sys == S::TheoryDRDS) {
                        list.emplace_back(hist.retrieveAndProcess(fileMap.at(theory.tree), options, mainTree));
                    } else if (theory.tree != mainTree && fileMap.contains(nominalFastTree)) {
                        std::unique_ptr<TH1> sysHist = hist.retrieveAndProcess(fileMap.at(theory.tree), options, theory.tree, theory.name);
                        const std::unique_ptr<TH1> nominalFast = hist.retrieveAndProcess(fileMap.at(nominalFastTree), options, nominalFastTree);
                        std::unique_ptr<TH1> final = hist.retrieveAndProcess(fileMap.at(mainTree), options, mainTree);
                        // Calculate scale factors
                        sysHist->Add(nominalFast.get(), -1);
                        // Produce final histogram
                        final->Add(sysHist.get());
                        // Save
                        list.emplace_back(std::move(final));
                    } else {
                        list.emplace_back(hist.retrieveAndProcess(fileMap.at(theory.tree), options, theory.tree, theory.name));
                    }

                    TH1 *h = list.back().get();
                    const std::string name = h->GetName();
                    std::string plainName = TN::stringSplit(name, "GEN").front();
                    if (*plainName.rbegin() == '_') {
                        plainName.resize(plainName.size() - 1);
                    }
                    if (sys == S::TheoryPDF4LHCAlphaSVariation || sys == S::TheoryPDFAlphaSVariation || sys == S::TheoryEWK) {
                        histFolderSpecial->cd();
                        if (sys == S::TheoryEWK && sample.find("multiboson") != std::string::npos) {
                            const std::unique_ptr<TH1> specialHist = hist.retrieveAndProcess(fileMap.at(mainTree), options, mainTree, "GEN_sample_diboson_Sherpa2211_MC");
                            h->Add(specialHist.get());
                        }
                        h->Write();
                    } else if (sys == S::TheoryGeneratorAMCatNLO || sys == S::TheoryShoweringHerwig7 || sys == S::TheoryHdamp || sys == S::TheoryPtHard || sys == S::TheoryMadSpin || sys == S::TheoryTopRecoil || sys == S::TheoryDRDS || sys == S::TheoryHeavyFlavourB || sys == S::TheoryHeavyFlavourC) {
                        histFolderUp->cd();
                        h->SetName(plainName.c_str());
                        h->SetTitle(plainName.c_str());
                        h->Write();
                    } else if (sys == S::TheoryScaleRenormalisation
                               || sys == S::TheoryScaleFactorisation
                               || sys == S::TheoryISR
                               || sys == S::TheoryFSR
                               || sys == S::TheoryMTop) {
                        if (theory.up) {
                            histFolderUp->cd();
                        } else if (histFolderDown != nullptr) {
                            histFolderDown->cd();
                        }
                        h->SetName(plainName.c_str());
                        h->SetTitle(plainName.c_str());
                        h->Write();
                    }

                    listRawPtr.push_back(h);
                }

                if (sys == S::TheoryPDF4LHCAlphaSVariation || sys == S::TheoryPDFAlphaSVariation
                    || sys == S::TheoryScaleRenormalisation || sys == S::TheoryScaleFactorisation
                    || sys == S::TheoryGeneratorAMCatNLO || sys == S::TheoryShoweringHerwig7
                    || sys == S::TheoryHdamp || sys == S::TheoryPtHard || sys == S::TheoryMadSpin || sys == S::TheoryTopRecoil
                    || sys == S::TheoryISR || sys == S::TheoryFSR
                    || sys == S::TheoryMTop
                    || sys == S::TheoryDRDS
                    || sys == S::TheoryHeavyFlavourB
                    || sys == S::TheoryHeavyFlavourC) {
                    continue;
                }

                std::unique_ptr<TH1> hup(dynamic_cast<TH1 *>(list.front()->Clone(TN::Quantity::name(hist.quantity, hist.suffix, hist.prefix).c_str())));
                std::unique_ptr<TH1> hdown(dynamic_cast<TH1 *>(list.front()->Clone(TN::Quantity::name(hist.quantity, hist.suffix, hist.prefix).c_str())));

                std::unique_ptr<TGraphAsymmErrors> uncertaintyBand = TN::createEnvelopeBand(listRawPtr);
                const auto EYhigh = gsl::span<double>(uncertaintyBand->GetEYhigh(), uncertaintyBand->GetN());
                const auto EYlow = gsl::span<double>(uncertaintyBand->GetEYlow(), uncertaintyBand->GetN());

                for (int i = 1; i <= hup->GetNbinsX(); i++) {
                    hup->SetBinContent(i, std::max(0., hup->GetBinContent(i) + EYhigh[i - 1]));
                    hdown->SetBinContent(i, std::max(0., hdown->GetBinContent(i) - EYlow[i - 1]));
                }

                histFolderUp->cd();
                hup->Write();

                if (histFolderDown != nullptr) {
                    histFolderDown->cd();
                }
                hdown->Write();
            }

            // 2D histograms
            for (const TN::Histograms::H2D &hist : histograms2D) {
                if (hist.variation != &v) {
                    continue;
                }

                if (!hist.systematics) {
                    continue;
                }

                std::vector<std::unique_ptr<TH2>> list;
                std::vector<TH2 *> listRawPtr;
                for (S::TheoryInfo theory : sysMgr->getTheorySet(sys)) {
                    if (fileMap.size() == 1) {
                        theory.tree = mainTree;
                    }
                    if ((theory.tree == S::TreeDR || theory.tree == S::TreeDRDyn || theory.tree == S::TreeDS || theory.tree == S::TreeDSDyn) && !fileMap.contains(theory.tree)) {
                        theory.tree = mainTree;
                    }
                    // TODO(tadej): temporary for missing Wt samples
                    if ((theory.tree == S::TreeMadSpin || theory.tree == S::TreeTopRecoil) && fileMap.at(theory.tree)->GetDirectory(theory.tree.c_str()) == nullptr) {
                        theory.tree = mainTree;
                    }
                    // TODO(tadej): temporary for HF uncertainty
                    if ((theory.tree == treeHFB || theory.tree == treeHFC) && fileMap.at(theory.tree)->GetDirectory(theory.tree.c_str()) == nullptr) {
                        theory.tree = mainTree;
                    }
                    std::cout << theory << " | tree: " << theory.tree << ", hist: " << hist.name << '\n';

                    if (sys == S::TheoryDRDS) {
                        list.emplace_back(hist.retrieveAndProcess(fileMap.at(theory.tree), options, mainTree));
                    } else if (theory.tree != mainTree && fileMap.contains(nominalFastTree)) {
                        std::unique_ptr<TH2> sysHist = hist.retrieveAndProcess(fileMap.at(theory.tree), options, theory.tree, theory.name);
                        const std::unique_ptr<TH2> nominalFast = hist.retrieveAndProcess(fileMap.at(nominalFastTree), options, nominalFastTree);
                        std::unique_ptr<TH2> final = hist.retrieveAndProcess(fileMap.at(mainTree), options, mainTree);
                        // Calculate scale factors
                        sysHist->Add(nominalFast.get(), -1);
                        // Produce final histogram
                        final->Add(sysHist.get());
                        // Save
                        list.emplace_back(std::move(final));
                    } else {
                        list.emplace_back(hist.retrieveAndProcess(fileMap.at(theory.tree), options, theory.tree, theory.name));
                    }

                    TH2 *h = list.back().get();
                    const std::string name = h->GetName();
                    std::string plainName = TN::stringSplit(name, "GEN").front();
                    if (*plainName.rbegin() == '_') {
                        plainName.resize(plainName.size() - 1);
                    }
                    if (sys == S::TheoryPDF4LHCAlphaSVariation || sys == S::TheoryPDFAlphaSVariation || sys == S::TheoryEWK) {
                        histFolderSpecial->cd();
                        if (sys == S::TheoryEWK && sample.find("multiboson") != std::string::npos) {
                            const std::unique_ptr<TH2> specialHist = hist.retrieveAndProcess(fileMap.at(mainTree), options, mainTree, "GEN_sample_diboson_Sherpa2211_MC");
                            h->Add(specialHist.get());
                        }
                        h->Write();
                    } else if (sys == S::TheoryGeneratorAMCatNLO || sys == S::TheoryShoweringHerwig7 || sys == S::TheoryHdamp || sys == S::TheoryPtHard || sys == S::TheoryMadSpin || sys == S::TheoryTopRecoil || sys == S::TheoryDRDS || sys == S::TheoryHeavyFlavourB || sys == S::TheoryHeavyFlavourC) {
                        histFolderUp->cd();
                        h->SetName(plainName.c_str());
                        h->SetTitle(plainName.c_str());
                        h->Write();
                    } else if (sys == S::TheoryScaleRenormalisation
                               || sys == S::TheoryScaleFactorisation
                               || sys == S::TheoryISR
                               || sys == S::TheoryFSR
                               || sys == S::TheoryMTop) {
                        if (theory.up) {
                            histFolderUp->cd();
                        } else if (histFolderDown != nullptr) {
                            histFolderDown->cd();
                        }
                        h->SetName(plainName.c_str());
                        h->SetTitle(plainName.c_str());
                        h->Write();
                    }

                    listRawPtr.push_back(h);
                }

                if (sys == S::TheoryPDF4LHCAlphaSVariation || sys == S::TheoryPDFAlphaSVariation
                    || sys == S::TheoryScaleRenormalisation || sys == S::TheoryScaleFactorisation
                    || sys == S::TheoryGeneratorAMCatNLO || sys == S::TheoryShoweringHerwig7
                    || sys == S::TheoryHdamp || sys == S::TheoryPtHard || sys == S::TheoryMadSpin || sys == S::TheoryTopRecoil
                    || sys == S::TheoryISR || sys == S::TheoryFSR
                    || sys == S::TheoryMTop
                    || sys == S::TheoryDRDS
                    || sys == S::TheoryHeavyFlavourB
                    || sys == S::TheoryHeavyFlavourC) {
                    continue;
                }

                std::unique_ptr<TH2> hup(dynamic_cast<TH2 *>(list.front()->Clone(TN::Quantity::name(hist.quantityX, hist.quantityY, hist.suffix, hist.prefix).c_str())));
                std::unique_ptr<TH2> hdown(dynamic_cast<TH2 *>(list.front()->Clone(TN::Quantity::name(hist.quantityX, hist.quantityY, hist.suffix, hist.prefix).c_str())));

                auto [envelopeDown, envelopeUp] = TN::createEnvelopeBand(listRawPtr);
                for (int i = 1; i <= hup->GetNbinsX(); i++) {
                    for (int j = 1; j <= hup->GetNbinsY(); j++) {
                        hup->SetBinContent(i, j, std::max(0., envelopeUp->GetBinContent(i, j)));
                        hdown->SetBinContent(i, j, std::max(0., envelopeDown->GetBinContent(i, j)));
                    }
                }

                histFolderUp->cd();
                hup->Write();

                if (histFolderDown != nullptr) {
                    histFolderDown->cd();
                }
                hdown->Write();
            }
        }
    }

    outFile->Close();

    return 0;
}
