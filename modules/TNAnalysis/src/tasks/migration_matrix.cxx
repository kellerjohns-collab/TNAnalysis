#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/SystematicsHelpers.h"
#include "common/ToolHelpers.h"
#include "common/Variation.h"
#include "common/enums/Colors.h"
#include "common/enums/Config.h"
#include "common/enums/Systematics.h"
#include "common/enums/Unfolding.h"
#include "common/errors/ConfigError.h"
#include "common/errors/InternalError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/H1D.h"
#include "common/histograms/H2D.h"
#include "common/histograms/Helpers.h"
#include "common/histograms/Source.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "fill/SystematicsManager.h"
#include "tools/Unfolding.h"

#include <TAttLine.h>
#include <TDirectory.h>
#include <TH2.h>

#include <docopt/docopt_value.h>

#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis migration_matrix

Usage:
  tn_migration_matrix <config> <metadata> <inputFolder> <truthFolder> <outputBase> [--systematics <sys>] [--fit-input <path>] [--no-fakes]
  tn_migration_matrix (-h | --help)
  tn_migration_matrix --version

Options:
  -h --help                Show help screen.
     --systematics <sys>   Systematics variation [default: all].
     --version             Show version.
     --fit-input <path>    Enable information from the fit in path [default: ].
     --no-fakes            Disable fakes processing.
)";
} // namespace

int main(int argc, char **argv) // NOLINT(bugprone-exception-escape)
{
    namespace TN = TNAnalysis;
    namespace S = TNAnalysis::Systematics;
    namespace U = TNAnalysis::Unfolding;

    std::string config;
    std::string metadata;
    std::string inputFolder;
    std::string truthFolder;
    std::string outputBase;
    S::Type systematics = S::Unknown;
    std::string fitInput;
    bool noFakes{false};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        metadata = args["<metadata>"].asString();
        inputFolder = args["<inputFolder>"].asString();
        truthFolder = args["<truthFolder>"].asString();
        outputBase = args["<outputBase>"].asString();
        fitInput = args["--fit-input"].asString();
        noFakes = args["--no-fakes"].asBool();
        std::vector<std::string> systematicsArgument = TN::stringSplit(args["--systematics"].asString(), '.');
        systematics = S::typeToEnum(systematicsArgument.front());
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(config, "", TN::Config::Fit);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

    // Open input metadata
    int status{};
    std::unique_ptr<TFile> inMetadata = TN::FS::openFile(metadata, &status);
    if (status != 0) {
        return status;
    }

    if (configMgr->jobConfig()->disableOverflow()) {
        std::cerr << "Disabling overflow is not supported for 2D histograms\n";
        return TN::returnError(TN::ConfigError::GenericConfigurationError);
    }

    if (!fitInput.empty()) {
        std::cout << "Using information from the fit: " << fitInput << "\n\n";
    }

    const double fakeError = configMgr->globalConfig()->fakeError();

    TN::Histograms::Options options;
    options.lineOnly = true;
    const std::vector<TN::Histograms::H2D> &histogramsList = configMgr->jobConfig()->histograms2D({}, false, true);
    TN::Histograms::Source sourceData = TN::JobConfig::data();
    std::vector<TN::Histograms::Source> sourcesReco = configMgr->jobConfig()->samples();
    std::vector<TN::Histograms::Source> sourcesTruth = configMgr->jobConfig()->samples();

    // Take first alternative
    std::string alternative;
    std::string alternativeSuffix;
    auto itReco = sourcesReco.begin();
    auto itTruth = sourcesTruth.begin();
    while (itReco != sourcesReco.end() && itTruth != sourcesTruth.end()) {
        if (!itReco->sample->alternativeTo.empty()) {
            itReco = sourcesReco.erase(itReco);
            itTruth = sourcesTruth.erase(itTruth);
        } else {
            itReco->sample->alternative = false;
            itTruth->sample->alternative = false;
            alternative = itReco->sample->id;
            alternativeSuffix = itReco->sample->alternativeSuffix;
            ++itReco;
            ++itTruth;
        }
    }

    TN::FS::openFiles(&sourceData, inputFolder, true, false, &status);
    for (TN::Histograms::Source &source : sourcesReco) {
        if (source.sample->id == "fakes") {
            continue;
        }
        TN::FS::openFiles(&source, inputFolder, true, false, &status);
    }
    for (TN::Histograms::Source &source : sourcesTruth) {
        if (source.sample->id == "fakes" || !source.sample->unfoldingSignal) {
            continue;
        }
        TN::FS::openFiles(&source, truthFolder, true, false, &status);
    }

    // Initialize systematics
    auto sysMgr = std::make_unique<TN::SystematicsManager>(configMgr.get(), systematics, inMetadata.get());
    if (systematics == S::Total || systematics == S::Theory) {
        sysMgr->loadFinalTheorySet(sourcesReco);
    }
    if (systematics == S::Total) {
        sysMgr->loadAdditionalSystematicsSet(sourcesReco);
    }
    std::set<S::Info> systematicsSetAll = sysMgr->getSet(systematics);
    const std::set<S::Info> systematicsSet = S::completeSet(systematicsSetAll, systematics);
    systematicsSetAll.insert(*sysMgr->getSet(S::Nominal).begin());
    const std::set<S::Info> systematicsSetFiltered = S::filteredSet(systematicsSetAll);

    // Now close the metadata file
    inMetadata->Close();
    inMetadata.reset();

    // For debugging
    std::set<std::string> systematicsWithProblems;

    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        if (!v.truthMatch || v.disableUnfolding) {
            continue;
        }

        const TN::Variation unmatchedVariation = v.unmatchedVariation();

        std::string vName = configMgr->id();
        if (!unmatchedVariation.name.empty()) {
            vName += "_" + unmatchedVariation.name;
        }

        std::string variationName = !configMgr->jobConfig()->exportId().empty() ? configMgr->jobConfig()->exportId() : configMgr->id();
        if (!v.name.empty()) {
            variationName += "_" + TN::replaceAll(TN::replaceAll(v.name, "_nominal", ""), "_matched", "");
        }

        std::cout << '\n'
                  << vName << '\n';

        const std::string baseName = std::string(outputBase).append("/").append("migration_matrix_").append(vName);
        const std::string fileName = std::string(baseName).append(systematics == S::StressTest ? "_stress" : "").append(".root");
        std::unique_ptr<TFile> out = TN::FS::createFile(fileName, false, &status);
        if (status != 0) {
            return status;
        }

        std::unordered_map<std::string, std::unique_ptr<TH2>> nominalMatrix;
        std::unordered_map<std::string, std::unique_ptr<TH2>> nominalMatrixNoOverflow;
        std::unordered_map<std::string, std::unique_ptr<TH1>> nominalPseudoDataFull;
        std::unordered_map<std::string, std::unique_ptr<TH1>> nominalBkgFull;
        std::unordered_map<std::string, std::unique_ptr<TH1>> nominalSignalRecoFull;
        std::unordered_map<std::string, std::unique_ptr<TH1>> nominalSignalRecoMatched;
        std::unordered_map<std::string, std::unique_ptr<TH1>> nominalSignalTruthFull;

        for (const S::Info &sys : systematicsSetFiltered) {
            if (sys.delta && sys.deltaName.empty()) {
                continue;
            }

            if (sys.withoutSource && sys.symmetrize) {
                continue;
            }

            const std::string &tree = sys.name;
            const std::string nominalTree = std::string(S::TreeNominal);
            const std::string dataTree = S::dataTree(tree);

            // Prepare for output
            TDirectory *folder = out->mkdir(tree.c_str());
            folder->cd();

            std::cout << "  " << tree << '\n';

            for (const TN::Histograms::H2D &hist : histogramsList) {
                if (hist.variation != &v) {
                    continue;
                }

                if (!hist.systematics || !hist.unfolded) {
                    continue;
                }

                if (TN::Quantity::toTruth(hist.quantityX) != hist.quantityY) {
                    continue;
                }

                std::cout << "    " << TN::Quantity::name(hist.quantityX) << '\n';

                auto histReco = TN::Histograms::H1D(hist.quantityX, hist.binEdgesX(options), hist.logx, hist.logy, hist.suffix, hist.variation);
                auto histRecoFull = TN::Histograms::H1D(hist.quantityX, hist.binEdgesX(options), hist.logx, hist.logy, hist.suffix, &unmatchedVariation);
                auto histTruth = TN::Histograms::H1D(hist.quantityY, hist.binEdgesY(options), hist.logx, hist.logy, hist.suffix, hist.variation);
                auto histTruthFull = TN::Histograms::H1D(hist.quantityY, hist.binEdgesY(options), hist.logx, hist.logy, hist.suffix, &unmatchedVariation);

                std::vector<std::unique_ptr<TH2>> matrixList;
                std::vector<std::unique_ptr<TH2>> matrixListNoOverflow;
                matrixList.reserve(sourcesReco.size());
                matrixListNoOverflow.reserve(sourcesReco.size());
                std::vector<std::vector<std::unique_ptr<TH1>>> histListSignal;
                std::vector<std::unique_ptr<TH1>> histListBkg;

                // Data
                std::unique_ptr<TH1> dataFull = histRecoFull.retrieveAndProcess(sourceData, options, dataTree);

                // Backgrounds
                for (const TN::Histograms::Source &sourceReco : sourcesReco) {
                    if (sys.type == S::StressTest) {
                        continue;
                    }

                    if (sourceReco.sample->unfoldingSignal) {
                        continue;
                    }

                    if (sourceReco.sample->id == "fakes") {
                        if (noFakes) {
                            continue;
                        }

                        auto tmp = histRecoFull.retrieveAndProcess(sourceData, options, dataTree, "fakes");
                        for (const TN::Histograms::Source &sourceReco : sourcesReco) {
                            if (sourceReco.sample->id == "fakes") {
                                continue;
                            }

                            tmp->Add(histRecoFull.retrieveAndProcess(sourceReco, options, dataTree, "fakes").get(), -1);
                        }

                        TN::Histograms::processFakeUncertainty(fakeError, tmp.get());

                        histListBkg.emplace_back(std::move(tmp));
                        continue;
                    }

                    const std::string sampleTree = S::sampleTree(tree, sys, sourceReco.sample.get());
                    const std::string suffixReco = S::sampleSuffix(sys, sourceReco.sample.get(), "unfolding");
                    std::unique_ptr<TH1> tmp;
                    if (!sys.withoutSource || sampleTree == S::TreeNominal) {
                        tmp = histRecoFull.retrieveAndProcess(sourceReco, options, sampleTree, suffixReco);
                    } else {
                        return TN::returnError(TN::InternalError::UndefinedBehaviour);
                    }
                    if (sys.delta && !sys.deltaName.empty()) {
                        const std::unique_ptr<TH1> tmpNominal = histRecoFull.retrieveAndProcess(sourceReco, options, nominalTree);
                        const std::unique_ptr<TH1> tmpDelta = histRecoFull.retrieveAndProcess(sourceReco, options, sys.deltaName, suffixReco);
                        tmp = S::delta(tmpNominal.get(), tmpDelta.get(), tmp.get());
                    }

                    if (sourceReco.sample->hasNormalizedSys) {
                        if (!fitInput.empty()) {
                            std::string sysFromFit = sys.name;
                            if (sampleTree == S::TreeNominal) {
                                sysFromFit = sampleTree;
                            }
                            if (sys.type == S::FakeFactors || sys.type == S::WMassVar) {
                                sysFromFit = S::TreeNominal;
                            }

                            // Read the JSON config file
                            const std::string jsonFile = std::string(fitInput)
                                                             .append("/Systematics_")
                                                             .append(variationName)
                                                             .append("_")
                                                             .append(TN::Quantity::name(hist.quantityX, "unfolding"))
                                                             .append("_")
                                                             .append(sourceReco.sample->id)
                                                             .append("_Post.json");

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

                            if (!yields.contains(sysFromFit)) {
                                std::cerr << "Missing systematic " << sysFromFit << " in " << jsonFile << '\n';
                                return TN::returnError(TN::ConfigError::ConfigurationLoadError);
                            }

                            std::vector<double> values = yields[sysFromFit].get<std::vector<double>>();
                            if (values.empty()) {
                                std::cerr << "Missing systematic " << sysFromFit << " in " << jsonFile << '\n';
                                return TN::returnError(TN::ConfigError::ConfigurationLoadError);
                            }

                            if (sys.type == S::WMassVar) {
                                const std::unique_ptr<TH1> tmpNominal = histRecoFull.retrieveAndProcess(sourceReco, options, nominalTree);
                                for (int i = 1; i <= tmp->GetNbinsX(); i++) {
                                    tmp->SetBinContent(i, values[i] * tmp->GetBinContent(i) / tmpNominal->GetBinContent(i));
                                }
                            } else {
                                for (int i = 1; i <= tmp->GetNbinsX(); i++) {
                                    tmp->SetBinContent(i, values[i]);
                                }
                            }
                        } else if (sys.type != S::Theory || sys.category != S::TheoryCrossSection) {
                            const std::unique_ptr<TH1> tmpNominal = histRecoFull.retrieveAndProcess(sourceReco, options, nominalTree);
                            tmp->Scale(tmpNominal->Integral() / tmp->Integral());
                        }
                    }

                    histListBkg.emplace_back(std::move(tmp));
                }

                // Signal
                auto itReco = sourcesReco.begin();
                auto itTruth = sourcesTruth.begin();
                for (; itReco != sourcesReco.end(); ++itReco, ++itTruth) {
                    const TN::Histograms::Source &sourceReco = *itReco;
                    const TN::Histograms::Source &sourceTruth = *itTruth;
                    if (!sourceReco.sample->unfoldingSignal) {
                        continue;
                    }

                    std::vector<std::unique_ptr<TH1>> &sourceList = histListSignal.emplace_back();

                    const std::string sampleTree = S::sampleTree(tree, sys, sourceReco.sample.get());
                    const std::string sampleTreeTruth = S::sampleTreeTruth(tree, sys, sourceReco.sample.get());
                    const std::string suffixReco = S::sampleSuffix(sys, sourceReco.sample.get(), "unfolding");
                    // rebinned matrix
                    std::unique_ptr<TH2> matrix;
                    // matched reco, rebinned, for testing
                    std::unique_ptr<TH1> recoMatched;
                    // matched truth, rebinned, for testing
                    std::unique_ptr<TH1> truthMatched;
                    // full reco, rebinned
                    std::unique_ptr<TH1> recoFull;
                    // full truth, rebinned
                    std::unique_ptr<TH1> truthFull;

                    if (!sys.withoutSource) {
                        // rebinned matrix
                        matrix = hist.retrieveAndProcess(sourceReco, options, sampleTree);
                        // matched reco, rebinned, for testing
                        recoMatched = histReco.retrieveAndProcess(sourceReco, options, sampleTree, suffixReco);
                        // matched truth, rebinned, for testing
                        truthMatched = histTruth.retrieveAndProcess(sourceReco, options, sampleTree);
                        // full reco, rebinned
                        recoFull = histRecoFull.retrieveAndProcess(sourceReco, options, sampleTree, suffixReco);
                        // full truth, rebinned
                        truthFull = histTruthFull.retrieveAndProcess(sourceTruth, options, sampleTreeTruth);
                    } else {
                        return TN::returnError(TN::InternalError::UndefinedBehaviour);
                    }
                    if (sys.delta && !sys.deltaName.empty()) {
                        const std::unique_ptr<TH2> tmpMatrixNominal = hist.retrieveAndProcess(sourceReco, options, nominalTree);
                        const std::unique_ptr<TH1> tmpRecoMatchedNominal = histReco.retrieveAndProcess(sourceReco, options, nominalTree);
                        const std::unique_ptr<TH1> tmpTruthMatchedNominal = histTruth.retrieveAndProcess(sourceReco, options, nominalTree);
                        const std::unique_ptr<TH1> tmpRecoFullNominal = histRecoFull.retrieveAndProcess(sourceReco, options, nominalTree);

                        const std::unique_ptr<TH2> tmpMatrixDelta = hist.retrieveAndProcess(sourceReco, options, sys.deltaName);
                        const std::unique_ptr<TH1> tmpRecoMatchedDelta = histReco.retrieveAndProcess(sourceReco, options, sys.deltaName, suffixReco);
                        const std::unique_ptr<TH1> tmpTruthMatchedDelta = histTruth.retrieveAndProcess(sourceReco, options, sys.deltaName);
                        const std::unique_ptr<TH1> tmpRecoFullDelta = histRecoFull.retrieveAndProcess(sourceReco, options, sys.deltaName, suffixReco);

                        matrix = S::delta(tmpMatrixNominal.get(), tmpMatrixDelta.get(), matrix.get());
                        recoMatched = S::delta(tmpRecoMatchedNominal.get(), tmpRecoMatchedDelta.get(), recoMatched.get());
                        truthMatched = S::delta(tmpTruthMatchedNominal.get(), tmpTruthMatchedDelta.get(), truthMatched.get());
                        recoFull = S::delta(tmpRecoFullNominal.get(), tmpRecoFullDelta.get(), recoFull.get());
                    }

                    if (sys.type != S::StressTest) {
                        // validate rebinned matrix
                        const double epsilon = sys.type == S::Theory
                                                       && (sys.category == S::TheoryPDFAlphaSVariation || sys.category == S::TheoryPDF4LHCAlphaSVariation)
                                                   ? TN::EpsilonValue * 5
                                                   : TN::EpsilonComparison;
                        const double epsilonLoose = TN::EpsilonValue * 5;

                        auto projectionXPlain = std::unique_ptr<TH1>(matrix->ProjectionX());
                        auto projectionYPlain = std::unique_ptr<TH1>(matrix->ProjectionY());
                        for (int i = 1; i <= matrix->GetNbinsX(); i++) {
                            const double valueDiff = std::abs(projectionXPlain->GetBinContent(i) - recoMatched->GetBinContent(i)) / recoMatched->GetBinContent(i);
                            const double errorDiff = std::abs(projectionXPlain->GetBinError(i) - recoMatched->GetBinError(i)) / recoMatched->GetBinError(i);
                            if (((i != 1 && i != matrix->GetNbinsX()) && (valueDiff > epsilon || errorDiff > epsilon))
                                || ((i == 1 || i == matrix->GetNbinsX()) && (valueDiff > epsilonLoose || errorDiff > epsilonLoose))) {
                                systematicsWithProblems.insert(tree);
                                std::cerr << "Error: Reco bin " << i << "/" << matrix->GetNbinsX() << " of " << sourceReco.sample->id << " does not match:"
                                          << " " << projectionXPlain->GetBinContent(i) << " " << recoMatched->GetBinContent(i) << " " << valueDiff
                                          << " " << projectionXPlain->GetBinError(i) << " " << recoMatched->GetBinError(i) << " " << errorDiff
                                          << '\n';
                            }
                        }

                        for (int j = 1; j <= matrix->GetNbinsY(); j++) {
                            const double valueDiff = std::abs(projectionYPlain->GetBinContent(j) - truthMatched->GetBinContent(j)) / truthMatched->GetBinContent(j);
                            const double errorDiff = std::abs(projectionYPlain->GetBinError(j) - truthMatched->GetBinError(j)) / truthMatched->GetBinError(j);
                            if (((j != 1 && j != matrix->GetNbinsY()) && (valueDiff > epsilon || errorDiff > epsilon))
                                || ((j == 1 || j == matrix->GetNbinsY()) && (valueDiff > epsilonLoose || errorDiff > epsilonLoose))) {
                                systematicsWithProblems.insert(tree);
                                std::cerr << "Error: Truth bin " << j << "/" << matrix->GetNbinsY() << " of " << sourceReco.sample->id << " does not match:"
                                          << " " << projectionYPlain->GetBinContent(j) << " " << truthMatched->GetBinContent(j) << " " << valueDiff
                                          << " " << projectionYPlain->GetBinError(j) << " " << truthMatched->GetBinError(j) << " " << errorDiff
                                          << '\n';
                            }
                        }

                        // store the matrix without overflow
                        std::unique_ptr<TH2> matrixNoOverflow = hist.create(true);
                        matrixNoOverflow->SetName((std::string(matrixNoOverflow->GetName()) + "_nooverflow").c_str());
                        matrixNoOverflow->SetTitle(matrixNoOverflow->GetName());
                        matrixNoOverflow->Add(matrix.get());
                        matrixListNoOverflow.emplace_back(std::move(matrixNoOverflow));

                        // fill overflow bins
                        for (int i = 1; i <= matrix->GetNbinsX(); i++) {
                            matrix->SetBinContent(i, matrix->GetNbinsY() + 1, -projectionXPlain->GetBinContent(i));
                            matrix->SetBinError(i, matrix->GetNbinsY() + 1, -projectionXPlain->GetBinError(i));
                        }
                        for (int j = 1; j <= matrix->GetNbinsY(); j++) {
                            matrix->SetBinContent(matrix->GetNbinsX() + 1, j, -projectionYPlain->GetBinContent(j));
                            matrix->SetBinError(matrix->GetNbinsX() + 1, j, -projectionYPlain->GetBinError(j));
                        }
                        auto projectionXZero = std::unique_ptr<TH1>(matrix->ProjectionX());
                        auto projectionYZero = std::unique_ptr<TH1>(matrix->ProjectionY());

                        // fill underflow bins
                        for (int i = 1; i <= matrix->GetNbinsX(); i++) {
                            matrix->SetBinContent(i, 0, recoFull->GetBinContent(i));
                            matrix->SetBinError(i, 0, recoFull->GetBinError(i));
                        }
                        for (int j = 1; j <= matrix->GetNbinsY(); j++) {
                            matrix->SetBinContent(0, j, truthFull->GetBinContent(j));
                            matrix->SetBinError(0, j, truthFull->GetBinError(j));
                        }

                        // validate modified matrix
                        auto projectionX = std::unique_ptr<TH1>(matrix->ProjectionX());
                        auto projectionY = std::unique_ptr<TH1>(matrix->ProjectionY());
                        for (int i = 1; i <= matrix->GetNbinsX(); i++) {
                            const double valueDiff = std::abs(projectionX->GetBinContent(i) - recoFull->GetBinContent(i)) / recoFull->GetBinContent(i);
                            const double errorSum = std::sqrt((recoFull->GetBinError(i) * recoFull->GetBinError(i)) + (projectionXZero->GetBinError(i) * projectionXZero->GetBinError(i)));
                            const double errorDiff = std::abs(projectionX->GetBinError(i) - errorSum) / errorSum;
                            if (valueDiff > epsilon || errorDiff > epsilon) {
                                systematicsWithProblems.insert(tree);
                                std::cerr << "Error: Modified reco bin " << i << "/" << matrix->GetNbinsX() << " of " << sourceReco.sample->id << " does not match:"
                                          << " " << projectionX->GetBinContent(i) << " " << recoFull->GetBinContent(i) << " " << valueDiff
                                          << " " << projectionX->GetBinError(i) << " " << errorSum << " " << errorDiff
                                          << '\n';
                            }
                        }

                        for (int j = 1; j <= matrix->GetNbinsY(); j++) {
                            const double valueDiff = std::abs(projectionY->GetBinContent(j) - truthFull->GetBinContent(j)) / truthFull->GetBinContent(j);
                            const double errorSum = std::sqrt((truthFull->GetBinError(j) * truthFull->GetBinError(j)) + (projectionYZero->GetBinError(j) * projectionYZero->GetBinError(j)));
                            const double errorDiff = std::abs(projectionY->GetBinError(j) - errorSum) / errorSum;
                            if (valueDiff > epsilon || errorDiff > epsilon) {
                                systematicsWithProblems.insert(tree);
                                std::cerr << "Error: Modified truth bin " << j << "/" << matrix->GetNbinsY() << " of " << sourceReco.sample->id << " does not match:"
                                          << " " << projectionY->GetBinContent(j) << " " << truthFull->GetBinContent(j) << " " << valueDiff
                                          << " " << projectionY->GetBinError(j) << " " << errorSum << " " << errorDiff
                                          << '\n';
                            }
                        }

                        // save rebinned and modified matrix
                        matrixList.emplace_back(std::move(matrix));
                    }

                    // save histograms
                    sourceList.emplace_back(std::move(truthFull));
                    sourceList.emplace_back(std::move(truthMatched));
                    sourceList.emplace_back(std::move(recoFull));
                    sourceList.emplace_back(std::move(recoMatched));
                }

                std::stringstream label;
                if (!v.label.empty()) {
                    for (const char *multiplicity : {"(ll)", "(lll)", "(llll)"}) {
                        if (v.label.find(multiplicity) != std::string::npos) {
                            label << TN::replaceAll(v.label, multiplicity, "(" + TN::replaceAll(TN::LeptonChannel::latex_sign(v.channel, v.sign), "\\", "#") + ")");
                        }
                    }
                }

                std::unique_ptr<TH2> finalMatrixNoOverflow = hist.create(true);
                std::unique_ptr<TH2> finalMatrix = hist.create(true);
                if (sys.type != S::StressTest) {
                    for (const std::unique_ptr<TH2> &matrix : matrixListNoOverflow) {
                        finalMatrixNoOverflow->Add(matrix.get());
                    }
                    finalMatrixNoOverflow->SetName(U::variableName(U::MigrationMatrix, histReco.quantity, "nooverflow").c_str());
                    finalMatrixNoOverflow->SetTitle(finalMatrixNoOverflow->GetName());
                    finalMatrixNoOverflow->Write();

                    for (const std::unique_ptr<TH2> &matrix : matrixList) {
                        finalMatrix->Add(matrix.get());
                    }
                    finalMatrix->SetName(U::variableName(U::MigrationMatrix, histReco.quantity).c_str());
                    finalMatrix->SetTitle(finalMatrix->GetName());
                    finalMatrix->Write();
                }

                // Projections
                std::unique_ptr<TH1> finalSignalTruthFull = histTruthFull.create(true);
                std::unique_ptr<TH1> finalSignalTruthMatched = histTruth.create(true);
                std::unique_ptr<TH1> finalSignalRecoFull = histRecoFull.create(true);
                std::unique_ptr<TH1> finalSignalRecoMatched = histReco.create(true);
                std::unique_ptr<TH1> finalBkgFull = histRecoFull.create(true);
                std::unique_ptr<TH1> finalPseudoDataFull = histRecoFull.create(true);
                finalSignalTruthFull->SetName(U::variableName(U::Signal, histTruthFull.quantity).c_str());
                finalSignalTruthFull->SetTitle(finalSignalTruthFull->GetName());
                finalSignalTruthMatched->SetName(U::variableName(U::Signal, histTruth.quantity, "matched").c_str());
                finalSignalTruthMatched->SetTitle(finalSignalTruthMatched->GetName());
                finalSignalRecoFull->SetName(U::variableName(U::Signal, histRecoFull.quantity).c_str());
                finalSignalRecoFull->SetTitle(finalSignalRecoFull->GetName());
                finalSignalRecoMatched->SetName(U::variableName(U::Signal, histReco.quantity, "matched").c_str());
                finalSignalRecoMatched->SetTitle(finalSignalRecoMatched->GetName());
                finalBkgFull->SetName(U::variableName(U::Background, histRecoFull.quantity).c_str());
                finalBkgFull->SetTitle(finalBkgFull->GetName());
                finalPseudoDataFull->SetName(U::variableName(U::PseudoData, histRecoFull.quantity).c_str());
                finalPseudoDataFull->SetTitle(finalPseudoDataFull->GetName());
                dataFull->SetName(U::variableName(U::Data, histRecoFull.quantity).c_str());
                dataFull->SetTitle(dataFull->GetName());

                for (const std::vector<std::unique_ptr<TH1>> &sourceList : histListSignal) {
                    finalSignalTruthFull->Add(sourceList[0].get());
                    finalSignalTruthMatched->Add(sourceList[1].get());
                    if (sys.type == S::StressTest) {
                        finalSignalRecoFull->Add(sourceList[3].get());
                    } else {
                        finalSignalRecoFull->Add(sourceList[2].get());
                    }
                    finalSignalRecoMatched->Add(sourceList[3].get());
                }
                if (sys.type == S::StressTest) {
                    finalSignalRecoFull->Add(nominalSignalRecoFull[hist.name].get());
                    finalSignalRecoFull->Add(nominalSignalRecoMatched[hist.name].get(), -1.0);
                }
                for (const std::unique_ptr<TH1> &hist : histListBkg) {
                    finalBkgFull->Add(hist.get());
                }
                finalPseudoDataFull->Add(finalBkgFull.get());
                finalPseudoDataFull->Add(finalSignalRecoFull.get());

                finalSignalTruthFull->SetTitle("truth (full)");
                finalSignalTruthFull->SetLineColor(TN::BaseColor::Red);
                finalSignalTruthMatched->SetTitle("truth (matched)");
                finalSignalTruthMatched->SetLineColor(TN::BaseColor::Red);
                finalSignalTruthMatched->SetLineStyle(kDashed);
                finalSignalRecoFull->SetTitle("reco (full)");
                finalSignalRecoFull->SetLineColor(TN::BaseColor::Blue);
                finalSignalRecoMatched->SetTitle("reco (matched)");
                finalSignalRecoMatched->SetLineColor(TN::BaseColor::Blue);
                finalSignalRecoMatched->SetLineStyle(kDashed);

                finalSignalTruthFull->Write();
                finalSignalTruthMatched->Write();
                finalSignalRecoFull->Write();
                finalSignalRecoMatched->Write();
                if (sys.type != S::StressTest) {
                    finalBkgFull->Write();
                    finalPseudoDataFull->Write();
                    dataFull->Write();
                } else {
                    continue;
                }

                if (sys.type == S::Nominal) {
                    nominalPseudoDataFull[hist.name] = std::move(finalPseudoDataFull);
                    nominalBkgFull[hist.name] = std::move(finalBkgFull);
                    nominalSignalRecoFull[hist.name] = std::move(finalSignalRecoFull);
                    nominalSignalRecoMatched[hist.name] = std::move(finalSignalRecoMatched);
                    nominalSignalTruthFull[hist.name] = std::move(finalSignalTruthFull);
                    nominalMatrix[hist.name] = std::move(finalMatrix);
                    nominalMatrixNoOverflow[hist.name] = std::move(finalMatrixNoOverflow);
                } else if (S::isSignalTheory(sys)) {
                    const std::unique_ptr<TH1> folded = U::fold(nominalSignalTruthFull[hist.name].get(), finalMatrix.get());

                    std::unique_ptr<TH1> foldedSignalFull = histRecoFull.create(true);
                    foldedSignalFull->SetName(U::variableName(U::FoldedSignal, histRecoFull.quantity).c_str());
                    foldedSignalFull->SetTitle(foldedSignalFull->GetName());
                    foldedSignalFull->Add(folded.get());
                    foldedSignalFull->Write();

                    std::unique_ptr<TH1> foldedPseudoDataFull = histRecoFull.create(true);
                    foldedPseudoDataFull->SetName(U::variableName(U::FoldedPseudoData, histRecoFull.quantity).c_str());
                    foldedPseudoDataFull->SetTitle(foldedPseudoDataFull->GetName());
                    foldedPseudoDataFull->Add(folded.get());
                    foldedPseudoDataFull->Add(finalBkgFull.get());
                    foldedPseudoDataFull->Write();

                    std::unique_ptr<TH1> deltaPseudoDataFull = histRecoFull.create(true);
                    deltaPseudoDataFull->SetName(U::variableName(U::AbsDeltaPseudoData, histRecoFull.quantity).c_str());
                    deltaPseudoDataFull->SetTitle(deltaPseudoDataFull->GetName());
                    deltaPseudoDataFull->Add(foldedPseudoDataFull.get());
                    deltaPseudoDataFull->Add(nominalPseudoDataFull[hist.name].get(), -1.0);
                    deltaPseudoDataFull->Write();

                    std::unique_ptr<TH1> deltaPseudoDataFullRelative = histRecoFull.create(true);
                    deltaPseudoDataFullRelative->SetName(U::variableName(U::RelDeltaPseudoData, histRecoFull.quantity).c_str());
                    deltaPseudoDataFullRelative->SetTitle(deltaPseudoDataFullRelative->GetName());
                    deltaPseudoDataFullRelative->Add(deltaPseudoDataFull.get());
                    deltaPseudoDataFullRelative->Divide(nominalPseudoDataFull[hist.name].get());
                    deltaPseudoDataFullRelative->Write();

                    std::unique_ptr<TH1> deltaBkgFull = histRecoFull.create(true);
                    deltaBkgFull->SetName(U::variableName(U::AbsDeltaBackground, histRecoFull.quantity).c_str());
                    deltaBkgFull->SetTitle(deltaBkgFull->GetName());
                    deltaBkgFull->Add(finalBkgFull.get());
                    deltaBkgFull->Add(nominalBkgFull[hist.name].get(), -1.0);
                    deltaBkgFull->Write();

                    std::unique_ptr<TH1> deltaBkgFullRelative = histRecoFull.create(true);
                    deltaBkgFullRelative->SetName(U::variableName(U::RelDeltaBackground, histRecoFull.quantity).c_str());
                    deltaBkgFullRelative->SetTitle(deltaBkgFullRelative->GetName());
                    deltaBkgFullRelative->Add(deltaBkgFull.get());
                    deltaBkgFullRelative->Divide(nominalBkgFull[hist.name].get());
                    deltaBkgFullRelative->Write();

                    std::unique_ptr<TH2> deltaMatrix = hist.create(true);
                    deltaMatrix->SetName(U::variableName(U::AbsDeltaMigrationMatrix, histRecoFull.quantity).c_str());
                    deltaMatrix->SetTitle(deltaMatrix->GetName());
                    deltaMatrix->Add(finalMatrix.get());
                    deltaMatrix->Add(nominalMatrix[hist.name].get(), -1.0);
                    deltaMatrix->Write();

                    std::unique_ptr<TH2> deltaMatrixRelative = hist.create(true);
                    deltaMatrixRelative->SetName(U::variableName(U::RelDeltaMigrationMatrix, histRecoFull.quantity).c_str());
                    deltaMatrixRelative->SetTitle(deltaMatrixRelative->GetName());
                    deltaMatrixRelative->Add(deltaMatrix.get());
                    deltaMatrixRelative->Divide(nominalMatrix[hist.name].get());
                    deltaMatrixRelative->Write();
                } else {
                    std::unique_ptr<TH1> deltaPseudoDataFull = histRecoFull.create(true);
                    deltaPseudoDataFull->SetName(U::variableName(U::AbsDeltaPseudoData, histRecoFull.quantity).c_str());
                    deltaPseudoDataFull->SetTitle(deltaPseudoDataFull->GetName());
                    deltaPseudoDataFull->Add(finalPseudoDataFull.get());
                    deltaPseudoDataFull->Add(nominalPseudoDataFull[hist.name].get(), -1.0);
                    deltaPseudoDataFull->Write();

                    std::unique_ptr<TH1> deltaPseudoDataFullRelative = histRecoFull.create(true);
                    deltaPseudoDataFullRelative->SetName(U::variableName(U::RelDeltaPseudoData, histRecoFull.quantity).c_str());
                    deltaPseudoDataFullRelative->SetTitle(deltaPseudoDataFullRelative->GetName());
                    deltaPseudoDataFullRelative->Add(deltaPseudoDataFull.get());
                    deltaPseudoDataFullRelative->Divide(nominalPseudoDataFull[hist.name].get());
                    deltaPseudoDataFullRelative->Write();

                    std::unique_ptr<TH1> deltaBkgFull = histRecoFull.create(true);
                    deltaBkgFull->SetName(U::variableName(U::AbsDeltaBackground, histRecoFull.quantity).c_str());
                    deltaBkgFull->SetTitle(deltaBkgFull->GetName());
                    deltaBkgFull->Add(finalBkgFull.get());
                    deltaBkgFull->Add(nominalBkgFull[hist.name].get(), -1.0);
                    deltaBkgFull->Write();

                    std::unique_ptr<TH1> deltaBkgFullRelative = histRecoFull.create(true);
                    deltaBkgFullRelative->SetName(U::variableName(U::RelDeltaBackground, histRecoFull.quantity).c_str());
                    deltaBkgFullRelative->SetTitle(deltaBkgFullRelative->GetName());
                    deltaBkgFullRelative->Add(deltaBkgFull.get());
                    deltaBkgFullRelative->Divide(nominalBkgFull[hist.name].get());
                    deltaBkgFullRelative->Write();

                    std::unique_ptr<TH2> deltaMatrix = hist.create(true);
                    deltaMatrix->SetName(U::variableName(U::AbsDeltaMigrationMatrix, histRecoFull.quantity).c_str());
                    deltaMatrix->SetTitle(deltaMatrix->GetName());
                    deltaMatrix->Add(finalMatrix.get());
                    deltaMatrix->Add(nominalMatrix[hist.name].get(), -1.0);
                    deltaMatrix->Write();

                    std::unique_ptr<TH2> deltaMatrixRelative = hist.create(true);
                    deltaMatrixRelative->SetName(U::variableName(U::RelDeltaMigrationMatrix, histRecoFull.quantity).c_str());
                    deltaMatrixRelative->SetTitle(deltaMatrixRelative->GetName());
                    deltaMatrixRelative->Add(deltaMatrix.get());
                    deltaMatrixRelative->Divide(nominalMatrix[hist.name].get());
                    deltaMatrixRelative->Write();

                    // Sanity checks
                    const double diffPseudoDataFirst = std::abs(deltaPseudoDataFull->GetBinContent(1) - (finalPseudoDataFull->GetBinContent(1) - nominalPseudoDataFull[hist.name]->GetBinContent(1)));
                    const double diffPseudoDataLast = std::abs(deltaPseudoDataFull->GetBinContent(finalPseudoDataFull->GetNbinsX()) - (finalPseudoDataFull->GetBinContent(finalPseudoDataFull->GetNbinsX()) - nominalPseudoDataFull[hist.name]->GetBinContent(finalPseudoDataFull->GetNbinsX())));
                    if (diffPseudoDataFirst > TN::EpsilonComparison || diffPseudoDataLast > TN::EpsilonComparison) {
                        systematicsWithProblems.insert(tree);
                        std::cerr << "Error: Delta of pseudo-data does not match:"
                                  << " " << deltaPseudoDataFull->GetBinContent(1) << " " << (finalPseudoDataFull->GetBinContent(1) - nominalPseudoDataFull[hist.name]->GetBinContent(1)) << " " << diffPseudoDataFirst
                                  << " " << deltaPseudoDataFull->GetBinContent(finalPseudoDataFull->GetNbinsX()) << " " << (finalPseudoDataFull->GetBinContent(finalPseudoDataFull->GetNbinsX()) - nominalPseudoDataFull[hist.name]->GetBinContent(finalPseudoDataFull->GetNbinsX())) << " " << diffPseudoDataLast
                                  << '\n';
                    }

                    const double diffPseudoDataRelativeFirst = std::abs(deltaPseudoDataFullRelative->GetBinContent(1) - (deltaPseudoDataFull->GetBinContent(1) / nominalPseudoDataFull[hist.name]->GetBinContent(1)));
                    const double diffPseudoDataRelativeLast = std::abs(deltaPseudoDataFullRelative->GetBinContent(finalPseudoDataFull->GetNbinsX()) - (deltaPseudoDataFull->GetBinContent(finalPseudoDataFull->GetNbinsX()) / nominalPseudoDataFull[hist.name]->GetBinContent(finalPseudoDataFull->GetNbinsX())));
                    if (diffPseudoDataRelativeFirst > TN::EpsilonComparison || diffPseudoDataRelativeLast > TN::EpsilonComparison) {
                        systematicsWithProblems.insert(tree);
                        std::cerr << "Error: Delta of pseudo-data does not match:"
                                  << " " << deltaPseudoDataFullRelative->GetBinContent(1) << " " << (deltaPseudoDataFull->GetBinContent(1) / nominalPseudoDataFull[hist.name]->GetBinContent(1)) << " " << diffPseudoDataRelativeFirst
                                  << " " << deltaPseudoDataFullRelative->GetBinContent(finalPseudoDataFull->GetNbinsX()) << " " << (deltaPseudoDataFull->GetBinContent(finalPseudoDataFull->GetNbinsX()) / nominalPseudoDataFull[hist.name]->GetBinContent(finalPseudoDataFull->GetNbinsX())) << " " << diffPseudoDataRelativeLast
                                  << '\n';
                    }

                    const double diffBkgFirst = std::abs(deltaBkgFull->GetBinContent(1) - (finalBkgFull->GetBinContent(1) - nominalBkgFull[hist.name]->GetBinContent(1)));
                    const double diffBkgLast = std::abs(deltaBkgFull->GetBinContent(finalBkgFull->GetNbinsX()) - (finalBkgFull->GetBinContent(finalBkgFull->GetNbinsX()) - nominalBkgFull[hist.name]->GetBinContent(finalBkgFull->GetNbinsX())));
                    if (diffBkgFirst > TN::EpsilonComparison || diffBkgLast > TN::EpsilonComparison) {
                        systematicsWithProblems.insert(tree);
                        std::cerr << "Error: Delta of background does not match:"
                                  << " " << deltaBkgFull->GetBinContent(1) << " " << (finalBkgFull->GetBinContent(1) - nominalBkgFull[hist.name]->GetBinContent(1)) << " " << diffBkgFirst
                                  << " " << deltaBkgFull->GetBinContent(finalBkgFull->GetNbinsX()) << " " << (finalBkgFull->GetBinContent(finalBkgFull->GetNbinsX()) - nominalBkgFull[hist.name]->GetBinContent(finalBkgFull->GetNbinsX())) << " " << diffBkgLast
                                  << '\n';
                    }

                    const double diffBkgRelativeFirst = std::abs(deltaBkgFullRelative->GetBinContent(1) - (deltaBkgFull->GetBinContent(1) / nominalBkgFull[hist.name]->GetBinContent(1)));
                    const double diffBkgRelativeLast = std::abs(deltaBkgFullRelative->GetBinContent(finalBkgFull->GetNbinsX()) - (deltaBkgFull->GetBinContent(finalBkgFull->GetNbinsX()) / nominalBkgFull[hist.name]->GetBinContent(finalBkgFull->GetNbinsX())));
                    if (diffBkgRelativeFirst > TN::EpsilonComparison || diffBkgRelativeLast > TN::EpsilonComparison) {
                        systematicsWithProblems.insert(tree);
                        std::cerr << "Error: Delta of background does not match:"
                                  << " " << deltaBkgFullRelative->GetBinContent(1) << " " << (deltaBkgFull->GetBinContent(1) / nominalBkgFull[hist.name]->GetBinContent(1)) << " " << diffBkgRelativeFirst
                                  << " " << deltaBkgFullRelative->GetBinContent(finalBkgFull->GetNbinsX()) << " " << (deltaBkgFull->GetBinContent(finalBkgFull->GetNbinsX()) / nominalBkgFull[hist.name]->GetBinContent(finalBkgFull->GetNbinsX())) << " " << diffBkgRelativeLast
                                  << '\n';
                    }

                    const double diffMatrixFirst = std::abs(deltaMatrix->GetBinContent(1, 1) - (finalMatrix->GetBinContent(1, 1) - nominalMatrix[hist.name]->GetBinContent(1, 1)));
                    const double diffMatrixLast = std::abs(deltaMatrix->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY()) - (finalMatrix->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY()) - nominalMatrix[hist.name]->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY())));
                    if (diffMatrixFirst > TN::EpsilonComparison || diffMatrixLast > TN::EpsilonComparison) {
                        systematicsWithProblems.insert(tree);
                        std::cerr << "Error: Delta of pseudo-data does not match:"
                                  << " " << deltaMatrix->GetBinContent(1, 1) << " " << (finalMatrix->GetBinContent(1, 1) - nominalMatrix[hist.name]->GetBinContent(1, 1)) << " " << diffMatrixFirst
                                  << " " << deltaMatrix->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY()) << " " << (finalMatrix->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY()) - nominalMatrix[hist.name]->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY())) << " " << diffMatrixLast
                                  << '\n';
                    }

                    const double diffMatrixFirstOU = std::abs(deltaMatrix->GetBinContent(0, 1) - (finalMatrix->GetBinContent(0, 1) - nominalMatrix[hist.name]->GetBinContent(0, 1)));
                    const double diffMatrixLastOU = std::abs(deltaMatrix->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY()) - (finalMatrix->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY()) - nominalMatrix[hist.name]->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY())));
                    if (diffMatrixFirstOU > TN::EpsilonComparison || diffMatrixLastOU > TN::EpsilonComparison) {
                        systematicsWithProblems.insert(tree);
                        std::cerr << "Error: Delta of pseudo-data under/overflow does not match:"
                                  << " " << deltaMatrix->GetBinContent(0, 1) << " " << (finalMatrix->GetBinContent(0, 1) - nominalMatrix[hist.name]->GetBinContent(0, 1)) << " " << diffMatrixFirstOU
                                  << " " << deltaMatrix->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY()) << " " << (finalMatrix->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY()) - nominalMatrix[hist.name]->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY())) << " " << diffMatrixLastOU
                                  << '\n';
                    }

                    const double diffMatrixRelativeFirst = std::abs(deltaMatrixRelative->GetBinContent(1, 1) - (deltaMatrix->GetBinContent(1, 1) / nominalMatrix[hist.name]->GetBinContent(1, 1)));
                    const double diffMatrixRelativeLast = std::abs(deltaMatrixRelative->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY()) - (deltaMatrix->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY()) / nominalMatrix[hist.name]->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY())));
                    if (diffMatrixRelativeFirst > TN::EpsilonComparison || diffMatrixRelativeLast > TN::EpsilonComparison) {
                        systematicsWithProblems.insert(tree);
                        std::cerr << "Error: Delta of pseudo-data does not match:"
                                  << " " << deltaMatrixRelative->GetBinContent(1, 1) << " " << (deltaMatrix->GetBinContent(1, 1) / nominalMatrix[hist.name]->GetBinContent(1, 1)) << " " << diffMatrixRelativeFirst
                                  << " " << deltaMatrixRelative->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY()) << " " << (deltaMatrix->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY()) / nominalMatrix[hist.name]->GetBinContent(finalMatrix->GetNbinsX(), finalMatrix->GetNbinsY())) << " " << diffMatrixRelativeLast
                                  << '\n';
                    }

                    const double diffMatrixRelativeFirstOU = std::abs(deltaMatrixRelative->GetBinContent(0, 1) - (deltaMatrix->GetBinContent(0, 1) / nominalMatrix[hist.name]->GetBinContent(0, 1)));
                    const double diffMatrixRelativeLastOU = std::abs(deltaMatrixRelative->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY()) - (deltaMatrix->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY()) / nominalMatrix[hist.name]->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY())));
                    if (diffMatrixRelativeFirstOU > TN::EpsilonComparison || diffMatrixRelativeLastOU > TN::EpsilonComparison) {
                        systematicsWithProblems.insert(tree);
                        std::cerr << "Error: Delta of pseudo-data under/overflow does not match:"
                                  << " " << deltaMatrixRelative->GetBinContent(0, 1) << " " << (deltaMatrix->GetBinContent(0, 1) / nominalMatrix[hist.name]->GetBinContent(0, 1)) << " " << diffMatrixRelativeFirstOU
                                  << " " << deltaMatrixRelative->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY()) << " " << (deltaMatrix->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY()) / nominalMatrix[hist.name]->GetBinContent(finalMatrix->GetNbinsX() + 1, finalMatrix->GetNbinsY())) << " " << diffMatrixRelativeLastOU
                                  << '\n';
                    }
                }
            }
        }

        out->Close();
    }

    if (!systematicsWithProblems.empty()) {
        std::cout << '\n'
                  << "Systematics with problems:\n";
        for (const std::string &sys : systematicsWithProblems) {
            std::cout << "  " << sys << '\n';
        }
    }

    return 0;
}
