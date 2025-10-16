#include "common/FileSystemHelpers.h"

#include "common/Helpers.h"
#include "common/errors/IOError.h"
#include "common/errors/Utils.h"
#include "common/histograms/Source.h"

#include <TFile.h>

#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis::FS
{

std::unique_ptr<TFile> openFile(const std::filesystem::path &path,
                                int *status)
{
    if (status != nullptr && *status != 0) {
        return nullptr;
    }

    auto file = std::unique_ptr<TFile>(TFile::Open(path.c_str()));
    if (!file || !file->IsOpen()) {
        std::cerr << "Problems opening " << path << '\n';
        if (status != nullptr) {
            *status = returnError(IOError::InputNotFound);
        }
        return nullptr;
    }

    return file;
}

std::unique_ptr<TFile> createFile(const std::filesystem::path &path,
                                  bool update,
                                  int *status)
{
    if (status != nullptr && *status != 0) {
        return nullptr;
    }

    auto file = std::make_unique<TFile>(path.c_str(), update ? "update" : "recreate");
    if (!file || !file->IsOpen()) {
        std::cerr << "Problems writing " << path << '\n';
        if (status != nullptr) {
            *status = returnError(IOError::OutputError);
        }
        return nullptr;
    }

    return file;
}

void openFiles(Histograms::Source *source,
               const std::string &inputFolder,
               bool systematics,
               bool optional,
               int *status)
{
    if (status != nullptr && *status != 0) {
        return;
    }

    const std::filesystem::path inputPath(inputFolder);
    std::vector<std::filesystem::path> filePaths;
    if (systematics) {
        for (const std::filesystem::path &p : findFiles(source->sample->id, inputFolder)) {
            filePaths.emplace_back(p);
        }
    } else {
        filePaths.emplace_back(inputPath / (source->sample->id + ".Nominal.root"));
    }

    for (const std::filesystem::path &filePath : filePaths) {
        if (!std::filesystem::exists(filePath)) {
            if (!optional) {
                std::cerr << filePath << " does not exist\n";
                if (status != nullptr) {
                    *status = returnError(IOError::InputNotFound);
                }
            }
            return;
        }

        auto file = std::unique_ptr<TFile>(TFile::Open(filePath.c_str()));
        if (!file || !file->IsOpen()) {
            if (!optional) {
                std::cerr << "Problems opening " << filePath << '\n';
                if (status != nullptr) {
                    *status = returnError(IOError::InputNotFound);
                }
            }
            return;
        }

        source->files.emplace_back(std::move(file));
    }
}

std::vector<std::filesystem::path> findFiles(const std::string &baseName,
                                             const std::string &inputFolder)
{
    std::vector<std::filesystem::path> files;
    for (const std::filesystem::directory_entry &p : std::filesystem::directory_iterator(inputFolder)) {
        if (!p.path().filename().string().starts_with(baseName + ".")) {
            continue;
        }

        // Legacy check
        if (p.path().filename().string().find(".Syst.") != std::string::npos) {
            continue;
        }

        // Theory systematics
        if (p.path().filename().string().find("Temp") != std::string::npos) {
            continue;
        }

        files.emplace_back(p.path());
    }

    return files;
}

std::vector<std::filesystem::path> findTheory(const std::string &sample,
                                              const std::string &inputFolder)
{
    std::vector<std::filesystem::path> files;
    for (const std::filesystem::directory_entry &p : std::filesystem::directory_iterator(inputFolder)) {
        // Theory systematics
        if (p.path().filename().string().find("TempTheory") == std::string::npos
            && p.path().filename().string().find("HeavyFlavour") == std::string::npos) {
            continue;
        }

        // DR/DS hack
        bool isDRDS{};
        if (sample.ends_with("_DR_dyn")) {
            const std::string altDyn1 = replaceAll(sample, "_DR", "_DS") + ".";
            isDRDS = p.path().filename().string().starts_with(altDyn1);
        }

        if (!isDRDS
            && (!p.path().filename().string().starts_with(sample)
                || (sample.find("dyn") == std::string::npos && p.path().filename().string().find("dyn") != std::string::npos)
                || (sample == "ttbar_enhanced" && p.path().filename().string().find("MiNNLO") != std::string::npos))) {
            continue;
        }

        files.emplace_back(p.path());
    }

    return files;
}

} // namespace TNAnalysis::FS
