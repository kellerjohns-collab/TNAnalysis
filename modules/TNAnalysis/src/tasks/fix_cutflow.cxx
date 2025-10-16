#include "common/FileSystemHelpers.h"
#include "common/ToolHelpers.h"
#include "common/Variation.h"
#include "common/errors/ConfigError.h"
#include "common/errors/IOError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "config/ConfigManager.h"
#include "config/JobConfig.h"

#include <TH1.h>
#include <TKey.h>
#include <TObject.h>

#include <docopt/docopt_value.h>

#include <map>
#include <memory>
#include <stdexcept>
#include <string>

namespace
{
const char *USAGE =
    R"(TNAnalysis fix_cutflow

Usage:
  tn_fix_cutflow <config> <input>
  tn_fix_cutflow (-h | --help)
  tn_fix_cutflow --version

Options:
  -h --help        Show help screen.
     --version     Show version.
)";
} // namespace

int main(int argc, char **argv)
{
    namespace TN = TNAnalysis;

    std::string config;
    std::string input;

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        input = args["<input>"].asString();
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    // Initialize config
    auto configMgr = std::make_unique<TN::ConfigManager>(config);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

    // Open input file
    int status{};
    std::unique_ptr<TFile> f = TN::FS::createFile(input, true, &status);
    if (status != 0) {
        return status;
    }

    int count = 0;
    for (TObject *obj : *f->GetListOfKeys()) {
        auto *key = dynamic_cast<TKey *>(obj);
        const std::string keyName = key->GetName();
        if (!key->IsFolder()) {
            continue;
        }

        TDirectory *d = f->GetDirectory(key->GetName());
        TDirectory *folder = d->GetDirectory("cutflow");
        if (folder == nullptr) {
            if (keyName.find("Theory") != std::string::npos) {
                count++;
                continue;
            }

            return TN::returnError(TN::IOError::InputCutflowMissing);
        }

        folder->cd();
        folder->Delete("*normalized;*");

        constexpr double MAX_CUTFLOW = 1.04;
        for (const TN::Variation &v : configMgr->jobConfig()->variations()) {
            std::string name;
            if (!v.name.empty()) {
                name = v.name + "_";
            }

            std::unique_ptr<TH1> cutFlow(folder->Get<TH1>((name + "cutflow_fill").c_str()));
            if (cutFlow == nullptr) {
                continue;
            }

            std::unique_ptr<TH1> cutFlowWeighted(folder->Get<TH1>((name + "cutflow_fill_weighted").c_str()));
            std::unique_ptr<TH1> cutFlowNormalized(dynamic_cast<TH1 *>(cutFlow->Clone((name + "cutflow_fill_normalized").c_str())));
            std::unique_ptr<TH1> cutFlowWeightedNormalized(dynamic_cast<TH1 *>(cutFlowWeighted->Clone((name + "cutflow_fill_weighted_normalized").c_str())));
            cutFlowNormalized->Scale(1.0 / cutFlow->GetBinContent(1));
            cutFlowWeightedNormalized->Scale(1.0 / cutFlowWeighted->GetBinContent(1));
            cutFlowNormalized->SetMinimum(0);
            cutFlowNormalized->SetMaximum(MAX_CUTFLOW);
            cutFlowWeightedNormalized->SetMinimum(0);
            cutFlowWeightedNormalized->SetMaximum(MAX_CUTFLOW);
            cutFlowNormalized->Write();
            cutFlowWeightedNormalized->Write();
        }

        count++;
    }

    if (count == 0) {
        return TN::returnError(TN::IOError::InputCutflowMissing);
    }

    f->Close();

    return 0;
}
