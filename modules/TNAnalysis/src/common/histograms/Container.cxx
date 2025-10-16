#include "common/histograms/Container.h"

#include "common/Quantity.h"
#include "common/Variation.h"
#include "common/histograms/H1D.h"
#include "common/histograms/H2D.h"
#include "common/histograms/H3D.h"
#include "common/histograms/Helpers.h"

#include <TH1.h>
#include <TH2.h>
#include <TH3.h>

#include <algorithm>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace TNAnalysis::Histograms
{

void Container::fill(const std::vector<H1D> &definitions)
{
    for (const H1D &d : definitions) {
        create(d);
    }
}

void Container::fill(const std::vector<H2D> &definitions)
{
    for (const H2D &d : definitions) {
        create(d);
    }
}

void Container::fill(const std::vector<H3D> &definitions)
{
    for (const H3D &d : definitions) {
        create(d);
    }
}

void Container::create(const H1D &definition)
{
    auto [it1, c1] = _data1D.emplace(definition.variation->name, H1DSuffixMap());
    auto [it2, c2] = it1->second.emplace(definition.suffix, H1DQuantityMap());
    auto [it3, c3] = it2->second.emplace(definition.quantity, std::make_pair(&definition, definition.create()));
    _histPtr1D.emplace_back(it3->second.second.get());
}

void Container::create(const H2D &definition)
{
    auto [it1, c1] = _data2D.emplace(definition.variation->name, H2DSuffixMap());
    auto [it2, c2] = it1->second.emplace(definition.suffix, H2DQuantityMap());
    auto [it3, c3] = it2->second.emplace(definition.quantityX, std::unordered_map<Quantity::Type, const H2DData>());
    auto [it4, c4] = it3->second.emplace(definition.quantityY, std::make_pair(&definition, definition.create()));
    _histPtr2D.emplace_back(it4->second.second.get());
}

void Container::create(const H3D &definition)
{
    auto [it1, c1] = _data3D.emplace(definition.variation->name, H3DSuffixMap());
    auto [it2, c2] = it1->second.emplace(definition.suffix, H3DQuantityMap());
    auto [it3, c3] = it2->second.emplace(definition.quantityX, std::unordered_map<Quantity::Type, std::unordered_map<Quantity::Type, const H3DData>>());
    auto [it4, c4] = it3->second.emplace(definition.quantityY, std::unordered_map<Quantity::Type, const H3DData>());
    auto [it5, c5] = it4->second.emplace(definition.quantityZ, std::make_pair(&definition, definition.create()));
    _histPtr3D.emplace_back(it5->second.second.get());
}

TH1 *Container::get(const std::string &prefix,
                    Quantity::Type quantity,
                    const std::string &suffix) const
{
    auto it1 = _data1D.find(prefix);
    if (it1 == _data1D.end()) {
        return nullptr;
    }

    auto it2 = it1->second.find(suffix);
    if (it2 == it1->second.end()) {
        return nullptr;
    }

    auto it3 = it2->second.find(quantity);
    if (it3 == it2->second.end()) {
        return nullptr;
    }

    return it3->second.second.get();
}

TH2 *Container::get(const std::string &prefix,
                    Quantity::Type quantityX,
                    Quantity::Type quantityY,
                    const std::string &suffix) const
{
    auto it1 = _data2D.find(prefix);
    if (it1 == _data2D.end()) {
        return nullptr;
    }

    auto it2 = it1->second.find(suffix);
    if (it2 == it1->second.end()) {
        return nullptr;
    }

    auto it3 = it2->second.find(quantityX);
    if (it3 == it2->second.end()) {
        return nullptr;
    }

    auto it4 = it3->second.find(quantityY);
    if (it4 == it3->second.end()) {
        return nullptr;
    }

    return it4->second.second.get();
}

TH3 *Container::get(const std::string &prefix,
                    Quantity::Type quantityX,
                    Quantity::Type quantityY,
                    Quantity::Type quantityZ,
                    const std::string &suffix) const
{
    auto it1 = _data3D.find(prefix);
    if (it1 == _data3D.end()) {
        return nullptr;
    }

    auto it2 = it1->second.find(suffix);
    if (it2 == it1->second.end()) {
        return nullptr;
    }

    auto it3 = it2->second.find(quantityX);
    if (it3 == it2->second.end()) {
        return nullptr;
    }

    auto it4 = it3->second.find(quantityY);
    if (it4 == it3->second.end()) {
        return nullptr;
    }

    auto it5 = it4->second.find(quantityZ);
    if (it5 == it4->second.end()) {
        return nullptr;
    }

    return it5->second.second.get();
}

const H1DQuantityMap *Container::get1D(const std::string &prefix,
                                       const std::string &suffix) const
{
    auto it1 = _data1D.find(prefix);
    if (it1 == _data1D.end()) {
        return nullptr;
    }

    auto it2 = it1->second.find(suffix);
    if (it2 == it1->second.end()) {
        return nullptr;
    }

    return &it2->second;
}

const H2DQuantityMap *Container::get2D(const std::string &prefix,
                                       const std::string &suffix) const
{
    auto it1 = _data2D.find(prefix);
    if (it1 == _data2D.end()) {
        return nullptr;
    }

    auto it2 = it1->second.find(suffix);
    if (it2 == it1->second.end()) {
        return nullptr;
    }

    return &it2->second;
}

const H3DQuantityMap *Container::get3D(const std::string &prefix,
                                       const std::string &suffix) const
{
    auto it1 = _data3D.find(prefix);
    if (it1 == _data3D.end()) {
        return nullptr;
    }

    auto it2 = it1->second.find(suffix);
    if (it2 == it1->second.end()) {
        return nullptr;
    }

    return &it2->second;
}

std::vector<H1D>
setup(const std::vector<H1D> &definitions,
      const std::vector<Variation> &variations,
      const std::set<std::string> &suffixes,
      bool onlyProvidedSuffixes,
      bool onlySystematics)
{
    const Options options;

    std::vector<H1D> out;
    for (const H1D &d : definitions) {
        if (onlySystematics && !d.systematics) {
            continue;
        }

        for (const Variation &v : variations) {
            if (!d.variations.empty() && std::ranges::find(d.variations, v.id) == d.variations.end()) {
                continue;
            }

            if (!onlyProvidedSuffixes) {
                out.emplace_back(d.quantity, d.binEdges(options), d.logx, d.logy, d.suffix, &v);
                out.back().logyAuto = d.logyAuto;
                out.back().ymin = d.ymin;
                out.back().ymax = d.ymax;
                out.back().yminUnfolded = d.yminUnfolded;
                out.back().ymaxUnfolded = d.ymaxUnfolded;
                out.back().ratioMin = d.ratioMin;
                out.back().ratioMax = d.ratioMax;
                out.back().ratioDivisions = d.ratioDivisions;
                out.back().ratio = d.ratio;
                out.back().fit = d.fit;
                out.back().systematics = d.systematics;
                out.back().exported = d.exported;
                out.back().keepOverflowBin = d.keepOverflowBin;
                out.back().sysMax = d.sysMax;
                out.back().sysMaxTheory = d.sysMaxTheory;
                out.back().legendColumns = d.legendColumns;
                out.back().legendSignalLeft = d.legendSignalLeft;
                out.back().labelsBottom = d.labelsBottom;
                out.back().reverseSignificance = d.reverseSignificance;
                out.back().variations = d.variations;
            }

            for (const std::string &suffix : suffixes) {
                out.emplace_back(d.quantity, d.binEdges(options), d.logx, d.logy, suffix, &v);
                out.back().logyAuto = d.logyAuto;
                out.back().ymin = d.ymin;
                out.back().ymax = d.ymax;
                out.back().yminUnfolded = d.yminUnfolded;
                out.back().ymaxUnfolded = d.ymaxUnfolded;
                out.back().ratioMin = d.ratioMin;
                out.back().ratioMax = d.ratioMax;
                out.back().ratioDivisions = d.ratioDivisions;
                out.back().ratio = d.ratio;
                out.back().fit = d.fit;
                out.back().systematics = d.systematics;
                out.back().exported = d.exported;
                out.back().keepOverflowBin = d.keepOverflowBin;
                out.back().sysMax = d.sysMax;
                out.back().sysMaxTheory = d.sysMaxTheory;
                out.back().legendColumns = d.legendColumns;
                out.back().legendSignalLeft = d.legendSignalLeft;
                out.back().labelsBottom = d.labelsBottom;
                out.back().reverseSignificance = d.reverseSignificance;
                out.back().variations = d.variations;
            }
        }
    }
    return out;
}

std::vector<H2D>
setup(const std::vector<H2D> &definitions,
      const std::vector<Variation> &variations,
      const std::set<std::string> &suffixes,
      bool onlyProvidedSuffixes,
      bool onlySystematics)
{
    const Options options;

    std::vector<H2D> out;
    for (const H2D &d : definitions) {
        if (onlySystematics && !d.systematics) {
            continue;
        }

        for (const Variation &v : variations) {
            if (!d.variations.empty() && std::ranges::find(d.variations, v.id) == d.variations.end()) {
                continue;
            }

            if (!onlyProvidedSuffixes) {
                out.emplace_back(d.quantityX, d.binEdgesX(options), d.quantityY, d.binEdgesY(options), d.logx, d.logy, d.suffix, &v);
                out.back().systematics = d.systematics;
                out.back().unfolded = d.unfolded;
                out.back().expanded = d.expanded;
                out.back().keepOverflowBin = d.keepOverflowBin;
                out.back().sysMax = d.sysMax;
                out.back().sysMaxTheory = d.sysMaxTheory;
                out.back().variations = d.variations;
            }

            for (const std::string &suffix : suffixes) {
                out.emplace_back(d.quantityX, d.binEdgesX(options), d.quantityY, d.binEdgesY(options), d.logx, d.logy, suffix, &v);
                out.back().systematics = d.systematics;
                out.back().unfolded = d.unfolded;
                out.back().expanded = d.expanded;
                out.back().keepOverflowBin = d.keepOverflowBin;
                out.back().sysMax = d.sysMax;
                out.back().sysMaxTheory = d.sysMaxTheory;
                out.back().variations = d.variations;
            }
        }
    }
    return out;
}

std::vector<H3D>
setup(const std::vector<H3D> &definitions,
      const std::vector<Variation> &variations)
{
    std::vector<H3D> out;
    for (const H3D &d : definitions) {
        for (const Variation &v : variations) {
            out.emplace_back(d.quantityX, d.binEdgesX, d.quantityY, d.binEdgesY, d.quantityZ, d.binEdgesZ, "", &v);
            out.back().binEdgesXOrig = d.binEdgesXOrig;
        }
    }
    return out;
}

} // namespace TNAnalysis::Histograms
