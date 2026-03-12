#include "flight_tracker.h"
#include "opensky_client.h"
#include "geojson_exporter.h"
#include "geo_math.h"
#include <iostream>

void FlightTracker::refresh()
{
    auto latest = fetch_flights();

    for (auto& f : latest)
    {
        if (flight_map_.count(f.callsign))
        {
            for (auto& pos : f.actual_path)
                flight_map_[f.callsign].actual_path.push_back(pos);

            flight_map_[f.callsign].ground_speed_kts = f.ground_speed_kts;
            flight_map_[f.callsign].heading_deg      = f.heading_deg;
        }
        else
        {
            flight_map_[f.callsign] = f;
        }
    }

    for (auto& [key, val] : flight_map_)
    {
        if (val.actual_path.size() >= 2)
            val.optimal_path = great_circle_path(val.actual_path.front(), val.actual_path.back(), 20);
    }

    last_update_ = std::chrono::steady_clock::now();
    std::cout << "Fetched " << flight_map_.size() << " flights\n" << std::flush;
}

std::string FlightTracker::get_geojson()
{
    std::lock_guard<std::mutex> lock(mutex_);

    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::steady_clock::now() - last_update_).count();

    if (elapsed >= CACHE_TTL_SECONDS)
        refresh();

    std::vector<Flight> flights;
    for (const auto& [key, val] : flight_map_)
        flights.push_back(val);

    return generate_geojson(flights);
}
