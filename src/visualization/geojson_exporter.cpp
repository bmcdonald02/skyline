#include "geojson_exporter.h"
#include "deviation_engine.h"
#include <nlohmann/json.hpp>

static nlohmann::json path_to_coords(const std::vector<Coordinate>& path)
{
    nlohmann::json coords = nlohmann::json::array();
    for (const auto& c : path)
        coords.push_back({c.longitude, c.latitude});
    return coords;
}

static nlohmann::json make_line_feature(const std::vector<Coordinate>& path,
    const std::string& callsign,
    const std::string& path_type,
    const std::string& color,
    double speed,
    double deviation,
    double heading = 0.0)
{
    return {
        {"type", "Feature"},
        {"geometry", {
            {"type", "LineString"},
            {"coordinates", path_to_coords(path)}
        }},
        {"properties", {
            {"callsign", callsign},
            {"path_type", path_type},
            {"color", color},
            {"ground_speed_kts", speed},
            {"deviation_nm", deviation},
            {"heading_deg", heading}
        }}
    };
}

static nlohmann::json make_point_feature(double lon, double lat,
    const std::string& callsign,
    const std::string& icao,
    const std::string& type)
{
    return {
        {"type", "Feature"},
        {"geometry", {
            {"type", "Point"},
            {"coordinates", {lon, lat}}
        }},
        {"properties", {
            {"callsign", callsign},
            {"icao", icao},
            {"type", type}
        }}
    };
}

std::string generate_geojson(const std::vector<Flight>& flights)
{
    nlohmann::json feature_collection = {
        {"type", "FeatureCollection"},
        {"features", nlohmann::json::array()}
    };

    for (const auto& flight : flights)
    {
        if (flight.actual_path.empty()) continue;

        nlohmann::json actual_feature = make_line_feature(flight.actual_path, flight.callsign,
            "actual", "#3B82F6", flight.ground_speed_kts, flight.deviation_nm, flight.heading_deg);
        actual_feature["properties"]["altitude_ft"] = flight.actual_path.back().altitude_ft;
        feature_collection["features"].push_back(actual_feature);

        if (!flight.optimal_path.empty())
            feature_collection["features"].push_back(
                make_line_feature(flight.optimal_path, flight.callsign,
                    "optimal", "#22C55E", flight.ground_speed_kts, flight.deviation_nm));

        if (flight.actual_path.size() >= 5)
        {
            auto drifted = simulate_wind_drift(flight.actual_path, 90.0, 15.0);
            if (!drifted.empty())
                feature_collection["features"].push_back(
                    make_line_feature(drifted, flight.callsign,
                        "wind_drift", "#EF4444", flight.ground_speed_kts, flight.deviation_nm));
        }

        if (!flight.origin_icao.empty())
            feature_collection["features"].push_back(
                make_point_feature(flight.actual_path.front().longitude,
                    flight.actual_path.front().latitude,
                    flight.callsign, flight.origin_icao, "origin"));

        if (!flight.destination_icao.empty())
            feature_collection["features"].push_back(
                make_point_feature(flight.actual_path.back().longitude,
                    flight.actual_path.back().latitude,
                    flight.callsign, flight.destination_icao, "destination"));
    }

    return feature_collection.dump(2);
}