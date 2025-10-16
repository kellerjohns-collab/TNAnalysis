#ifndef TN_ERRORS_
#define TN_ERRORS_

#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <TH2.h>
#include <THStack.h>

#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis
{
std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(THStack *stack,
                                                         const std::string &title,
                                                         bool addStatError);
std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(THStack *stack,
                                                         const std::string &title,
                                                         const std::vector<std::unique_ptr<THStack>> &list,
                                                         bool addStatError);
std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(THStack *stack,
                                                         const std::string &title,
                                                         const std::vector<THStack *> &list,
                                                         bool addStatError);
std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(const TH1 *hist,
                                                         const std::string &title,
                                                         const std::vector<std::unique_ptr<TH1>> &list,
                                                         bool addStatError);
std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(const TH1 *hist,
                                                         const std::string &title,
                                                         const std::vector<TH1 *> &list,
                                                         bool addStatError);
std::unique_ptr<TGraphAsymmErrors> createUncertaintyBand(const std::vector<TH1 *> &list,
                                                         const std::string &title,
                                                         bool addStatError);
std::unique_ptr<TGraphAsymmErrors> createEnvelopeBand(const std::vector<TH1 *> &list);
std::pair<std::unique_ptr<TH2>, std::unique_ptr<TH2>> createEnvelopeBand(const std::vector<TH2 *> &list);
std::unique_ptr<TGraphAsymmErrors> makeBand(const TH1 *hist, bool addStatError);
void addToBand(TGraphAsymmErrors *band,
               const TH1 *hist);
void addToBand(TGraphAsymmErrors *band,
               const TGraphAsymmErrors *graph);
std::unique_ptr<TGraphAsymmErrors> divideTGraphErrorsWithTH1(TGraphAsymmErrors *g,
                                                             const TH1 *hist);

}; // namespace TNAnalysis

#endif // TN_ERRORS_
