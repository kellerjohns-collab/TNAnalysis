#include "common/histograms/H3D.h"

#include "common/Helpers.h"

#include <TH3.h>

#include <cmath>
#include <iostream>
#include <memory>
#include <set>
#include <vector>

namespace TNAnalysis::Histograms
{

std::unique_ptr<TH3> H3D::create() const
{
    std::vector<double> edgesX = binEdgesX;
    std::vector<double> edgesY = binEdgesY;
    std::vector<double> edgesZ = binEdgesZ;

    std::unique_ptr<TH3> h;
    if (equidistantScale(edgesX) && equidistantScale(edgesY) && equidistantScale(edgesZ)) {
        h = std::make_unique<TH3D>(name.c_str(), name.c_str(), edgesX.size() - 1, edgesX[0], edgesX[edgesX.size() - 1], edgesY.size() - 1, edgesY[0], edgesY[edgesY.size() - 1], edgesZ.size() - 1, edgesZ[0], edgesZ[edgesZ.size() - 1]);
    } else {
        h = std::make_unique<TH3D>(name.c_str(), name.c_str(), edgesX.size() - 1, edgesX.data(), edgesY.size() - 1, edgesY.data(), edgesZ.size() - 1, edgesZ.data());
    }
    h->Sumw2(true);
    return h;
}

std::unique_ptr<TH3> H3D::rebin(const TH3 *histOrig,
                                const std::vector<double> &binEdgesX,
                                const std::vector<double> &binEdgesY,
                                const std::vector<double> &binEdgesZ)
{
    auto hist = std::make_unique<TH3D>(histOrig->GetName(),
                                       histOrig->GetTitle(),
                                       binEdgesX.size() - 1,
                                       binEdgesX.data(),
                                       binEdgesY.size() - 1,
                                       binEdgesY.data(),
                                       binEdgesZ.size() - 1,
                                       binEdgesZ.data());

    const int NbinsXOrig = histOrig->GetNbinsX();
    const int NbinsYOrig = histOrig->GetNbinsY();
    const int NbinsZOrig = histOrig->GetNbinsZ();
    const int NbinsX = hist->GetNbinsX();
    const int NbinsY = hist->GetNbinsY();
    const int NbinsZ = hist->GetNbinsZ();

    // rebin in X
    std::vector<std::vector<int>> binsX;
    {
        std::vector<int> &underflow = binsX.emplace_back();
        underflow.push_back(0);
        int i = 1;
        while (histOrig->GetXaxis()->GetBinCenter(i) < hist->GetXaxis()->GetBinLowEdge(1)) {
            underflow.push_back(i);
            i++;
        }
        for (int x = 1; x <= NbinsX; x++) {
            std::vector<int> &list = binsX.emplace_back();
            while ((i <= NbinsXOrig && histOrig->GetXaxis()->GetBinCenter(i) < hist->GetXaxis()->GetBinUpEdge(x))) {
                list.push_back(i);
                i++;
            }
        }
        std::vector<int> &overflow = binsX.emplace_back();
        while (i <= NbinsXOrig + 1) {
            overflow.push_back(i);
            i++;
        }
    }

    // rebin in Y
    std::vector<std::vector<int>> binsY;
    {
        std::vector<int> &underflow = binsY.emplace_back();
        underflow.push_back(0);
        int j = 1;
        while (histOrig->GetYaxis()->GetBinCenter(j) < hist->GetYaxis()->GetBinLowEdge(1)) {
            underflow.push_back(j);
            j++;
        }
        for (int y = 1; y <= NbinsY; y++) {
            std::vector<int> &list = binsY.emplace_back();
            while ((j <= NbinsYOrig && histOrig->GetYaxis()->GetBinCenter(j) < hist->GetYaxis()->GetBinUpEdge(y))) {
                list.push_back(j);
                j++;
            }
        }
        std::vector<int> &overflow = binsY.emplace_back();
        while (j <= NbinsYOrig + 1) {
            overflow.push_back(j);
            j++;
        }
    }

    // rebin in Z
    std::vector<std::vector<int>> binsZ;
    {
        std::vector<int> &underflow = binsZ.emplace_back();
        underflow.push_back(0);
        int k = 1;
        while (histOrig->GetZaxis()->GetBinCenter(k) < hist->GetZaxis()->GetBinLowEdge(1)) {
            underflow.push_back(k);
            k++;
        }
        for (int z = 1; z <= NbinsZ; z++) {
            std::vector<int> &list = binsZ.emplace_back();
            while ((k <= NbinsZOrig && histOrig->GetZaxis()->GetBinCenter(k) < hist->GetZaxis()->GetBinUpEdge(z))) {
                list.push_back(k);
                k++;
            }
        }
        std::vector<int> &overflow = binsZ.emplace_back();
        while (k <= NbinsZOrig + 1) {
            overflow.push_back(k);
            k++;
        }
    }

    // validate bins
    std::set<int> binsXSet;
    std::set<int> binsYSet;
    std::set<int> binsZSet;
    for (int x = 0; x <= NbinsX + 1; x++) {
        for (const int i : binsX[x]) {
            if (binsXSet.contains(i)) {
                std::cerr << "Error: duplicated X bin " << i << '\n';
            }
            binsXSet.insert(i);
        }
    }
    for (int i = 0; i <= NbinsXOrig + 1; i++) {
        if (!binsXSet.contains(i)) {
            std::cerr << "Error: missing X bin " << i << '\n';
        }
    }

    for (int y = 0; y <= NbinsY + 1; y++) {
        for (const int j : binsY[y]) {
            if (binsYSet.contains(j)) {
                std::cerr << "Error: duplicated Y bin " << j << '\n';
            }
            binsYSet.insert(j);
        }
    }
    for (int j = 0; j <= NbinsYOrig + 1; j++) {
        if (!binsYSet.contains(j)) {
            std::cerr << "Error: missing Y bin " << j << '\n';
        }
    }

    for (int z = 0; z <= NbinsZ + 1; z++) {
        for (const int k : binsZ[z]) {
            if (binsZSet.contains(k)) {
                std::cerr << "Error: duplicated Z bin " << k << '\n';
            }
            binsZSet.insert(k);
        }
    }
    for (int k = 0; k <= NbinsZOrig + 1; k++) {
        if (!binsZSet.contains(k)) {
            std::cerr << "Error: missing Z bin " << k << '\n';
        }
    }

    // rebin
    for (int x = 0; x <= NbinsX + 1; x++) {
        for (int y = 0; y <= NbinsY + 1; y++) {
            for (int z = 0; z <= NbinsZ + 1; z++) {
                double c{};
                double esq{};
                for (const int i : binsX[x]) {
                    for (const int j : binsY[y]) {
                        for (const int k : binsZ[z]) {
                            c += histOrig->GetBinContent(i, j, k);
                            esq += histOrig->GetBinError(i, j, k) * histOrig->GetBinError(i, j, k);
                        }
                    }
                }
                hist->SetBinContent(x, y, z, c);
                hist->SetBinError(x, y, z, std::sqrt(esq));
            }
        }
    }

    return hist;
}

} // namespace TNAnalysis::Histograms
