#include "common/LorentzChargeVector.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cstddef>
#include <vector>

namespace TNAnalysis
{

TEST_CASE("LorentzChargeVector", "[lorentz]")
{
    SECTION("Constructor")
    {
        const double pt{20.4};   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double eta{1.1};   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double phi{2.6};   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double m{0.5};     // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double charge{1.}; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const size_t ref{2};     // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

        const auto v1 = LorentzChargeVector(pt, eta, phi, m, charge);
        REQUIRE(v1.Pt() == pt);
        REQUIRE(v1.Eta() == eta);
        REQUIRE(v1.Phi() == phi);
        REQUIRE(v1.M() == m);
        REQUIRE(v1.Charge() == charge);
        REQUIRE(v1.charge() == charge);
        REQUIRE(v1.reference() == 0);

        const auto v2 = LorentzChargeVector(pt, eta, phi, m, charge, ref);
        REQUIRE(v2.Pt() == pt);
        REQUIRE(v2.Eta() == eta);
        REQUIRE(v2.Phi() == phi);
        REQUIRE(v2.M() == m);
        REQUIRE(v2.Charge() == charge);
        REQUIRE(v2.reference() == ref);
    }

    SECTION("Assignment")
    {
        const double pt{20.4};   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double eta{1.1};   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double phi{2.6};   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double m{0.5};     // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double charge{1.}; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const size_t ref{2};     // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

        const auto v1 = LorentzChargeVector(pt, eta, phi, m, charge, ref);
        REQUIRE(v1.Pt() == pt);
        REQUIRE(v1.Eta() == eta);
        REQUIRE(v1.Phi() == phi);
        REQUIRE(v1.M() == m);
        REQUIRE(v1.Charge() == charge);
        REQUIRE(v1.charge() == charge);
        REQUIRE(v1.reference() == ref);

        auto v2 = LorentzChargeVector(0, 0, 0, 0, charge, ref);
        v2 = v1;
        REQUIRE(v2.Pt() == pt);
        REQUIRE(v2.Eta() == eta);
        REQUIRE(v2.Phi() == phi);
        REQUIRE(v2.M() == m);
        REQUIRE(v2.Charge() == charge);
        REQUIRE(v2.reference() == ref);
    }

    SECTION("Vectors")
    {
        const double pt{20.4};   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double eta{1.1};   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double phi{2.6};   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double m{0.1};     // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const double charge{1.}; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const size_t ref1{1};    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const size_t ref2{2};    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

        const auto l1 = BaseLorentzVector(pt, eta, phi, m);
        const auto l2 = BaseLorentzVector(pt, eta, phi, m);

        std::vector<BaseLorentzVector> vecBase;
        vecBase.push_back(l1);
        vecBase.push_back(l2);

        REQUIRE(vecBase.front().Pt() == l1.Pt());
        REQUIRE(vecBase.front().Eta() == l1.Eta());
        REQUIRE(vecBase.front().Phi() == l1.Phi());
        REQUIRE(vecBase.front().M() == l1.M());
        REQUIRE(vecBase.back().Pt() == l2.Pt());
        REQUIRE(vecBase.back().Eta() == l2.Eta());
        REQUIRE(vecBase.back().Phi() == l2.Phi());
        REQUIRE(vecBase.back().M() == l2.M());

        const auto v1 = LorentzChargeVector(pt, eta, phi, m, charge, ref1);
        const auto v2 = LorentzChargeVector(pt, eta, phi, m, charge, ref2);

        std::vector<LorentzChargeVector> vec;
        vec.push_back(v1);
        vec.push_back(v2);

        REQUIRE(vec.front().Pt() == l1.Pt());
        REQUIRE(vec.front().Eta() == l1.Eta());
        REQUIRE(vec.front().Phi() == l1.Phi());
        REQUIRE(vec.front().M() == l1.M());
        REQUIRE(vec.front().charge() == v1.charge());
        REQUIRE(vec.front().reference() == v1.reference());
        REQUIRE(vec.back().Pt() == l2.Pt());
        REQUIRE(vec.back().Eta() == l2.Eta());
        REQUIRE(vec.back().Phi() == l2.Phi());
        REQUIRE(vec.back().M() == l2.M());
        REQUIRE(vec.back().charge() == v2.charge());
        REQUIRE(vec.back().reference() == v2.reference());

        std::vector<LorentzChargeVector> vec1 = vec;
        std::ranges::sort(vec1, LorentzChargeVector::compareByPt);

        const double newPt = l1.Pt() * 2; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        std::vector<LorentzChargeVector> vec2 = vec1;
        vec2.back().SetPt(newPt);
        std::ranges::sort(vec2, LorentzChargeVector::compareByPt);

        REQUIRE(vec1.front().Pt() == l1.Pt());
        REQUIRE(vec2.front().Pt() == newPt); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(vec2.back().Pt() == l1.Pt());
    }
}

} // namespace TNAnalysis
