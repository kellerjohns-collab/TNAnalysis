#include "TestHelpers.h"

#include "common/errors/Exceptions.h"
#include "common/errors/IOError.h"

#include <TChain.h>
#include <TFile.h>

#include <cstdlib>
#include <memory>
#include <string>

namespace TNAnalysis::Test
{

std::string configSingleLepton()
{
    char *envPath = std::getenv("TNANALYSIS");
    if (envPath == nullptr) {
        throw RuntimeError("TNANALYSIS", IOError::InputNotFound);
    }

    std::string path(envPath);
    path.append("/data/");

    return path + "test_config_singlelep.json";
}

std::string configDiLeptonLegacy()
{
    char *envPath = std::getenv("TNANALYSIS");
    if (envPath == nullptr) {
        throw RuntimeError("TNANALYSIS", IOError::InputNotFound);
    }

    std::string path(envPath);
    path.append("/data/");

    return path + "test_config_legacy_dilep.json";
}

std::string xsec()
{
    char *envPath = std::getenv("TNANALYSIS");
    if (envPath == nullptr) {
        throw RuntimeError("TNANALYSIS", IOError::InputNotFound);
    }

    std::string path(envPath);
    path.append("/data/");

    return path + "test_xsec.json";
}

std::unique_ptr<TFile> metadataFile()
{
    char *envPath = std::getenv("TNANALYSIS_TEST_DATA");
    if (envPath == nullptr) {
        throw RuntimeError("TNANALYSIS_TEST_DATA", IOError::InputNotFound);
    }

    const std::string path(envPath);
    const std::string fileName = path + "/ttH_metadata.root";

    auto file = std::unique_ptr<TFile>(TFile::Open(fileName.c_str()));
    if (file == nullptr || !file->IsOpen()) {
        throw RuntimeError(fileName, IOError::InputNotFound);
    }
    return file;
}

std::unique_ptr<TFile> metadataFileLegacy()
{
    char *envPath = std::getenv("TNANALYSIS_TEST_DATA");
    if (envPath == nullptr) {
        throw RuntimeError("TNANALYSIS_TEST_DATA", IOError::InputNotFound);
    }

    const std::string path(envPath);
    const std::string fileName = path + "/legacy_diboson_metadata.root";

    auto file = std::unique_ptr<TFile>(TFile::Open(fileName.c_str()));
    if (file == nullptr || !file->IsOpen()) {
        throw RuntimeError(fileName, IOError::InputNotFound);
    }
    return file;
}

std::string treeFilePath()
{
    char *envPath = std::getenv("TNANALYSIS_TEST_DATA");
    if (envPath == nullptr) {
        throw RuntimeError("TNANALYSIS_TEST_DATA", IOError::InputNotFound);
    }

    const std::string path(envPath);
    return path + "/ttH_tree.root";
}

std::string treeFilePathLegacy()
{
    char *envPath = std::getenv("TNANALYSIS_TEST_DATA");
    if (envPath == nullptr) {
        throw RuntimeError("TNANALYSIS_TEST_DATA", IOError::InputNotFound);
    }

    const std::string path(envPath);
    return path + "/legacy_diboson_tree.root";
}

std::unique_ptr<TChain> chain(const std::string &file)
{
    auto chain = std::make_unique<TChain>("physics");
    chain->AddFile(file.c_str());
    return chain;
}

} // namespace TNAnalysis::Test
