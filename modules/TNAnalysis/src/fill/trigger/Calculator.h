/*
  Copyright (C) 2002-2019 CERN for the benefit of the ATLAS collaboration
*/

#ifndef TRIGGER_CALCULATOR_H_
#define TRIGGER_CALCULATOR_H_

#include "fill/trigger/Efficiencies.h"
#include "fill/trigger/HelperTypes.h"
#include "fill/trigger/ScaleFactorTool.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace TNAnalysis::Trigger
{

class ImportData;

class Calculator
{
    using GlobEffFunc = std::function<bool(Calculator *, const LeptonList &leptons, uint32_t runNumber, Efficiencies *globalEfficiencies)>;

public:
    Calculator(ScaleFactorTool *tool, unsigned nPeriodsToReserve);
    bool addPeriod(ImportData *data, const std::pair<uint32_t, uint32_t> &boundaries, const std::string &combination);
    bool compute(const LeptonList &leptons, uint32_t runNumber, Efficiencies *efficiencies);

    struct Period {
        std::pair<uint32_t, uint32_t> m_boundaries;
        GlobEffFunc m_formula;
        Period(decltype(m_boundaries) b, decltype(m_formula) &&f) : m_boundaries(b), m_formula(std::move(f)) {} // NOLINT(modernize-pass-by-value)
    };

private:
    ScaleFactorTool *m_tool{};
    std::vector<Period> m_periods;
    std::map<std::pair<const Lepton *, size_t>, Efficiencies> m_cachedEfficiencies;

    [[nodiscard]] bool aboveThreshold(const Lepton &p, size_t leg) const
    {
        return m_tool->aboveThreshold(p, leg);
    }
    template <typename Trig1L>
    size_t getLoosestLegAboveThreshold(const Lepton &lepton, const std::set<Trig1L> &trigs)
        requires(Trig1L::is1L())
    {
        return m_tool->getLoosestLegAboveThreshold(lepton, Trig1L::anonymize(trigs));
    }
    Efficiencies getCachedTriggerLegEfficiencies(const Lepton &lepton, uint32_t runNumber, size_t leg, bool *success);
    bool fillListOfLegsFor(const Lepton &lepton, const std::vector<TrigDef> &triggers, std::set<size_t> *validLegs) const;
    static bool canTriggerBeFired(const TrigDef &trig, const std::vector<std::set<size_t>> &firedLegs);
    [[nodiscard]] const Period *getPeriod(uint32_t runNumber) const;

    /// One single-lepton trigger
    template <typename Trig1L>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig1L trig, Efficiencies *globalEfficiencies)
        requires(Trig1L::is1L());
    /// Two single-lepton triggers, two object types
    template <typename Trig1L_obj1, typename Trig1L_obj2>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig1L_obj1 trig1, Trig1L_obj2 trig2, Efficiencies *globalEfficiencies)
        requires(Trig1L_obj1::is1L()
                 && Trig1L_obj2::is1L()
                 && Trig1L_obj1::object() != Trig1L_obj2::object());
    /// Several single-lepton triggers, one object type
    template <typename Trig1L>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, const std::set<Trig1L> &trigs, Efficiencies *globalEfficiencies)
        requires(Trig1L::is1L());
    /// Several single-lepton triggers, two object types
    template <typename Trig1L_obj1, typename Trig1L_obj2>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, const std::set<Trig1L_obj1> &trigs1, const std::set<Trig1L_obj2> &trigs2, Efficiencies *globalEfficiencies)
        requires(Trig1L_obj1::is1L()
                 && Trig1L_obj2::is1L()
                 && Trig1L_obj1::object() != Trig1L_obj2::object());
    /// One mixed-flavour dilepton trigger
    template <typename Trig2Lmix>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2Lmix trig, Efficiencies *globalEfficiencies)
        requires(Trig2Lmix::is2Lmix());
    /// One symmetric dilepton trigger
    template <typename Trig2Lsym>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2Lsym trig, Efficiencies *globalEfficiencies)
        requires(Trig2Lsym::is2Lsym());
    /// One asymmetric dilepton trigger
    template <typename Trig2Lasym>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2Lasym trig, Efficiencies *globalEfficiencies)
        requires(Trig2Lasym::is2Lasym());
    /// One mixed-flavour dilepton trigger + single-lepton triggers
    template <typename Trig2Lmix, typename Trig1L_obj1, typename Trig1L_obj2>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2Lmix trig2Lmix, const std::set<Trig1L_obj1> &trigs1L1, const std::set<Trig1L_obj2> &trigs1L2, Efficiencies *globalEfficiencies)
        requires(Trig2Lmix::is2Lmix()
                 && Trig1L_obj1::is1L() && Trig2Lmix::object1() == Trig1L_obj1::object()
                 && Trig1L_obj2::is1L() && Trig2Lmix::object2() == Trig1L_obj2::object());
    /// One dilepton trigger + one single-lepton trigger
    template <typename Trig2L, typename Trig1L>
    inline bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2L trig2L, Trig1L trig1L, Efficiencies *globalEfficiencies)
        requires(Trig2L::is2Lnomix()
                 && Trig1L::is1L()
                 && Trig2L::object() == Trig1L::object());
    /// One symmetric dilepton trigger + several single-lepton triggers
    template <typename Trig2Lsym, typename Trig1L>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2Lsym trig2L, const std::set<Trig1L> &trigs1L, Efficiencies *globalEfficiencies)
        requires(Trig2Lsym::is2Lsym()
                 && Trig1L::is1L()
                 && Trig1L::object() == Trig2Lsym::object());
    /// One asymmetric dilepton trigger + several single-lepton triggers
    template <typename Trig2Lasym, typename Trig1L>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2Lasym trig2L, const std::set<Trig1L> &trigs1L, Efficiencies *globalEfficiencies)
        requires(Trig2Lasym::is2Lasym()
                 && Trig1L::is1L()
                 && Trig1L::object() == Trig2Lasym::object());
    /// Two symmetric dilepton triggers + several single-lepton triggers
    template <typename Trig2Lsym, typename Trig1L>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2Lsym trig2L1, Trig2Lsym trig2L2, const std::set<Trig1L> &trigs1L, Efficiencies *globalEfficiencies)
        requires(Trig2Lsym::is2Lsym()
                 && Trig1L::is1L()
                 && Trig1L::object() == Trig2Lsym::object());
    /// Two dilepton triggers (one asym., one sym.) + several single-lepton triggers
    template <typename Trig2Lasym, typename Trig2Lsym, typename Trig1L>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2Lasym trig2Lasym, Trig2Lsym trig2Lsym, const std::set<Trig1L> &trigs1L, Efficiencies *globalEfficiencies)
        requires(Trig2Lasym::is2Lasym()
                 && Trig2Lsym::is2Lsym() && Trig2Lsym::object() == Trig2Lasym::object()
                 && Trig1L::is1L() && Trig1L::object() == Trig2Lasym::object());
    /// One symmetric trilepton trigger
    template <typename Trig3Lsym>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig3Lsym trig, Efficiencies *globalEfficiencies)
        requires(Trig3Lsym::is3Lsym());
    /// One half-symmetric trilepton trigger
    template <typename Trig3Lhalfsym>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig3Lhalfsym trig, Efficiencies *globalEfficiencies)
        requires(Trig3Lhalfsym::is3Lhalfsym());
    /// One dilepton trigger + one mixed-flavour dilepton trigger
    template <typename Trig2L, typename Trig2Lmix>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2L trig2L, Trig2Lmix trig2Lmix, Efficiencies *globalEfficiencies)
        requires(Trig2L::is2Lnomix()
                 && Trig2Lmix::is2Lmix()
                 && (Trig2Lmix::object1() == Trig2L::object() || Trig2Lmix::object2() == Trig2L::object()));
    /// Combinaisons with 3 dilepton triggers including one mixed-flavour, and one sym./asym. dilepton for each flavour
    template <typename Trig2L_obj1, typename Trig2L_obj2, typename Trig2Lmix>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig2L_obj1 trig2L_obj1, Trig2L_obj2 trig2L_obj2, Trig2Lmix trig2Lmix, Efficiencies *globalEfficiencies)
        requires(Trig2Lmix::is2Lmix()
                 && Trig2L_obj1::is2Lnomix() && Trig2L_obj1::object() == Trig2Lmix::object1()
                 && Trig2L_obj2::is2Lnomix() && Trig2L_obj2::object() == Trig2Lmix::object2());
    /// Same combinaisons with 3 dilepton triggers, + single-lepton triggers
    template <typename Trig2L_obj1, typename Trig2L_obj2, typename Trig2Lmix, typename Trig1L_obj1, typename Trig1L_obj2>
    bool globalEfficiency(const LeptonList &leptons,
                          uint32_t runNumber,
                          Trig2L_obj1 trig2L_obj1,
                          Trig2L_obj2 trig2L_obj2,
                          Trig2Lmix trig2Lmix,
                          const std::set<Trig1L_obj1> &trigs1L_obj1,
                          const std::set<Trig1L_obj2> &trigs1L_obj2,
                          Efficiencies *globalEfficiencies)
        requires(Trig2Lmix::is2Lmix()
                 && Trig2L_obj1::is2Lnomix() && Trig2L_obj1::object() == Trig2Lmix::object1()
                 && Trig2L_obj2::is2Lnomix() && Trig2L_obj2::object() == Trig2Lmix::object2()
                 && Trig1L_obj1::is1L() && Trig1L_obj1::object() == Trig2Lmix::object1()
                 && Trig1L_obj2::is1L() && Trig1L_obj2::object() == Trig2Lmix::object2());
    /// Six dilepton triggers (two mixed-flavour, two sym., two asym./sym.) for two object types
    template <typename Trig2L_obj1,
              typename Trig2Lsym_obj1,
              typename Trig2L_obj2,
              typename Trig2Lsym_obj2,
              typename Trig2Lmix,
              typename Trig1L_obj1,
              typename Trig1L_obj2>
    bool globalEfficiency(const LeptonList &leptons,
                          uint32_t runNumber,
                          Trig2L_obj1 trig2L_obj1,
                          Trig2Lsym_obj1 trig2Lsym_obj1,
                          Trig2L_obj2 trig2L_obj2,
                          Trig2Lsym_obj2 trig2Lsym_obj2,
                          Trig2Lmix trig2Lmix1,
                          Trig2Lmix trig2Lmix2,
                          const std::set<Trig1L_obj1> &trigs1L_obj1,
                          const std::set<Trig1L_obj2> &trigs1L_obj2,
                          Efficiencies *globalEfficiencies)
        requires(Trig2Lmix::is2Lmix()
                 && Trig2L_obj1::is2Lnomix() && Trig2L_obj1::object() == Trig2Lmix::object1()
                 && Trig2L_obj2::is2Lnomix() && Trig2L_obj2::object() == Trig2Lmix::object2()
                 && Trig2Lsym_obj1::is2Lsym() && Trig2Lsym_obj1::object() == Trig2Lmix::object1()
                 && Trig2Lsym_obj2::is2Lsym() && Trig2Lsym_obj2::object() == Trig2Lmix::object2()
                 && Trig1L_obj1::is1L() && Trig1L_obj1::object() == Trig2Lmix::object1()
                 && Trig1L_obj2::is1L() && Trig1L_obj2::object() == Trig2Lmix::object2());
    /// One mixed-flavour trilepton trigger
    template <typename Trig3Lmix>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig3Lmix trig, Efficiencies *globalEfficiencies)
        requires(Trig3Lmix::is3Lmix());
    /// Two complementary mixed-flavour trilepton triggers
    template <typename Trig3Lmix1, typename Trig3Lmix2>
    bool globalEfficiency(const LeptonList &leptons, uint32_t runNumber, Trig3Lmix1 trig1, Trig3Lmix2 trig2, Efficiencies *globalEfficiencies)
        requires(Trig3Lmix1::is3Lmix()
                 && Trig3Lmix2::is3Lmix()
                 && Trig3Lmix1::object1() == Trig3Lmix2::object2()
                 && Trig3Lmix1::object2() == Trig3Lmix2::object1());

    bool globalEfficiency_Factorized2(const LeptonList &leptons, uint32_t runNumber, const GlobEffFunc &func1, const GlobEffFunc &func2, Efficiencies *globalEfficiencies);
    bool globalEfficiency_Factorized3(const LeptonList &leptons, uint32_t runNumber, const GlobEffFunc &func1, const GlobEffFunc &func2, const GlobEffFunc &func3, Efficiencies *globalEfficiencies);

    class Helper
    {
    public:
        explicit Helper(std::vector<TrigDef> defs);
        Helper(const Helper &) = default;
        Helper(Helper &&) = default;
        Helper &operator=(const Helper &) = default;
        Helper &operator=(Helper &&) = default;
        ~Helper() = default;

        [[nodiscard]] bool duplicates() const;
        std::function<bool(Calculator *, const LeptonList &leptons, uint32_t runNumber, Efficiencies *globalEfficiencies)> m_formula;

        bool findAndBindFunction();

        std::vector<TrigDef> m_defs;
        unsigned m_n1L = 0, m_n2L = 0, m_n3L = 0;

        template <TriggerType object_flag>
        bool findAndBindFunction();
        template <TriggerType object1_flag, TriggerType object2_flag>
        bool findAndBindFunction();
        template <typename... Trigs>
        bool bindFunction();

        template <typename Param>
        auto extract();
        struct NoSuchTrigger {
        };
        template <typename T>
        struct Optional {
        }; /// to decorate the parameters of the findAndBind() function(s)
        template <typename T>
        struct BindPackedParam;
    };
};

} // namespace TNAnalysis::Trigger

#endif
