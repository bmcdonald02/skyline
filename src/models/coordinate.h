#pragma once

/// A single positional snapshot of an aircraft from ADS-B telemetry.
struct Coordinate {
    double latitude;    // Degrees, WGS-84
    double longitude;   // Degrees, WGS-84
    double altitude_ft; // Feet above mean sea level
    double timestamp;   // Unix epoch seconds
};
