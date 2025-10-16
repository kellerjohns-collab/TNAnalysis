#include "common/FileSystemHelpers.h"
#include "common/ToolHelpers.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"

#include <TKey.h>
#include <TObject.h>
#include <TTree.h>

#include <docopt/docopt_value.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>

namespace
{
const char *USAGE =
    R"(TNAnalysis jobs

Usage:
  tn_jobs <input> [<events>] [<output>]
  tn_jobs (-h | --help)
  tn_jobs --version

Options:
  -h --help        Show help screen.
     --version     Show version.
)";
} // namespace

int main(int argc, char **argv)
{
    namespace TN = TNAnalysis;

    std::string input;
    uint64_t events{};
    std::string output;

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        input = args["<input>"].asString();
        if (args["<events>"].isLong()) {
            events = args["<events>"].asLong();
        }
        if (args["<output>"].isString()) {
            output = args["<output>"].asString();
        }
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    int status{};
    std::unique_ptr<TFile> inTree = TN::FS::openFile(input, &status);
    if (status != 0) {
        return status;
    }

    int jobs{};
    uint64_t entries{};
    std::unique_ptr<TTree> T(inTree->Get<TTree>("physics"));
    if (T == nullptr) {
        T.reset(inTree->Get<TTree>("truth"));
    }

    if (T == nullptr) {
        for (TObject *obj : *(inTree->GetListOfKeys())) {
            auto *key = dynamic_cast<TKey *>(obj);
            if (!key->IsFolder()) {
                continue;
            }

            const std::string tree = key->GetName();
            T.reset(inTree->Get<TTree>((tree + "/physics").c_str()));

            entries = std::max(static_cast<uint64_t>(T->GetEntries()), entries);
            if (events > 0) {
                jobs = std::ceil(static_cast<double>(entries) / static_cast<double>(events));
            }
        }
    } else {
        entries = T->GetEntries();
        if (events > 0) {
            jobs = std::ceil(static_cast<double>(entries) / static_cast<double>(events));
        }
    }

    if (entries == 0) {
        std::cerr << "Warning: File does not contain any events\n";
    }

    if (!output.empty()) {
        std::ofstream out;
        out.open(output, std::ios::out | std::ios::trunc);
        if (jobs > 0) {
            out << jobs << '\n';
        }
        out << entries << '\n';
        if (events > 0) {
            out << events << '\n';
        }
        out.close();
    } else {
        if (jobs > 0) {
            std::cout << jobs << '\n';
        }
        std::cout << entries << '\n';
        if (events > 0) {
            std::cout << events << '\n';
        }
    }

    return 0;
}
