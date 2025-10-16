#ifndef TN_PLOT1D_
#define TN_PLOT1D_

#include "common/enums/Plotting.h"
#include "plot/PlotConstants.h"

#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <TMultiGraph.h>
#include <TProfile.h>

#include <string>
#include <vector>

namespace TNAnalysis
{

void draw1D(TCanvas *canvas,
            TH1 *hist,
            const std::string &plotMode,
            Ratio::Type ratio,
            const std::string &Xtitle = "",
            const std::string &Ytitle = "Events",
            const std::string &Rtitle = "Ratio",
            float ratioMin = RATIO_DEFAULT_RANGE_MIN_LARGE,
            float ratioMax = RATIO_DEFAULT_RANGE_MAX_LARGE,
            bool logX = false,
            bool logY = false,
            bool autoAxis = true,
            bool autoAxisMin = false);

void draw1D(TCanvas *canvas,
            const std::vector<TH1 *> &histList,
            const std::string &plotMode,
            Ratio::Type ratio,
            const std::string &Xtitle = "",
            const std::string &Ytitle = "Events",
            const std::string &Rtitle = "Ratio",
            float ratioMin = RATIO_DEFAULT_RANGE_MIN_LARGE,
            float ratioMax = RATIO_DEFAULT_RANGE_MAX_LARGE,
            bool logX = false,
            bool logY = false,
            bool autoAxis = true,
            bool autoAxisMin = false);

void draw1D(TCanvas *canvas,
            const std::vector<TH1 *> &histList,
            const std::vector<TH1 *> &ratioList,
            const std::vector<TGraphAsymmErrors *> &uncertaintyBandList,
            const std::string &plotMode,
            Ratio::Type ratio,
            const std::string &Xtitle = "",
            const std::string &Ytitle = "Events",
            const std::string &Rtitle = "Ratio",
            float ratioMin = RATIO_DEFAULT_RANGE_MIN_LARGE,
            float ratioMax = RATIO_DEFAULT_RANGE_MAX_LARGE,
            bool logX = false,
            bool logY = false,
            bool autoAxis = true,
            bool autoAxisMin = false);

void draw1D(TCanvas *canvas,
            TH1 *hist,
            const std::vector<TGraphAsymmErrors *> &graphList,
            const std::vector<TH1 *> &histList,
            Ratio::Type ratio,
            const std::string &Xtitle = "",
            const std::string &Ytitle = "Events",
            const std::string &Rtitle = "Ratio",
            float ratioMin = RATIO_DEFAULT_RANGE_MIN_LARGE,
            float ratioMax = RATIO_DEFAULT_RANGE_MAX_LARGE,
            bool logX = false,
            bool logY = false,
            bool autoAxis = true,
            bool autoAxisMin = true);

void draw1DMultiGraph(TCanvas *canvas,
                      TMultiGraph *graph,
                      const std::string &Xtitle = "",
                      const std::string &Ytitle = "Events",
                      bool logX = false,
                      bool logY = false,
                      bool autoAxis = true,
                      bool autoAxisMin = false);

void draw1DPull(TCanvas *canvas,
                const std::vector<TH1 *> &histList,
                const std::string &plotMode,
                Ratio::Type ratio,
                const std::string &Xtitle = "",
                const std::string &Ytitle = "Events",
                float ratioMin = -4,
                float ratioMax = 4,
                bool logX = false,
                bool logY = false,
                bool autoAxis = true,
                bool autoAxisMin = false);

void draw1DRatio(TCanvas *canvas,
                 const std::vector<TH1 *> &histList,
                 TGraphAsymmErrors *uncertaintyBand = nullptr,
                 const std::string &Xtitle = "",
                 const std::string &Ytitle = "Events",
                 const std::string &Rtitle = "Ratio",
                 float ratioMin = RATIO_DEFAULT_RANGE_MIN_LARGE,
                 float ratioMax = RATIO_DEFAULT_RANGE_MAX_LARGE,
                 bool logX = false,
                 bool logY = false);

} // namespace TNAnalysis

#endif // TN_PLOT1D_
