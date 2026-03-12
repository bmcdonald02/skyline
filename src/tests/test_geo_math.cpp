#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "geo_math.h"

//Edge case testing
TEST_CASE("haversine same point returns zero") {
    REQUIRE(haversine(40.6413, -73.7781, 40.6413, -73.7781) == Catch::Approx(0.0).margin(0.001));
}

//Haversine Test
TEST_CASE("haversine") {
    REQUIRE(haversine(40.6413, -73.7781, 33.9425, -118.4081) == Catch::Approx(2145.0).margin(5.0));
}

//Bearing tests
TEST_CASE("bearing due north") {
    REQUIRE(bearing(0.0, 0.0, 1.0, 0.0) == Catch::Approx(0.0).margin(0.001));
}

TEST_CASE("bearing due south") {
    REQUIRE(bearing(1.0, 0.0, 0.0, 0.0) == Catch::Approx(180.0).margin(0.001));
}

TEST_CASE("bearing due east") {
    REQUIRE(bearing(0.0, 0.0, 0.0, 1.0) == Catch::Approx(90.0).margin(0.001));
}

TEST_CASE("bearing due west") {
    REQUIRE(bearing(0.0, 1.0, 0.0, 0.0) == Catch::Approx(270.0).margin(0.001));
}

TEST_CASE("great circle path") {
    Coordinate start = {40.6413, -73.7781, 0.0, 0.0};
    Coordinate end = {33.9425, -118.4081, 0.0, 0.0};

    auto path = great_circle_path(start, end, 10);

    REQUIRE(path.front().latitude == Catch::Approx(start.latitude));
    REQUIRE(path.front().longitude == Catch::Approx(start.longitude));
}

TEST_CASE("great circle path last point equals end") {
    Coordinate start = {40.6413, -73.7781, 0.0, 0.0};
    Coordinate end = {33.9425, -118.4081, 0.0, 0.0};

    auto path = great_circle_path(start, end, 10);

    REQUIRE(path.back().latitude == Catch::Approx(end.latitude));
    REQUIRE(path.back().longitude == Catch::Approx(end.longitude));
}

TEST_CASE("great circle path steps 2 returns size 2") {
    Coordinate start = {40.6413, -73.7781, 0.0, 0.0};
    Coordinate end = {33.9425, -118.4081, 0.0, 0.0};

    auto path = great_circle_path(start, end, 2);

    REQUIRE(path.size() == 2);
}
