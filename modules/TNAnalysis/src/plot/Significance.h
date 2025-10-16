#ifndef TN_SIGNIFICANCE_
#define TN_SIGNIFICANCE_

#include "common/enums/Plotting.h"
#include "common/histograms/H1D.h"

#include <TCanvas.h>
#include <TGraphAsymmErrors.h>
#include <TH1.h>
#include <THStack.h>

#include <memory>

namespace TNAnalysis::Significance
{

std::unique_ptr<TH1> computeAndPlot(Type type,
                                    const Histograms::H1D &hist,
                                    const TH1 *signal,
                                    const TH1 *background,
                                    double *max);

double computeBinSignificance(Type type,
                              double sumSig,
                              double sumBkg);

} // namespace TNAnalysis::Significance

#endif // TN_SIGNIFICANCE_
