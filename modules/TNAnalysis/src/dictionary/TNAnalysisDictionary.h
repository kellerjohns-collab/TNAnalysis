#ifndef TNANALYSIS_DICTIONARY_
#define TNANALYSIS_DICTIONARY_

#include "common/LorentzChargeVector.h"
#include "common/Quantity.h"
#include "common/Triggers.h"
#include "common/enums/Colors.h"
#include "common/enums/Config.h"
#include "common/enums/Particles.h"
#include "common/enums/Plotting.h"
#include "common/enums/Systematics.h"
#include "common/enums/Unfolding.h"
#include "common/enums/WorkingPoints.h"
#include "common/histograms/H2D.h"

#include "plot/PlotPyROOT.h"
#include "plot/Setup.h"

#include <TH2.h>

#include <cstdint>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{

std::pair<uint8_t, uint8_t> dummy_pair;
std::vector<std::pair<uint8_t, uint8_t>> dummy_vector;
std::map<std::string, float> dummy_map1;
std::unordered_map<std::string, float> dummy_map2;

} // namespace

namespace TNAnalysis
{

struct ROOT6_NamespaceAutoloadHook {
};

enum Dummy {
    Dummy
};

inline std::string channel_id(int c)
{
    return LeptonChannel::id(LeptonChannel::Type(c));
}

inline std::string channel_latex(int c)
{
    return LeptonChannel::latex(LeptonChannel::Type(c));
}

inline std::string channel_sign(int c, int s)
{
    return LeptonChannel::latex_sign(LeptonChannel::Type(c), LeptonSign::Type(s));
}

inline std::string quantity_name(int q)
{
    return Quantity::name(Quantity::Type(q));
}

inline std::string quantity_name_long(int q, const std::string &suffix, const std::string &prefix)
{
    return Quantity::name(Quantity::Type(q), suffix, prefix);
}

inline std::string quantity_label(int q)
{
    return Quantity::title(Quantity::Type(q));
}

inline std::string sign_label(int s)
{
    return LeptonSign::string(LeptonSign::Type(s));
}

inline TH2 *rebin2D(const TH2 *histOrig,
                    const std::vector<double> &binEdgesX,
                    const std::vector<double> &binEdgesY,
                    const std::string &name = "")
{
    return TNAnalysis::Histograms::H2D::rebin(histOrig, binEdgesX, binEdgesY, name).release();
}

} // namespace TNAnalysis

#endif // TNANALYSIS_DICTIONARY_
