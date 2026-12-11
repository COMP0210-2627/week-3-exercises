#include <catch2/catch_all.hpp>
#include "Measurements.h"
#include <optional>

using namespace Catch::Matchers;

TEST_CASE("Invalid numbers of probes", "[constructors]")
{
    REQUIRE_THROWS(SummaryMeasurement(0, 1));
    REQUIRE_THROWS(SummaryMeasurement(-1, 1));
    REQUIRE_THROWS(SummaryMeasurement(-5, 1));
}

TEST_CASE("Invalid measurement requirements", "[constructors]")
{
    SECTION("Too many measurements required")
    {
        REQUIRE_THROWS(SummaryMeasurement(2, 5));
        REQUIRE_THROWS(SummaryMeasurement(12, 19));
    }

    SECTION("Too few measurements required")
    {
        REQUIRE_THROWS(SummaryMeasurement(2, 0));
        REQUIRE_THROWS(SummaryMeasurement(5, -2));
    }
}

TEST_CASE("Check valid constructors", "[constructors]")
{
    REQUIRE_NOTHROW(SummaryMeasurement(1, 1));
    REQUIRE_NOTHROW(SummaryMeasurement(6, 3));
    REQUIRE_NOTHROW(SummaryMeasurement(1000, 12));
}

TEST_CASE("Test invalid setters", "[bounds checks]")
{
    SummaryMeasurement test_measure(5, 3);
    for(std::size_t i = 0; i < 5; i++)
    {
        REQUIRE_NOTHROW(test_measure.setMeasurement(i, 1.0));
    }
    REQUIRE_THROWS(test_measure.setMeasurement(5, 1.0));
}

TEST_CASE("Check Results", "[reuslts]")
{
    SummaryMeasurement test_measure(5, 3);

    REQUIRE(!test_measure.getResult());

    test_measure.setMeasurement(0, 5.0);
    test_measure.setMeasurement(1, 3.2);

    REQUIRE(!test_measure.getResult());

    test_measure.setMeasurement(2, 4.9);
    std::optional<double> result = test_measure.getResult();
    REQUIRE(result);
    REQUIRE_THAT(result.value(), WithinAbs(4.36666, 0.001));

    test_measure.setMeasurement(4, 5.1);
    result = test_measure.getResult();
    REQUIRE(result);
    REQUIRE_THAT(result.value(), WithinAbs(4.55, 0.001));
}