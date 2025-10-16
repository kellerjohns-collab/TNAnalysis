/*
  Copyright (C) 2002-2019 CERN for the benefit of the ATLAS collaboration
*/

#ifndef TRIGGER_TRIGGER_H_
#define TRIGGER_TRIGGER_H_

#include "fill/trigger/HelperTypes.h"

#include "common/enums/Particles.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"

#include <gsl/util>

#include <algorithm>
#include <array>
#include <cstddef>
#include <set>
#include <type_traits>

namespace TNAnalysis::Trigger
{

class UnusedArg
{
public:
    static constexpr Particle::Type object() { return Particle::Other; }
};

class TriggerProperties
{
public:
    explicit constexpr TriggerProperties(TriggerType tt) : m_type(tt), m_legs{} {}
    explicit TriggerProperties(const TrigDef &def) : m_type(def.type), m_legs{} { loadLegs(def, m_legs); }
    [[nodiscard]] constexpr TriggerType type() const { return m_type; }
    [[nodiscard]] constexpr bool valid() const
    {
        return ((m_type & TT_MASK_FLAVOUR) & ~(TT_ELECTRON_FLAG | TT_MUON_FLAG | TT_PHOTON_FLAG)) == 0; /// validity of mixed() function
    }
    [[nodiscard]] constexpr bool mixed() const
    {
        auto x = m_type & TT_MASK_FLAVOUR;
        return (x != TT_ELECTRON_FLAG) && (x != TT_MUON_FLAG) && (x != TT_PHOTON_FLAG);
    }
    [[nodiscard]] constexpr unsigned nDistinctLegs() const
    {
        auto x = m_type & TT_MASK_SYMMETRY;
        if ((m_type & TT_SINGLELEPTON_FLAG) != 0) {
            return 1;
        }
        if ((m_type & TT_DILEPTON_FLAG) != 0) {
            return 2 - static_cast<int>(x == TT_SYM);
        }
        if ((m_type & TT_TRILEPTON_FLAG) != 0) {
            return (x == TT_ASYM) ? 3 : 1 + static_cast<int>(mixed() || (x != TT_SYM));
        }
        return 0;
    }
    [[nodiscard]] constexpr unsigned nDistinctLegs(Particle::Type obj) const
    {
        bool firstPos = true;
        switch (obj) {
        case Particle::Electron:
            if ((m_type & TT_ELECTRON_FLAG) == 0) {
                return 0;
            }
            break;
        case Particle::Muon:
            if ((m_type & TT_MUON_FLAG) == 0) {
                return 0;
            }
            firstPos = (m_type & TT_PHOTON_FLAG) != 0;
            break;
        case Particle::Photon:
            if ((m_type & TT_PHOTON_FLAG) == 0) {
                return 0;
            }
            firstPos = false;
            break;
        case Particle::Tau:
            if ((m_type & TT_TAU_FLAG) == 0) {
                return 0;
            }
            break;
        case Particle::Other:
            throw RuntimeError("", InternalError::UndefinedBehaviour);
        }
        if (!mixed()) {
            return nDistinctLegs();
        }
        return (firstPos == ((m_type & TT_X2Y_FLAG) != 0)) ? 1 : nDistinctLegs() - 1;
    }
    template <typename Array>
    void loadLegs(const TrigDef &src, Array &dest)
    {
        if (src.type != m_type) {
            throw; /// can't be thrown due to bad user action -- only in case of a bug in the Calculator class
        }
        std::fill(dest.begin(), dest.end(), 0);
        if (m_type == TT_2E_MU_SYM || m_type == TT_2E_G_SYM || m_type == TT_2MU_G_SYM) /// special case needed to skip the duplicated leg for 2X_Y triggers
        {
            dest[0] = src.leg[0];
            dest[1] = src.leg[2]; // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index)
        } else                    /// Works as well for non-mixed trilepton triggers since the asymmetric leg is always stored first
        {
            std::copy_n(src.leg.cbegin(), nDistinctLegs(), dest.begin());
        }
    }

    [[nodiscard]] constexpr unsigned int cbegin_offset(Particle::Type obj) const
    {
        return static_cast<unsigned int>(obj != Particle::Electron) * (nDistinctLegs(Particle::Electron) + static_cast<unsigned int>(obj != Particle::Muon) * nDistinctLegs(Particle::Muon));
    }

    [[nodiscard]] auto cbegin(Particle::Type obj) const
    {
        return m_legs.cbegin() + cbegin_offset(obj);
    }

    [[nodiscard]] constexpr unsigned int cend_offset(Particle::Type obj) const
    {
        return static_cast<unsigned int>(obj != Particle::Photon) * (nDistinctLegs(Particle::Photon) + static_cast<unsigned int>(obj != Particle::Muon) * nDistinctLegs(Particle::Muon));
    }

    [[nodiscard]] auto cend(Particle::Type obj) const
    {
        return m_legs.cbegin() + nDistinctLegs() - cend_offset(obj);
    }

private:
    TriggerType m_type;
    std::array<size_t, 3> m_legs;
};

template <TriggerType tt, typename CastType1 = UnusedArg, typename CastType2 = UnusedArg>
class Trigger
{
    static_assert(static_cast<TriggerProperties>(tt).valid(), "trigger type not supported"); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

private:
    static constexpr bool extraCheck(Particle::Type obj) { return (object() == obj || obj == Particle::Other); }
    template <typename T>
    struct Optional {
    };

public:
    static constexpr TriggerType type() { return tt; } // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    static constexpr bool mixed()
    {
        return static_cast<TriggerProperties>(tt).mixed(); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    static constexpr unsigned nDistinctLegs() { return static_cast<TriggerProperties>(tt).nDistinctLegs(); } // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    static constexpr unsigned nDistinctLegs(Particle::Type obj) { return static_cast<TriggerProperties>(tt).nDistinctLegs(obj); } // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    static constexpr Particle::Type object1()
    {
        if (!is3Lmix()) {
            if ((tt & TT_ELECTRON_FLAG) != 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                return Particle::Electron;
            }
            if ((tt & TT_MUON_FLAG) != 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                return Particle::Muon;
            }
            if ((tt & TT_PHOTON_FLAG) != 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                return Particle::Photon;
            }
            return Particle::Other;
        }
        if ((tt & TT_ELECTRON_FLAG) != 0 && (tt & TT_X2Y_FLAG) == 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return Particle::Electron;
        }
        if ((tt & TT_PHOTON_FLAG) != 0 && (tt & TT_X2Y_FLAG) != 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return Particle::Photon;
        }
        return (tt & TT_MUON_FLAG) != 0 ? Particle::Muon : Particle::Other; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    static constexpr Particle::Type object2()
    {
        if (is2Lmix()) {
            if ((tt & TT_ELECTRON_FLAG) != 0 && (tt & TT_MUON_FLAG) != 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                return Particle::Muon;
            }
            if ((tt & (TT_ELECTRON_FLAG | TT_MUON_FLAG)) != 0 && (tt & TT_PHOTON_FLAG) != 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
                return Particle::Photon;
            }
            return Particle::Other;
        }
        if (!is3Lmix()) {
            return Particle::Other;
        }
        if ((tt & TT_ELECTRON_FLAG) != 0 && (tt & TT_X2Y_FLAG) != 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return Particle::Electron;
        }
        if ((tt & TT_PHOTON_FLAG) != 0 && (tt & TT_X2Y_FLAG) == 0) { // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return Particle::Photon;
        }
        return (tt & TT_MUON_FLAG) != 0 ? Particle::Muon : Particle::Other; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    static constexpr Particle::Type object()
    {
        if (mixed()) {
            return Particle::Other;
        }
        return object1();
    }

    static bool relevantFor(Particle::Type lepton) { return lepton == object(); }
    static bool irrelevantFor(Particle::Type lepton) { return !relevantFor(lepton); }

    static constexpr bool is1L() { return (tt & TT_SINGLELEPTON_FLAG) != 0; }                                 // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    static constexpr bool is2Lnomix() { return (tt & TT_DILEPTON_FLAG) != 0 && !mixed(); }                    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    static constexpr bool is2Lasym() { return ((tt & TT_MASK_TYPE) == TT_DILEPTON_ASYM); }                    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    static constexpr bool is2Lsym() { return ((tt & TT_MASK_TYPE) == TT_DILEPTON_SYM); }                      // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    static constexpr bool is3Lsym() { return ((tt & TT_MASK_TYPE) == TT_TRILEPTON_SYM) && !mixed(); }         // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    static constexpr bool is3Lhalfsym() { return ((tt & TT_MASK_TYPE) == TT_TRILEPTON_HALFSYM) && !mixed(); } // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    static constexpr bool is2Lmix() { return (tt & TT_DILEPTON_FLAG) != 0 && mixed(); }                       // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    static constexpr bool is3Lmix() { return (tt & TT_TRILEPTON_FLAG) != 0 && mixed(); }                      // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    std::array<size_t, nDistinctLegs()> legs;

    explicit Trigger()
    {
        std::fill(legs.begin(), legs.end(), 0);
    }

    void setDefinition(const TrigDef &def)
    {
        static_cast<TriggerProperties>(tt).loadLegs(def, legs); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    template <bool = true>
    size_t operator()() const
    {
        static_assert(nDistinctLegs() == 1, "this function is not meaningful for this type of trigger, hence should not be used.");
        return legs[0];
    }

    size_t operator()(unsigned index) const
    {
        return gsl::at(legs, index);
    }

    template <bool = true>
    size_t operator<(const Trigger &rhs) const
    {
        static_assert(is1L(), "this function is not meaningful for this type of trigger, hence should not be used.");
        return legs[0] < rhs.legs[0];
    }

    explicit operator bool() const
    {
        return std::all_of(legs.cbegin(), legs.cend(), [](size_t x) -> bool { return x != 0; });
    }

    bool operator==(const Trigger &rhs) const
    {
        return legs == rhs.legs;
    }

    template <Particle::Type obj = object()>
    [[nodiscard]] auto cbegin() const
    {
        return legs.cbegin() + static_cast<TriggerProperties>(tt).cbegin_offset(obj); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    template <Particle::Type obj = object()>
    [[nodiscard]] auto cend() const
    {
        return legs.cend() - static_cast<TriggerProperties>(tt).cend_offset(obj); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    template <typename Trig1L>
    [[nodiscard]] bool hiddenBy(const Trig1L trig) const
        requires(Trig1L::is1L())
    {
        static_assert(Trig1L::is1L(), "this function is not meaningful for this type of trigger, hence should not be used.");
        constexpr auto obj = Trig1L::object();
        return std::find(cbegin<obj>(), cend<obj>(), trig()) != cend<obj>();
    }

    template <typename Trig1L>
    [[nodiscard]] bool hiddenBy(const std::set<Trig1L> &trigs) const
        requires(Trig1L::is1L())
    {
        static_assert(Trig1L::is1L(), "this function is not meaningful for this type of trigger, hence should not be used.");
        return std::any_of(trigs.cbegin(), trigs.cend(), [&](Trig1L t) -> bool { return hiddenBy(t); });
    }

    /// Returns a pseudo trigger built only from the legs of flavour 'obj'
    /// If anti==true, uses instead only legs with flavours other than 'obj'
    template <Particle::Type obj, bool anti = false>
    [[nodiscard]] auto side() const
        -> std::conditional_t<anti ^ (CastType1::object() == obj), CastType1, CastType2>
    {
        static_assert(mixed(), "this function is not meaningful for this type of trigger, hence should not be used.");
        static_assert(obj != Particle::Other, "implementation incomplete");
        using CastType = decltype(side<obj, anti>());
        CastType trig;
        std::copy_n(this->cbegin<CastType::object()>(), nDistinctLegs(CastType::object()), trig.legs.begin());
        return trig;
    }
    /// Returns a pseudo trigger built only from the legs of the same flavour as the trigger 'TrigX'
    template <typename TrigX>
    [[nodiscard]] auto side() const -> decltype(side<TrigX::object()>()) { return side<TrigX::object()>(); }
    /// Complement to the previous function
    template <typename TrigX>
    [[nodiscard]] auto antiside() const -> decltype(side<TrigX::object(), true>()) { return side<TrigX::object(), true>(); }
    /// Returns a pseudo trigger of type CastType1/2
    [[nodiscard]] CastType1 side1() const { return side<CastType1::object()>(); }
    [[nodiscard]] CastType2 side2() const { return side<CastType2::object()>(); }

    template <typename Trig1L>
    [[nodiscard]] std::set<Trig1L> addTo(const std::set<Trig1L> &trigs1L) const
        requires(Trig1L::is1L() && nDistinctLegs(Trig1L::object()) == 1)
    {
        static_assert(mixed(), "this function is not meaningful for this type of trigger, hence should not be used.");
        std::set<Trig1L> trigs(trigs1L);
        trigs.insert(side<Trig1L>());
        return trigs;
    }

    template <typename Trig1L>
    static const std::set<size_t> &anonymize(const std::set<Trig1L> &triggers)
        requires(is1L() && tt == Trig1L::type())
    {
        static_assert(sizeof(Trig1L) == sizeof(size_t), "invalid cast if the key sizes differ");
        return reinterpret_cast<const std::set<size_t> &>(triggers); // NOLINT(cppcoreguidelines-pro-type-reinterpret-cast)
    }

    template <bool = true>
    [[nodiscard]] bool symmetric() const
    {
        static_assert(!std::is_same_v<CastType1, UnusedArg>, "this function is not meaningful for this type of trigger, hence should not be used.");
        return std::all_of(legs.cbegin() + 1, legs.cend(), [&](size_t l) -> bool { return l == legs[0]; });
    }

    template <bool = true>
    [[nodiscard]] CastType1 to_symmetric() const
    {
        static_assert(!std::is_same_v<CastType1, UnusedArg>, "this function is not meaningful for this type of trigger, hence should not be used.");
        CastType1 trig;
        trig.legs[0] = this->legs[0];
        return trig;
    }

    template <bool = true>
    [[nodiscard]] size_t asymLeg() const
    {
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        static_assert((tt & TT_MASK_SYMMETRY) == TT_HALFSYM, "this function is not meaningful for this type of trigger, hence should not be used.");
        return legs[0];
    }

    template <bool = true>
    [[nodiscard]] size_t symLeg() const
    {
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        static_assert((tt & TT_MASK_SYMMETRY) == TT_HALFSYM, "this function is not meaningful for this type of trigger, hence should not be used.");
        return legs[1];
    }
};

template <TriggerType, TriggerType = TT_UNKNOWN>
struct TriggerClass;

template <TriggerType object_flag>
struct TriggerClass<object_flag, TT_UNKNOWN> {
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    static constexpr auto addObjFlag(int tt) { return static_cast<TriggerType>(tt | object_flag); }

    /// single-lepton trigger (e24_lhmedium_L1EM20VH, mu24_imedium_OR_mu40...)
    struct T_1 : public Trigger<addObjFlag(TT_SINGLELEPTON_FLAG)> {
    };
    /// symmetric dilepton trigger (2e17_lhvloose_nod0, 2mu14...)
    struct T_2sym : public Trigger<addObjFlag(TT_DILEPTON_SYM)> {
    };
    /// asymmetric dilepton trigger (mu18_mu8noL1, g35_loose_g25_loose, ...):
    struct T_2asym : public Trigger<addObjFlag(TT_DILEPTON_ASYM), T_2sym> {
    };
    /// symmetric trilepton trigger (3mu6, ...):
    struct T_3sym : public Trigger<addObjFlag(TT_TRILEPTON_SYM)> {
    };
    /// half-symmetric trilepton trigger (e17_lhloose_2e9_lhloose, mu6_2mu4, ...):
    struct T_3halfsym : public Trigger<addObjFlag(TT_TRILEPTON_HALFSYM), T_3sym> {
    };
};

template <TriggerType object1_flag, TriggerType object2_flag>
struct TriggerClass {
    using A = TriggerClass<object1_flag>; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    using B = TriggerClass<object2_flag>; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    static constexpr auto addObjFlags(int tt) { return static_cast<TriggerType>(tt | object1_flag | object2_flag); }

    /// mixed-flavour dilepton trigger (e17_lhloose_nod0_mu14, e7_lhmedium_mu24, ...):
    struct T_1_1 : public Trigger<addObjFlags(TT_DILEPTON_FLAG), typename A::T_1, typename B::T_1> {
    };
    /// mixed-flavour trilepton trigger type 2x_y (2e12_lhloose_mu10, ...)
    struct T_2sym_1 : public Trigger<addObjFlags(TT_TRILEPTON_SYM), typename A::T_2sym, typename B::T_1> {
    };
    /// mixed-flavour trilepton trigger type x_x_y
    struct T_2asym_1 : public Trigger<addObjFlags(TT_TRILEPTON_ASYM), typename A::T_2asym, typename B::T_1> {
    };
    /// mixed-flavour trilepton trigger type x_2y (e12_lhloose_2mu10, ...)
    struct T_1_2sym : public Trigger<addObjFlags(TT_TRILEPTON_SYM | TT_X2Y_FLAG), typename A::T_1, typename B::T_2sym> {
    };
    /// mixed-flavour trilepton trigger type x_y_y
    struct T_1_2asym : public Trigger<addObjFlags(TT_TRILEPTON_SYM | TT_X2Y_FLAG), typename A::T_1, typename B::T_2asym> {
    };
};

} // namespace TNAnalysis::Trigger

#endif
