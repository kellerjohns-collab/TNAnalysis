#ifndef TN_COMPARISON_
#define TN_COMPARISON_

#include "common/enums/Plotting.h"
#include "common/histograms/H1D.h"
#include "common/histograms/Helpers.h"
#include "plot/PlotConstants.h"

#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <THStack.h>

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace TNAnalysis
{

void drawComparison(const Histograms::H1D &hist,
                    const Histograms::Options &options,
                    const std::unique_ptr<TCanvas> &canvas,
                    const std::unordered_map<std::string, std::unique_ptr<THStack>> &predictions,
                    const std::unique_ptr<TH1> &data,
                    const std::vector<std::unique_ptr<TH1>> &signalHists,
                    const std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> &uncertaintyBands,
                    const std::unordered_map<std::string, std::unique_ptr<TGraphAsymmErrors>> &expectedBands,
                    const std::vector<std::string> &alternatives,
                    const std::unordered_map<std::string, std::string> &alternativesSuffixes,
                    SignificancePlot::Type signalSignificance = SignificancePlot::IntegratedSignificance,
                    const std::string &Xtitle = "",
                    const std::string &Ytitle = "Events",
                    float ratioMin = RATIO_DEFAULT_RANGE_MIN,
                    float ratioMax = RATIO_DEFAULT_RANGE_MAX,
                    int ratioDivisions = 0,
                    const std::string &ratioLabel = "",
                    bool ratioData = false,
                    const std::vector<std::string> &labels = {});

} // namespace TNAnalysis

#endif // TN_COMPARISON_
