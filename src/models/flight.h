#pragma once

#include <string>
#include <vector>
#include "coordinate.h"

/// Represents a tracked flight, including its accumulated ADS-B track,
/// computed great-circle path, and derived metrics.
struct Flight {
    std::string callsign;         // ICAO flight number
    std::string origin_icao;      // Departure airport ICAO code
    std::string destination_icao; // Arrival airport ICAO code

    std::vector<Coordinate> actual_path;  // ADS-B position history
    std::vector<Coordinate> optimal_path; // Computed great-circle baseline

    double ground_speed_kts; // Ground speed in knots
    double deviation_nm;     // Average lateral deviation from optimal path in NM
    double heading_deg;      // Current true heading in degrees (0-360)
};
