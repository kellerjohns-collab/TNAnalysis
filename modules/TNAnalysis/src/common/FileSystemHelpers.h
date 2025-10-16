#ifndef TN_FILESYSTEMHELPERS_
#define TN_FILESYSTEMHELPERS_

#include "common/histograms/Source.h"

#include <TFile.h>

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace TNAnalysis::FS
{

std::unique_ptr<TFile> openFile(const std::filesystem::path &path,
                                int *status);
std::unique_ptr<TFile> createFile(const std::filesystem::path &path,
                                  bool update,
                                  int *status);
void openFiles(Histograms::Source *source,
               const std::string &inputFolder,
               bool systematics,
               bool optional,
               int *status);
std::vector<std::filesystem::path> findFiles(const std::string &baseName,
                                             const std::string &inputFolder);
std::vector<std::filesystem::path> findTheory(const std::string &sample,
                                              const std::string &inputFolder);

} // namespace TNAnalysis::FS

#endif // TN_FILESYSTEMHELPERS_
