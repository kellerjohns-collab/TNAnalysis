#include "common/Constants.h"
#include "common/FileSystemHelpers.h"
#include "common/Helpers.h"
#include "common/SystematicsHelpers.h"
#include "common/TimeStampStreambuf.h"
#include "common/ToolHelpers.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/enums/Systematics.h"
#include "common/errors/ConfigError.h"
#include "common/errors/IOError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/H1D.h"
#include "common/histograms/H2D.h"
#include "common/histograms/H3D.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "config/JobConfig.h"
#include "fill/FillAlgorithm.h"
#include "fill/FillManager.h"
#include "fill/RandomManager.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"
#include "fill/ml/BaseMLManager.h"
#include "fill/ml/ClassifierMLManager.h"
#include "fill/ml/FakesMLManager.h"
#include "tools/FakesManager.h"
#include "tools/ReweightingManager.h"
#include "tools/TTbarNNLOReweighting.h"

#include <TChain.h>
#include <TDirectory.h>
#include <TH1.h>
#include <TObject.h>
#include <TTree.h>

#include <docopt/docopt_value.h>

#include <cmath>
#include <cstdint>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis fill

Usage:
  tn_fill <config> <xsec> <id> <metadata> <input> <output> <type> <jobNumber> [--systematics <sys>] [--fakes <file>] [--reweighting <file>] [--unfolding-signal] [--ttbar-hf <file>] [--ttbar-reweighting <folder>] [--ttbar-reweighting-force] [--test]
  tn_fill (-h | --help)
  tn_fill --version

Options:
  -h --help                        Show help screen.
     --version                     Show version.
     --systematics <sys>           Systematics variation [default: Nominal].
     --fakes <file>                Fake scale factors input [default: ].
     --reweighting <file>          Special reweighting input (e.g. for unfolding stress tests) [default: ].
     --unfolding-signal            The input sample is an unfolding signal.
     --ttbar-hf <file>             TTbar heavy flavour input file [default: ].
     --ttbar-reweighting <folder>  TTbar reweighting input folder [default: ].
     --ttbar-reweighting-force     Force TTbar reweighting even if not configured.
     --test                        Run a test (100k events).
)";
} // namespace

int main(int argc, char **argv)
{
    namespace TN = TNAnalysis;

    const TN::TimeStampStreambuf buffer(std::cout);

    std::string config;
    std::string xsec;
    std::string id;
    std::string metadata;
    std::string input;
    std::string output;
    std::string type;
    uint16_t jobNumber{};
    std::string fakes;
    std::string reweighting;
    bool unfoldingSignal{};
    std::string ttbarHF;
    std::string ttbarReweighting;
    bool ttbarReweightingForce{};
    TN::Systematics::Type systematics = TN::Systematics::Unknown;
    std::string systematicsTree;
    bool test{};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        xsec = args["<xsec>"].asString();
        id = args["<id>"].asString();
        metadata = args["<metadata>"].asString();
        input = args["<input>"].asString();
        output = args["<output>"].asString();
        type = args["<type>"].asString();
        jobNumber = args["<jobNumber>"].asLong();
        fakes = args["--fakes"].asString();
        reweighting = args["--reweighting"].asString();
        unfoldingSignal = args["--unfolding-signal"].asBool();
        ttbarHF = args["--ttbar-hf"].asString();
        ttbarReweighting = args["--ttbar-reweighting"].asString();
        ttbarReweightingForce = args["--ttbar-reweighting-force"].asBool();
        std::vector<std::string> systematicsArgument = TN::stringSplit(args["--systematics"].asString(), '.');
        systematics = TN::Systematics::typeToEnum(systematicsArgument.front());
        if (systematicsArgument.size() > 1) {
            systematicsTree = systematicsArgument.back();
        }
        test = args["--test"].asBool();
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    const bool isMC = type != "data";

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(config, xsec);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

    if (ttbarReweightingForce) {
        configMgr->jobConfig()->setTtbarReweightingMode(TN::TTbarReweighting::Recursive);
    }

    configMgr->jobConfig()->setCurrentJobNumber(jobNumber);
    if (test) {
        if (systematics == TN::Systematics::Theory) {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            configMgr->jobConfig()->setEventsPerJob(10000);
        } else {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            configMgr->jobConfig()->setEventsPerJob(100000);
        }
    }

    // Bail if no files are provided
    if (input.empty()) {
        return TN::returnError(TN::IOError::InputNotFound);
    }

    // Open input metadata and input tree files
    int status{};
    std::unique_ptr<TFile> inMetadata = TN::FS::openFile(metadata, &status);
    if (status != 0) {
        return status;
    }

    // Sample info
    id = TN::stringSplit(id, '.').front();
    auto infoMgr = std::make_unique<TN::SampleInfoManager>(configMgr->xsections(), inMetadata.get(), isMC, id);

    // Open input tree files
    std::vector<std::string> inputFiles = TN::stringSplit(input, ',');
    bool filesPeeked{};
    for (const std::string &i : inputFiles) {
        const std::unique_ptr<TFile> f = TN::FS::openFile(i, &status);

        // Check the mode we're running
        if (!filesPeeked) {
            const std::unique_ptr<TTree> physicsTree(f->Get<TTree>("physics"));
            const std::unique_ptr<TTree> truthTree(f->Get<TTree>("truth"));
            if (truthTree != nullptr) {
                std::cout << "Running on truth nuples\n";
                infoMgr->setTruth(true);
            } else if (physicsTree == nullptr) {
                std::cout << "Running on lite nuples\n";
                infoMgr->setLite(true);
            }

            filesPeeked = true;
        }

        f->Close();
    }
    // special input file for the heavy flavour uncertainty
    const bool specialHF = isMC && (configMgr->jobConfig()->ttbarHFForce() || (systematics == TN::Systematics::HeavyFlavour && infoMgr->isTTbar()));
    std::unique_ptr<TFile> fileTTbarHF{};
    if (specialHF) {
        if (ttbarHF.empty()) {
            return TN::returnError(TN::ConfigError::ConfigurationLoadError);
        }
        fileTTbarHF = TN::FS::openFile(ttbarHF, &status);
        configMgr->globalConfig()->setStatEnhancementTT(TN::StatEnhancementTT::Disabled);
    }
    if (!specialHF && systematics == TN::Systematics::HeavyFlavour) {
        systematics = TN::Systematics::Nominal;
    }

    if (status != 0) {
        return status;
    }

    // Systematics
    if (systematics == TN::Systematics::Unknown) {
        return TN::returnError(TN::ConfigError::UnknownSystematics);
    }

    // Data has only fakes systematics
    if (!isMC && (systematics != TN::Systematics::Nominal && systematics != TN::Systematics::FakeFactors)) {
        return TN::returnError(TN::ConfigError::IncorrectSystematicsFakeFactors);
    }

    // Fakes systematics need fake factors definition
    if (systematics == TN::Systematics::FakeFactors && fakes.empty()) {
        return TN::returnError(TN::ConfigError::IncorrectSystematicsFakeFactorsMissing);
    }

    // Initialize systematics
    auto sysMgr = std::make_unique<TN::SystematicsManager>(configMgr.get(), systematics, inMetadata.get(), id, infoMgr->isTruth());
    if (systematics != TN::Systematics::Theory) {
        configMgr->jobConfig()->setEventsPerJob(configMgr->jobConfig()->eventsPerJob() / sysMgr->getSet(systematics).size());
    }

    // Now close the metadata file
    inMetadata->Close();
    inMetadata.reset();

    // Print job info
    std::cout << "Systematics group: " << TN::Systematics::typeToString(systematics) << '\n';
    std::cout << "Systematics list:";
    for (const TN::Systematics::Info &sys : sysMgr->getSet(systematics)) {
        if (sys.withoutSource) {
            continue;
        }

        std::cout << " " << sys.name;
    }
    std::cout << '\n';
    if (!systematicsTree.empty()) {
        std::cout << "Systematics in this job: " << systematicsTree << '\n';
    }
    std::cout << "Nominal weight: " << sysMgr->theoryNominalWeight() << '\n';
    if (sysMgr->theoryHasEWK()) {
        std::cout << "EWK nominal weight: " << sysMgr->theoryNominalWeightEWK() << '\n';
    }

    configMgr->jobConfig()->filterVariations(infoMgr.get());
    std::cout << "Variations:";
    for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
        std::cout << " " << v.name;
    }
    std::cout << '\n';

    std::set<std::string> suffixes;
    if (!fakes.empty() || configMgr->jobConfig()->getElectronFakesModelConfig() != nullptr) {
        suffixes.emplace("fakes");
    }

    const std::set<std::string> suffixesTheory = sysMgr->getSetPlain(TN::Systematics::Theory);

    const std::vector<TN::Histograms::H1D> &histograms1D
        = systematics == TN::Systematics::Theory && !suffixesTheory.empty()
              ? configMgr->jobConfig()->histograms1D(suffixesTheory, true, true)
              : configMgr->jobConfig()->histograms1D(suffixes, false, systematics != TN::Systematics::Nominal);
    std::vector<TN::Histograms::H2D> histograms2D
        = systematics == TN::Systematics::Theory && !suffixesTheory.empty()
              ? configMgr->jobConfig()->histograms2D(suffixesTheory, true, true)
              : configMgr->jobConfig()->histograms2D(suffixes, false, systematics != TN::Systematics::Nominal);
    if (systematics != TN::Systematics::Nominal && !unfoldingSignal) {
        histograms2D.clear();
    }
    const std::vector<TN::Histograms::H3D> &histograms3D = configMgr->jobConfig()->histograms3D();

    std::cout << "Input type: " << (isMC ? "MC" : "data") << '\n';
    std::cout << "Input tree files:\n";
    for (const std::string &i : inputFiles) {
        std::cout << '\t' << i << '\n';
    }
    std::cout << "Input metadata file: " << metadata << '\n';
    std::cout << "Output file: " << output << '\n';
    std::cout << "Events per job: " << configMgr->jobConfig()->eventsPerJob() << '\n';

    if (histograms1D.empty() && histograms2D.empty() && histograms3D.empty()
        && !TN::contains(TN::Fill::noHistRequired, configMgr->jobConfig()->fillMode())) {
        return TN::returnError(TN::ConfigError::NoHistogramsConfigured);
    }

    if (!histograms1D.empty()) {
        std::cout << "Filling 1D histograms: " << histograms1D.size() << '\n';
    }
    if (!histograms2D.empty()) {
        std::cout << "Filling 2D histograms: " << histograms2D.size() << '\n';
    }
    if (!histograms3D.empty()) {
        std::cout << "Filling 3D histograms: " << histograms3D.size() << '\n';
    }

    std::cout << "Lepton pt limits - ";
    if (configMgr->globalConfig()->leadingLeptonPairPtMin() > 0) {
        std::cout << "leading lepton pair: " << configMgr->globalConfig()->leadingLeptonPairPtMin() << ", ";
    }
    std::cout << "electrons: " << configMgr->globalConfig()->electronPtMin() << ", "
              << "muons: " << configMgr->globalConfig()->muonPtMin() << '\n';
    if (configMgr->globalConfig()->muonHighPtThreshold() > 0) {
        std::cout << "HighPt muons threshold: " << configMgr->globalConfig()->muonHighPtThreshold() << '\n';
    }
    std::cout << "Jet limits - "
              << "min pt: " << configMgr->globalConfig()->jetPtMin() << ", "
              << "max eta: " << configMgr->globalConfig()->jetEtaMax() << '\n';
    if (configMgr->jobConfig()->minJets() > 0) {
        std::cout << "Minimum number of jets: " << configMgr->jobConfig()->minJets() << '\n';
    }
    if (configMgr->jobConfig()->maxJets() >= 0) {
        std::cout << "Maximum number of jets: " << configMgr->jobConfig()->maxJets() << '\n';
    }
    std::cout << "Fakes calculation: " << !fakes.empty() << '\n';
    std::cout << "Fakes estimation mode: " << configMgr->jobConfig()->fakeEstimationMode() << '\n';
    if (!fakes.empty()) {
        std::cout << "Fake factor file: " << fakes << '\n';
    }
    std::cout << "Charge flip mode: " << configMgr->jobConfig()->chargeFlipMode() << '\n';
    if (!ttbarHF.empty() && specialHF) {
        std::cout << "Using ttbar heavy flavour information from " << ttbarHF << '\n';
    }
    if (!ttbarReweighting.empty() && configMgr->jobConfig()->ttbarReweightingMode() != TN::TTbarReweighting::Disabled) {
        std::cout << "Using ttbar reweighting information from " << ttbarReweighting << '\n';
    }

    std::unique_ptr<TN::FakesManager> fmgr;
    if (!fakes.empty()) {
        int status{};
        fmgr = std::make_unique<TN::FakesManager>(TN::FS::openFile(fakes, &status));
        if (status != 0) {
            return status;
        }
        fmgr->setEstimationMode(configMgr->jobConfig()->fakeEstimationMode(), configMgr->jobConfig()->minJets());
    }

    std::unique_ptr<TN::ReweightingManager> reweightingMgr;
    if (!reweighting.empty()) {
        int status{};
        reweightingMgr = std::make_unique<TN::ReweightingManager>(TN::FS::openFile(reweighting, &status));
        if (status != 0) {
            return status;
        }
    }

    std::unique_ptr<TN::TTbarNNLOReweighting> ttbarNNLO;
    if (!ttbarReweighting.empty() && configMgr->jobConfig()->ttbarReweightingMode() != TN::TTbarReweighting::Disabled) {
        ttbarNNLO = std::make_unique<TN::TTbarNNLOReweighting>(ttbarReweighting, TN::TTbarNNLOReweighting::sampleToId(id), 0, systematics == TN::Systematics::Theory);
    }

    // Handle random numbers
    std::unique_ptr<TN::RandomManager> rndmMgr;
    if (!configMgr->globalConfig()->signalMassRange().empty()) {
        rndmMgr = std::make_unique<TN::RandomManager>(jobNumber, inputFiles.front(), infoMgr->signalMasses(), configMgr->globalConfig()->signalMassRange(), infoMgr->isSignal());
    }

    // Handle ML models
    std::unique_ptr<TN::BinaryClassifierMLManager> binaryClassifierModelMgr;
    std::unique_ptr<TN::FakesMLManager> electronFakesModelMgr;

    if (configMgr->jobConfig()->useML()) {
        std::cout << "ONNX runtime version: " << TN::onnxruntime::version() << "\n";
        auto ortEnvironment = TN::onnxruntime::createEnvironment();

        if (configMgr->jobConfig()->getBinaryClassifierModelConfig() != nullptr) {
            const auto classifierModelConfig = *configMgr->jobConfig()->getBinaryClassifierModelConfig();
            std::cout << "Using binary classifier ML model: " << classifierModelConfig.onnxName << "\n";
            binaryClassifierModelMgr = std::make_unique<TN::BinaryClassifierMLManager>(classifierModelConfig.onnxName, classifierModelConfig.modelPath, classifierModelConfig.metadataPath, ortEnvironment.get());
            std::cout << binaryClassifierModelMgr->modelInfo();
        }

        if (configMgr->jobConfig()->getElectronFakesModelConfig() != nullptr) {
            if (!fakes.empty() || electronFakesModelMgr != nullptr) {
                TN::returnError(TN::ConfigError::MLConfigurationError);
            }

            const auto electronFakesModelConfigs = *configMgr->jobConfig()->getElectronFakesModelConfig();
            std::cout << "Using electron fakes ML models:\n";
            for (const auto &modelConfig : electronFakesModelConfigs) {
                std::cout << modelConfig.onnxName << "\n";
            }

            electronFakesModelMgr = std::make_unique<TN::FakesMLManager>(electronFakesModelConfigs, ortEnvironment.get());
            std::cout << electronFakesModelMgr->modelInfo();
        }
    }

    // Create the output file
    std::unique_ptr<TFile> out = TN::FS::createFile(output, false, &status);
    if (status != 0) {
        return status;
    }

    // Loop over all trees
    std::set<TN::Systematics::Info> list = sysMgr->getSet(systematics);
    if (systematics == TN::Systematics::Theory) {
        list.clear();
        list.emplace(TN::Systematics::Theory, sysMgr->setupTheory(id, infoMgr->isTruth()));
    }
    for (const TN::Systematics::Info &sysInfo : list) {
        if (!systematicsTree.empty() && sysInfo.name != systematicsTree) {
            continue;
        }

        if (sysInfo.withoutSource) {
            continue;
        }

        sysMgr->setCurrent(sysInfo);

        std::cout << '\n'
                  << "Processing systematics: " << sysInfo.name << '\n';

        // Define which input tree to use
        std::string treeName{"physics"};
        if (infoMgr->isTruth()) {
            treeName = "truth";
        } else if (infoMgr->isLite()) {
            if (sysInfo.type == TN::Systematics::FakeFactors) {
                treeName = std::string(TN::Systematics::TreeNominal) + "/physics";
            } else {
                treeName = sysInfo.tree + "/physics";
            }
        }

        // Create chain
        auto chain = std::make_unique<TChain>(treeName.c_str());
        chain->ResetBit(kMustCleanup);
        for (const std::string &i : inputFiles) {
            chain->Add(i.c_str());
        }

        // Add friend tree if needed
        if (fileTTbarHF != nullptr) {
            auto *friendTree = fileTTbarHF->Get<TTree>("truth");
            chain->AddFriend(friendTree, "HF");
            friendTree->BuildIndex("runNumber", "eventNumber");
        }

        // Compute number of jobs
        const uint64_t entries = chain->GetEntries();
        const int jobs = std::ceil(static_cast<double>(entries) / static_cast<double>(configMgr->jobConfig()->eventsPerJob()));

        // Prepare for output
        TDirectory *folder = out->mkdir(sysInfo.name.c_str());
        folder->cd();

        // Create fill algorithm
        auto fillMgr = std::make_unique<TN::FillManager>(configMgr.get(), infoMgr.get(), sysMgr.get(), std::move(chain));

        if (rndmMgr) {
            std::cout << "Setting random number generator" << '\n';
            fillMgr->algorithm()->setRandomManager(rndmMgr.get());
        }

        // Prepare histograms
        fillMgr->algorithm()->histograms().fill(histograms1D);
        fillMgr->algorithm()->histograms().fill(histograms2D);
        fillMgr->algorithm()->histograms().fill(histograms3D);

        if (fmgr) {
            fillMgr->algorithm()->setFakesManager(fmgr.get());
        }
        if (reweightingMgr) {
            fillMgr->algorithm()->setReweightingManager(reweightingMgr.get());
        }
        if (ttbarNNLO) {
            fillMgr->algorithm()->setTTbarNNLOReweighting(ttbarNNLO.get());
        }
        if (binaryClassifierModelMgr) {
            fillMgr->algorithm()->setMLBinaryClassifierManager(binaryClassifierModelMgr.get());
        }
        if (electronFakesModelMgr) {
            fillMgr->algorithm()->setMLElectronFakesManager(electronFakesModelMgr.get());
        }

        // Execute
        fillMgr->algorithm()->execute();

        // Postprocess and write cutflow and histograms
        fillMgr->algorithm()->postprocessInclusive();
        fillMgr->algorithm()->writeCutFlow(folder);
        fillMgr->algorithm()->writeHistograms(folder);

        // Write metadata for nominal
        if (systematics == TN::Systematics::Nominal) {
            TDirectory *metadataFolder = folder->mkdir("metadata");
            metadataFolder->cd();

            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            auto meta = std::make_unique<TH1D>("weights", "weights", 2, 0.5, 2.5);
            meta->GetXaxis()->SetBinLabel(TN::MetadataBinInitialSumOfWeights, "initialSumOfWeights");
            meta->GetXaxis()->SetBinLabel(TN::MetadataBinInitialSumOfSquaredWeights, "initialSumOfSquaredWeights");
            if (infoMgr->isMC()) {
                meta->SetBinContent(TN::MetadataBinInitialSumOfWeights, infoMgr->totalInitialSumOfWeights() / static_cast<double>(jobs));
                meta->SetBinContent(TN::MetadataBinInitialSumOfSquaredWeights, infoMgr->totalInitialSumOfSquaredWeights() / static_cast<double>(jobs));
            }
            meta->Write();
        }
    }

    out->Close();

    return 0;
}
