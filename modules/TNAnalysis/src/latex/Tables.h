#ifndef TN_TABLES_
#define TN_TABLES_

#include "common/enums/Config.h"
#include "common/histograms/Source.h"

#include <TH1.h>

#include <fstream>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace TNAnalysis
{

void tableYields(LeptonChannel::Type channel,
                 LeptonSign::Type sign,
                 const std::string &filename,
                 const std::string &histNameBase,
                 const std::string &alternativeBase,
                 const std::unordered_map<std::string, std::string> &alternativesSuffixes,
                 TH1 *data,
                 const std::unordered_map<std::string, TH1 *> &totalPredictionMap,
                 const std::vector<Histograms::Source> &predictions,
                 const std::unordered_map<std::string, std::vector<TH1 *>> &predictionHistsMap,
                 const std::vector<Histograms::Source> &signals,
                 const std::vector<std::unique_ptr<TH1>> &signalHists);
std::string readTableYields(const std::string &filename,
                            std::unordered_map<std::string, std::pair<double, double>> *yields,
                            bool hasMultipleSigns = false);
void writeTableYields(std::ofstream &out,
                      const std::string &label,
                      const std::unordered_map<std::string, std::pair<double, double>> &yields,
                      const std::vector<Histograms::Source> &predictions,
                      const std::vector<Histograms::Source> &signals,
                      bool hasMultipleSigns = false);

void tableCutflow(LeptonChannel::Type channel,
                  LeptonSign::Type sign,
                  const std::string &filename,
                  const std::string &sampleId,
                  TH1 *cutflow,
                  TH1 *cutflowWeighted);
std::string readTableCutflow(const std::string &filename,
                             std::vector<std::string> *labels,
                             std::unordered_map<std::string, double> *cutflow,
                             bool hasMultipleSigns = false);
void writeTableCutflow(std::ofstream &out,
                       const std::string &label,
                       const std::vector<std::string> &labels,
                       const std::unordered_map<std::string, double> &cutflow,
                       bool hasMultipleSigns = false,
                       bool outputEfficiency = false);
void writeTableCutflowFull(std::ofstream &out,
                           const std::string &label,
                           const std::vector<std::string> &labels,
                           const std::vector<std::string> &samples,
                           const std::unordered_map<std::string, std::unordered_map<std::string, double>> &cutflows);

void tableChiSq(const std::string &filename,
                const std::vector<std::string> &observables,
                const std::vector<std::string> &predictions,
                const std::map<std::pair<std::string, std::string>, double> &chisq,
                const std::map<std::pair<std::string, std::string>, int> &ndf,
                const std::map<std::pair<std::string, std::string>, double> &pval);
}; // namespace TNAnalysis

#endif // TN_TABLES_
