#ifndef TN_HISTOGRAMS_CONTAINER_
#define TN_HISTOGRAMS_CONTAINER_

#include "common/Quantity.h"
#include "common/Variation.h"
#include "common/histograms/H1D.h"
#include "common/histograms/H2D.h"
#include "common/histograms/H3D.h"

#include <TH1.h>
#include <TH2.h>
#include <TH3.h>

#include <memory>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace TNAnalysis::Histograms
{

using H1DData = std::pair<const H1D *const, const std::unique_ptr<TH1>>;
using H2DData = std::pair<const H2D *const, const std::unique_ptr<TH2>>;
using H3DData = std::pair<const H3D *const, const std::unique_ptr<TH3>>;
using H1DQuantityMap = std::unordered_map<Quantity::Type, const H1DData>;
using H2DQuantityMap = std::unordered_map<Quantity::Type, std::unordered_map<Quantity::Type, const H2DData>>;
using H3DQuantityMap = std::unordered_map<Quantity::Type, std::unordered_map<Quantity::Type, std::unordered_map<Quantity::Type, const H3DData>>>;
using H1DSuffixMap = std::unordered_map<std::string, H1DQuantityMap>;
using H2DSuffixMap = std::unordered_map<std::string, H2DQuantityMap>;
using H3DSuffixMap = std::unordered_map<std::string, H3DQuantityMap>;
using H1DVariationMap = std::unordered_map<std::string, H1DSuffixMap>;
using H2DVariationMap = std::unordered_map<std::string, H2DSuffixMap>;
using H3DVariationMap = std::unordered_map<std::string, H3DSuffixMap>;

struct Container {
    H1DVariationMap _data1D;
    H2DVariationMap _data2D;
    H3DVariationMap _data3D;

    std::vector<TH1 *> _histPtr1D;
    std::vector<TH2 *> _histPtr2D;
    std::vector<TH3 *> _histPtr3D;

    void fill(const std::vector<H1D> &definitions);
    void fill(const std::vector<H2D> &definitions);
    void fill(const std::vector<H3D> &definitions);

    void create(const H1D &definition);
    void create(const H2D &definition);
    void create(const H3D &definition);

    TH1 *get(const std::string &prefix,
             Quantity::Type quantity,
             const std::string &suffix = "") const;
    TH2 *get(const std::string &prefix,
             Quantity::Type quantityX,
             Quantity::Type quantityY,
             const std::string &suffix = "") const;
    TH3 *get(const std::string &prefix,
             Quantity::Type quantityX,
             Quantity::Type quantityY,
             Quantity::Type quantityZ,
             const std::string &suffix = "") const;

    const H1DQuantityMap *get1D(const std::string &prefix,
                                const std::string &suffix = "") const;
    const H2DQuantityMap *get2D(const std::string &prefix,
                                const std::string &suffix = "") const;
    const H3DQuantityMap *get3D(const std::string &prefix,
                                const std::string &suffix = "") const;

    const std::vector<TH1 *> &get1DPtr() const { return _histPtr1D; };
    const std::vector<TH2 *> &get2DPtr() const { return _histPtr2D; };
    const std::vector<TH3 *> &get3DPtr() const { return _histPtr3D; };
};

std::vector<H1D> setup(const std::vector<H1D> &definitions,
                       const std::vector<Variation> &variations,
                       const std::set<std::string> &suffixes = {},
                       bool onlyProvidedSuffixes = false,
                       bool onlySystematics = false);
std::vector<H2D> setup(const std::vector<H2D> &definitions,
                       const std::vector<Variation> &variations,
                       const std::set<std::string> &suffixes = {},
                       bool onlyProvidedSuffixes = false,
                       bool onlySystematics = false);
std::vector<H3D> setup(const std::vector<H3D> &definitions,
                       const std::vector<Variation> &variations);

}; // namespace TNAnalysis::Histograms

#endif // TN_HISTOGRAMS_CONTAINER_
