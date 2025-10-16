#include "plot/Significance.h"

#include "common/Quantity.h"
#include "common/enums/Plotting.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "common/histograms/H1D.h"

#include <TH1.h>

#include <algorithm>
#include <cmath>
#include <memory>

namespace TNAnalysis
{

std::unique_ptr<TH1> Significance::computeAndPlot(Type type,
                                                  const Histograms::H1D &hist,
                                                  const TH1 *signal,
                                                  const TH1 *background,
                                                  double *max)
{

    std::unique_ptr<TH1> h(dynamic_cast<TH1 *>(signal->Clone()));
    if (Quantity::isSymmetric(hist.quantity)) {
        for (int i = 1; i <= h->GetNbinsX() / 2; i++) {
            double sumSig{};
            double sumBkg{};

            for (int j = i; j <= h->GetNbinsX() - i + 1; j++) {
                sumSig += signal->GetBinContent(j);
                sumBkg += background->GetBinContent(j);
            }

            const double value = computeBinSignificance(type, sumSig, sumBkg);
            h->SetBinContent(i, value);
            h->SetBinContent(h->GetNbinsX() - i + 1, value);

            if (!std::isinf(value)) {
                *max = std::max(*max, value);
            }
        }
    } else if (hist.reverseSignificance) {
        for (int i = h->GetNbinsX(); i >= 1; i--) {
            double sumSig{};
            double sumBkg{};

            for (int j = i; j >= 1; j--) {
                sumSig += signal->GetBinContent(j);
                sumBkg += background->GetBinContent(j);
            }

            const double value = computeBinSignificance(type, sumSig, sumBkg);
            h->SetBinContent(i, value);

            if (!std::isinf(value)) {
                *max = std::max(*max, value);
            }
        }
    } else {
        for (int i = 1; i <= h->GetNbinsX(); i++) {
            double sumSig{};
            double sumBkg{};

            for (int j = i; j <= h->GetNbinsX(); j++) {
                sumSig += signal->GetBinContent(j);
                sumBkg += background->GetBinContent(j);
            }

            const double value = computeBinSignificance(type, sumSig, sumBkg);
            h->SetBinContent(i, value);

            if (!std::isinf(value)) {
                *max = std::max(*max, value);
            }
        }
    }

    return h;
}

double Significance::computeBinSignificance(Type type,
                                            double sumSig,
                                            double sumBkg)
{
    sumSig = sumSig > 0 ? sumSig : 0;
    sumBkg = sumBkg > 0 ? sumBkg : 0;

    switch (type) {
    case SsqrtB:
        return sumSig / std::sqrt(sumBkg);
    case SsqrtSB:
        return sumSig / std::sqrt(sumSig + sumBkg);
    case Log:
        return std::sqrt(2 * ((sumSig + sumBkg) * std::log((sumSig / sumBkg) + 1) - sumSig));
    }

    throw RuntimeError("Unknown significance type", InternalError::NotSupported);
}

} // namespace TNAnalysis
