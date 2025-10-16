#ifndef TN_PLOT2D_
#define TN_PLOT2D_

#include <TCanvas.h>
#include <TH2.h>

#include <string>
#include <vector>

namespace TNAnalysis
{

void draw2D(TCanvas *canvas,
            TH2 *hist,
            const std::vector<int> &palette,
            const std::string &plotMode,
            const std::string &Xtitle,
            const std::string &Ytitle,
            const std::string &Ztitle = "",
            bool logX = false,
            bool logY = false);

void draw2DCustomLabels(TH2 *hist,
                        const std::vector<double> &binEdgesX,
                        const std::vector<double> &binEdgesY);

} // namespace TNAnalysis

#endif // TN_PLOT2D_
