#include "common/FileSystemHelpers.h"
#include "common/SystematicsHelpers.h"
#include "common/ToolHelpers.h"
#include "common/enums/Systematics.h"
#include "common/errors/ConfigError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "fill/SystematicsManager.h"

#include <docopt/docopt_value.h>

#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis dump systematics

Usage:
  tn_dump_systematics <config> <metadata> <id> [<systematics>] [--detailed]
  tn_dump_systematics (-h | --help)
  tn_dump_systematics --version

Options:
  -h --help               Show help screen.
     --version            Show version.
     --detailed           Print detailed systematics list.
)";
} // namespace

int main(int argc, char **argv)
{
    namespace TN = TNAnalysis;
    namespace S = TNAnalysis::Systematics;

    std::string config;
    std::string metadata;
    std::string id;
    S::Type systematics = S::Unknown;
    bool detailed{};

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        metadata = args["<metadata>"].asString();
        id = args["<id>"].asString();
        if (args["<systematics>"]) {
            systematics = S::typeToEnum(args["<systematics>"].asString());
        }
        if (args["--detailed"]) {
            detailed = args["--detailed"].asBool();
        }
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    // Open input metadata file
    int status{};
    std::unique_ptr<TFile> inMetadata = TN::FS::openFile(metadata, &status);
    if (status != 0) {
        return status;
    }

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(config);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

    // Initialize systematics
    auto sysMgr = std::make_unique<TN::SystematicsManager>(configMgr.get(), systematics, inMetadata.get(), id, true);
    std::vector<S::Type> allTypes{
        S::Theory,
        S::JESCalibration,
        S::JERCalibration,
        S::JetEfficiency,
        S::FTagEfficiency,
        S::EgammaCalibration,
        S::ElectronEfficiency,
        S::MuonCalibration,
        S::MuonEfficiency,
        S::MET,
        S::PileUp,
    };

    if (systematics != S::Unknown) {
        allTypes.clear();
        allTypes.push_back(systematics);
    }

    for (const S::Type type : allTypes) {
        if (detailed) {
            std::cout << "Systematics group: " << S::typeToString(type) << '\n';
            std::cout << "Systematics list:\n";
        }
        for (const S::Info &sys : sysMgr->getSet(type)) {
            if (detailed) {
                std::cout << "    " << sys.name << '\n';
            } else {
                std::cout << sys.name << '\n';
            }
        }
        if (detailed) {
            std::cout << '\n';
        }
    }

    if (systematics == S::Theory) {
        std::vector<S::Category> theoryList;
        if (!sysMgr->theorySplitScale()) {
            theoryList.push_back(S::TheoryScaleCombined);
        } else {
            theoryList.push_back(S::TheoryScaleRenormalisation);
            theoryList.push_back(S::TheoryScaleFactorisation);
        }
        if (configMgr->globalConfig()->usePDF4LHC()) {
            theoryList.push_back(S::TheoryPDF4LHCAlphaSVariation);
        } else {
            theoryList.push_back(S::TheoryPDFAlphaSVariation);
            theoryList.push_back(S::TheoryPDFChoice);
        }
        theoryList.push_back(S::TheoryEWK);
        theoryList.push_back(S::TheoryISR);
        theoryList.push_back(S::TheoryFSR);

        for (const S::Category category : theoryList) {
            const std::set<S::TheoryInfo> &theorySet = sysMgr->getTheorySet(category);
            if (theorySet.empty()) {
                continue;
            }

            std::cout << "Theory systematics details: \n";
            std::cout << "Systematics category: " << S::categoryToString(category) << '\n';
            std::cout << "Systematics list:\n";
            for (const S::TheoryInfo &sys : theorySet) {
                std::cout << "    " << sys << '\n';
            }
            std::cout << '\n';
        }
    }

    inMetadata->Close();

    return 0;
}
