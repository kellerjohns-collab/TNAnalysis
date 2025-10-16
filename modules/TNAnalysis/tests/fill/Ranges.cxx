
#include "common/Quantity.h"
#include "common/QuantityRange.h"
#include "common/enums/Config.h"

#include <catch2/catch_test_macros.hpp>

namespace TNAnalysis
{

TEST_CASE("Ranges", "[ranges]")
{
    SECTION("Basic Check")
    {
        const Quantity::Range rangeSimple(Quantity::Ptl1, 30, 100);         // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const Quantity::Range rangeInversed(Quantity::Ptl1, 30, 100, true); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

        // Basic functionality
        REQUIRE(rangeSimple.validate(Quantity::Ptl1, 50) == true);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeSimple.validate(Quantity::Ptl1, 1000) == false); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeSimple.validate(Quantity::Ptl1, 30) == true);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeSimple.validate(Quantity::Ptl1, 100) == false);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

        // Basic functionality - inversed
        REQUIRE(rangeInversed.validate(Quantity::Ptl1, 50) == false);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeInversed.validate(Quantity::Ptl1, 1000) == true); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeInversed.validate(Quantity::Ptl1, 30) == false);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeInversed.validate(Quantity::Ptl1, 100) == true);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

        // Basic functionality - different quantity
        REQUIRE(rangeSimple.validate(Quantity::Ptl2, 50) == true);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeSimple.validate(Quantity::Ptl2, 1000) == true); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    SECTION("Scale Check")
    {
        const Quantity::Range rangeSimple(Quantity::Ptl1, 30, 100);                                       // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const Quantity::Range rangeScale(Quantity::Ptl1, 1, 3, false, false, Quantity::MET);              // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        const Quantity::Range rangeScaleConstant(Quantity::Ptl1, 1, 3, false, false, Quantity::MET, 250); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

        REQUIRE(rangeSimple.validate(Quantity::Ptl1, 50) == true);             // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeScale.validate(Quantity::Ptl1, 50, 25) == true);          // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeScaleConstant.validate(Quantity::Ptl1, 50, 25) == false); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeScaleConstant.validate(Quantity::Ptl1, 300, 25) == true); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    SECTION("Channels")
    {
        const Quantity::Range rangeNoChannels(Quantity::Ptl1, 30, 100); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        Quantity::Range rangeOneChannel(Quantity::Ptl1, 30, 100);       // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        rangeOneChannel.channels = {LeptonChannel::SingleElectron};
        Quantity::Range rangeMultipleChannels(Quantity::Ptl1, 30, 100); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        rangeMultipleChannels.channels = {LeptonChannel::SingleElectron, LeptonChannel::DiElectron};

        REQUIRE(rangeNoChannels.validate(Quantity::Ptl1, 50, LeptonChannel::SingleElectron) == true);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeNoChannels.validate(Quantity::Ptl1, 1000, LeptonChannel::SingleElectron) == false); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

        REQUIRE(rangeOneChannel.validate(Quantity::Ptl1, 1000, LeptonChannel::SingleElectron) == false); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeOneChannel.validate(Quantity::Ptl1, 1000, LeptonChannel::SingleMuon) == true);      // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

        REQUIRE(rangeMultipleChannels.validate(Quantity::Ptl1, 1000, LeptonChannel::SingleElectron) == false); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeMultipleChannels.validate(Quantity::Ptl1, 1000, LeptonChannel::SingleMuon) == true);      // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeMultipleChannels.validate(Quantity::Ptl1, 1000, LeptonChannel::DiElectron) == false);     // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        REQUIRE(rangeMultipleChannels.validate(Quantity::Ptl1, 1000, LeptonChannel::DiMuon) == true);          // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }
}

} // namespace TNAnalysis
