#include "common/FileSystemHelpers.h"
#include "common/Helpers.h"
#include "common/ToolHelpers.h"
#include "common/errors/ConfigError.h"
#include "common/errors/IOError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"

#include <TH1.h>
#include <TH3.h>
#include <TKey.h>
#include <TObject.h>
#include <TROOT.h>

#include <docopt/docopt_value.h>

#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis merge_fake_factors

Usage:
  tn_merge_fake_factors <inputFile1> <inputFile2> <outputFile>
  tn_merge_fake_factors (-h | --help)
  tn_merge_fake_factors --version

Options:
  -h --help             Show help screen.
     --version          Show version.
)";
} // namespace

int main(int argc, char **argv)
{
    namespace TN = TNAnalysis;

    std::string inputFile1;
    std::string inputFile2;
    std::string outputFile;

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        inputFile1 = args["<inputFile1>"].asString();
        inputFile2 = args["<inputFile2>"].asString();
        outputFile = args["<outputFile>"].asString();
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    // Common global config
    gROOT->SetBatch(true);
    TH1::AddDirectory(false);

    // Open files
    int status{};
    std::unique_ptr<TFile> inFile1 = TN::FS::openFile(inputFile1, &status);
    std::unique_ptr<TFile> inFile2 = TN::FS::openFile(inputFile2, &status);
    std::unique_ptr<TFile> outFile = TN::FS::createFile(outputFile, false, &status);
    if (status != 0) {
        return status;
    }

    for (TObject *obj : *inFile1->GetListOfKeys()) {
        auto *key = dynamic_cast<TKey *>(obj);
        const std::string keyName = key->GetName();
        if (!key->IsFolder()) {
            continue;
        }

        TDirectory *d1 = inFile1->GetDirectory(key->GetName());
        TDirectory *f1 = d1->GetDirectory("hist");
        TDirectory *d2 = inFile2->GetDirectory(key->GetName());
        if (d2 == nullptr) {
            std::cerr << keyName << " missing in " << inputFile2 << '\n';
            return TN::returnError(TN::IOError::InputHistogramMissing);
        }
        TDirectory *f2 = d2->GetDirectory("hist");
        if (f2 == nullptr) {
            std::cerr << keyName << "/hist missing in " << inputFile2 << '\n';
            return TN::returnError(TN::IOError::InputHistogramMissing);
        }

        TDirectory *outFolder = outFile->mkdir(key->GetName());
        outFolder = outFolder->mkdir("hist");

        for (TObject *obj : *f1->GetListOfKeys()) {
            auto *key = dynamic_cast<TKey *>(obj);
            const std::string keyName = key->GetName();
            if (key->IsFolder()) {
                continue;
            }

            auto h1 = std::unique_ptr<TH3>(f1->Get<TH3D>(key->GetName()));
            auto h2 = std::unique_ptr<TH3>(f2->Get<TH3D>(key->GetName()));
            if (h1 == nullptr && h2 == nullptr) {
                continue;
            }

            if (h1 == nullptr) {
                std::cerr << keyName << " missing in " << inputFile1 << '\n';
                return TN::returnError(TN::IOError::InputHistogramMissing);
            }
            if (h2 == nullptr) {
                std::cerr << keyName << " missing in " << inputFile2 << '\n';
                return TN::returnError(TN::IOError::InputHistogramMissing);
            }

            std::cout << keyName << '\n';

            // Get bins
            std::vector<double> binEdgesX1;
            std::vector<double> binEdgesY1;
            std::vector<double> binEdgesZ1;

            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            binEdgesX1.assign(h1->GetXaxis()->GetXbins()->GetArray(), h1->GetXaxis()->GetXbins()->GetArray() + h1->GetXaxis()->GetNbins() + 1);
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            binEdgesY1.assign(h1->GetYaxis()->GetXbins()->GetArray(), h1->GetYaxis()->GetXbins()->GetArray() + h1->GetYaxis()->GetNbins() + 1);
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            binEdgesZ1.assign(h1->GetZaxis()->GetXbins()->GetArray(), h1->GetZaxis()->GetXbins()->GetArray() + h1->GetZaxis()->GetNbins() + 1);

            std::vector<double> binEdgesX2;
            std::vector<double> binEdgesY2;
            std::vector<double> binEdgesZ2;

            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            binEdgesX2.assign(h2->GetXaxis()->GetXbins()->GetArray(), h2->GetXaxis()->GetXbins()->GetArray() + h2->GetXaxis()->GetNbins() + 1);
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            binEdgesY2.assign(h2->GetYaxis()->GetXbins()->GetArray(), h2->GetYaxis()->GetXbins()->GetArray() + h2->GetYaxis()->GetNbins() + 1);
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            binEdgesZ2.assign(h2->GetZaxis()->GetXbins()->GetArray(), h2->GetZaxis()->GetXbins()->GetArray() + h2->GetZaxis()->GetNbins() + 1);

            if (!TN::isEqual(binEdgesY1, binEdgesY2) || !TN::isEqual(binEdgesZ1, binEdgesZ2)) {
                return TN::returnError(TN::ConfigError::HistogramBinningMismatch);
            }

            std::unique_ptr<TH3> low;
            std::unique_ptr<TH3> high;
            std::vector<double> binEdgesX;
            int breakPoint{};
            if (binEdgesX1.front() > binEdgesX2.front()) {
                for (const double d : binEdgesX2) {
                    if (d >= binEdgesX1.front()) {
                        break;
                    }
                    binEdgesX.push_back(d);
                }
                breakPoint = static_cast<int>(binEdgesX.size());
                binEdgesX.insert(binEdgesX.end(), binEdgesX1.begin(), binEdgesX1.end());

                low = std::move(h2);
                high = std::move(h1);
            } else {
                for (const double d : binEdgesX1) {
                    if (d >= binEdgesX2.front()) {
                        break;
                    }
                    binEdgesX.push_back(d);
                }
                breakPoint = static_cast<int>(binEdgesX.size());
                binEdgesX.insert(binEdgesX.end(), binEdgesX2.begin(), binEdgesX2.end());

                low = std::move(h1);
                high = std::move(h2);
            }

            std::cout << '\t' << breakPoint << " " << binEdgesX.at(breakPoint) << '\n';

            // Merge histograms
            auto h = std::make_unique<TH3D>(key->GetName(), key->GetName(), binEdgesX.size() - 1, binEdgesX.data(), binEdgesY1.size() - 1, binEdgesY1.data(), binEdgesZ1.size() - 1, binEdgesZ1.data());
            for (int i = 1; i <= breakPoint; i++) {
                for (int j = 1; j <= h->GetNbinsY(); j++) {
                    for (int k = 1; k <= h->GetNbinsZ(); k++) {
                        h->SetBinContent(i, j, k, low->GetBinContent(i, j, k));
                        h->SetBinError(i, j, k, low->GetBinError(i, j, k));
                    }
                }
            }
            for (int i = breakPoint + 1; i <= h->GetNbinsX(); i++) {
                for (int j = 1; j <= h->GetNbinsY(); j++) {
                    for (int k = 1; k <= h->GetNbinsZ(); k++) {
                        h->SetBinContent(i, j, k, high->GetBinContent(i - breakPoint, j, k));
                        h->SetBinError(i, j, k, high->GetBinError(i - breakPoint, j, k));
                    }
                }
            }

            outFolder->cd();
            h->Write();
        }
    }

    outFile->Close();

    return 0;
}
