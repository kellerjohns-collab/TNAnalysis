/*
  Copyright (C) 2002-2019 CERN for the benefit of the ATLAS collaboration
*/

#ifndef TRIGGER_HELPERTYPES_H_
#define TRIGGER_HELPERTYPES_H_

#include "common/enums/Particles.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace TNAnalysis::Trigger
{

using Lepton = std::pair<Particle::Type, size_t>;
using LeptonList = std::vector<Lepton>;

struct Hierarchy {
    size_t offset, nLegs;
    float minPt, maxPt;
};

struct CachedRanking {
    float minPt, maxPt;
    uint64_t ranking;
    explicit operator bool() const { return ranking + 1 != 0; }
    static bool invalid(uint64_t ranking) { return ranking + 1 == 0; }
};

enum TriggerType { // NOLINT(performance-enum-size)
    TT_UNKNOWN = 0x0,
    TT_X2Y_FLAG = 0x1, // used to distinguish X_2Y from 2X_Y triggers
    TT_ELECTRON_FLAG = 0x10,
    TT_MUON_FLAG = 0x20,
    TT_TAU_FLAG = 0x30,
    TT_PHOTON_FLAG = 0x40,
    TT_MASK_FLAVOUR = TT_ELECTRON_FLAG | TT_MUON_FLAG | TT_TAU_FLAG | TT_PHOTON_FLAG,
    TT_SYM = 0x100,
    TT_HALFSYM = 0x200,
    TT_ASYM = 0x300,
    TT_MASK_SYMMETRY = TT_SYM | TT_HALFSYM | TT_ASYM,
    TT_MASK_TYPE = ~TT_MASK_FLAVOUR,
    // single lepton triggers
    TT_SINGLELEPTON_FLAG = 0x1000,
    TT_SINGLE_E = TT_SINGLELEPTON_FLAG | TT_ELECTRON_FLAG,
    TT_SINGLE_MU = TT_SINGLELEPTON_FLAG | TT_MUON_FLAG,
    TT_SINGLE_TAU = TT_SINGLELEPTON_FLAG | TT_TAU_FLAG,
    TT_SINGLE_G = TT_SINGLELEPTON_FLAG | TT_PHOTON_FLAG,
    // dilepton triggers
    TT_DILEPTON_FLAG = 0x2000,
    TT_DILEPTON_SYM = TT_DILEPTON_FLAG | TT_SYM,
    TT_DILEPTON_ASYM = TT_DILEPTON_FLAG | TT_ASYM,
    TT_2E_SYM = TT_DILEPTON_SYM | TT_ELECTRON_FLAG,
    TT_2E_ASYM = TT_DILEPTON_ASYM | TT_ELECTRON_FLAG,
    TT_2MU_SYM = TT_DILEPTON_SYM | TT_MUON_FLAG,
    TT_2MU_ASYM = TT_DILEPTON_ASYM | TT_MUON_FLAG,
    TT_E_MU = TT_DILEPTON_FLAG | TT_ELECTRON_FLAG | TT_MUON_FLAG,
    TT_2G_SYM = TT_DILEPTON_SYM | TT_PHOTON_FLAG,
    TT_2G_ASYM = TT_DILEPTON_ASYM | TT_PHOTON_FLAG,
    TT_E_G = TT_DILEPTON_FLAG | TT_ELECTRON_FLAG | TT_PHOTON_FLAG,
    TT_MU_G = TT_DILEPTON_FLAG | TT_MUON_FLAG | TT_PHOTON_FLAG,
    // trilepton triggers
    TT_TRILEPTON_FLAG = 0x4000,
    TT_TRILEPTON_SYM = TT_TRILEPTON_FLAG | TT_SYM,
    TT_TRILEPTON_HALFSYM = TT_TRILEPTON_FLAG | TT_HALFSYM,
    TT_TRILEPTON_ASYM = TT_TRILEPTON_FLAG | TT_ASYM,
    TT_3E_SYM = TT_TRILEPTON_SYM | TT_ELECTRON_FLAG,
    TT_3E_HALFSYM = TT_TRILEPTON_HALFSYM | TT_ELECTRON_FLAG,
    TT_3E_ASYM = TT_TRILEPTON_ASYM | TT_ELECTRON_FLAG,
    TT_3MU_SYM = TT_TRILEPTON_SYM | TT_MUON_FLAG,
    TT_3MU_HALFSYM = TT_TRILEPTON_HALFSYM | TT_MUON_FLAG,
    TT_3MU_ASYM = TT_TRILEPTON_ASYM | TT_MUON_FLAG,
    TT_2E_MU_SYM = TT_TRILEPTON_SYM | TT_ELECTRON_FLAG | TT_MUON_FLAG,
    TT_E_2MU_SYM = TT_2E_MU_SYM | TT_X2Y_FLAG,
    TT_2E_MU_ASYM = TT_TRILEPTON_ASYM | TT_ELECTRON_FLAG | TT_MUON_FLAG,
    TT_E_2MU_ASYM = TT_2E_MU_ASYM | TT_X2Y_FLAG,
    TT_3G_SYM = TT_TRILEPTON_SYM | TT_PHOTON_FLAG,
    TT_3G_HALFSYM = TT_TRILEPTON_HALFSYM | TT_PHOTON_FLAG,
    TT_3G_ASYM = TT_TRILEPTON_ASYM | TT_PHOTON_FLAG,
    TT_2E_G_SYM = TT_TRILEPTON_SYM | TT_ELECTRON_FLAG | TT_PHOTON_FLAG,
    TT_E_2G_SYM = TT_2E_G_SYM | TT_X2Y_FLAG,
    TT_2E_G_ASYM = TT_TRILEPTON_ASYM | TT_ELECTRON_FLAG | TT_PHOTON_FLAG,
    TT_E_2G_ASYM = TT_2E_G_ASYM | TT_X2Y_FLAG,
    TT_2MU_G_SYM = TT_TRILEPTON_SYM | TT_MUON_FLAG | TT_PHOTON_FLAG,
    TT_MU_2G_SYM = TT_2MU_G_SYM | TT_X2Y_FLAG,
    TT_2MU_G_ASYM = TT_TRILEPTON_ASYM | TT_MUON_FLAG | TT_PHOTON_FLAG,
    TT_MU_2G_ASYM = TT_2MU_G_ASYM | TT_X2Y_FLAG,
};

struct TrigDef {
    TriggerType type;
    size_t name;
    std::array<size_t, 3> leg{0, 0, 0};
    bool used{}; /// auxiliary variable used by Calculator::Helper::extra() and bindFunction()
    explicit TrigDef(TriggerType type = TT_UNKNOWN, size_t name = 0, size_t leg0 = 0, size_t leg1 = 0, size_t leg2 = 0) : type(type), name(name), leg{leg0, leg1, leg2} {}
};

} // namespace TNAnalysis::Trigger

#endif
