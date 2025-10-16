#ifndef TN_TESTHELPERS_
#define TN_TESTHELPERS_

#include <TChain.h>
#include <TFile.h>

#include <memory>
#include <string>

namespace TNAnalysis::Test
{

std::string configSingleLepton();
std::string configDiLeptonLegacy();
std::string xsec();

std::unique_ptr<TFile> metadataFile();
std::unique_ptr<TFile> metadataFileLegacy();
std::string treeFilePath();
std::string treeFilePathLegacy();
std::unique_ptr<TChain> chain(const std::string &file);

} // namespace TNAnalysis::Test

#endif // TN_TESTHELPERS_
