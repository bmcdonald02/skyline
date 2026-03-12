#pragma once

#include <chrono>
#include <map>
#include <mutex>
#include <string>
#include "flight.h"

// Manages the in-memory flight map. Flight data is fetched on-demand when
// get_geojson() is called, with a TTL to coalesce simultaneous requests into
// a single OpenSky fetch.
class FlightTracker {
public:
    //Pre:  N/A
    //Post: Returns a GeoJSON FeatureCollection string of all tracked flights
    //Desc: If the cached data is older than CACHE_TTL_SECONDS, fetches a fresh
    //      ADS-B snapshot from OpenSky before serializing. Thread-safe.
    std::string get_geojson();

private:
    void refresh();

    std::map<std::string, Flight> flight_map_;
    std::mutex mutex_;
    std::chrono::steady_clock::time_point last_update_;
    static constexpr int CACHE_TTL_SECONDS = 10;
};
