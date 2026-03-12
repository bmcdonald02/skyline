#include "deviation_engine.h"
#include "geo_math.h"
#include <limits>
#include <cmath>

double compute_deviation(const Flight& flight)
{
    if (flight.actual_path.empty() || flight.optimal_path.empty()) return 0.0;

    double total = 0.0;

    for (const auto& actual : flight.actual_path)
    {
        double min_dist = std::numeric_limits<double>::max();

        for (const auto& optimal : flight.optimal_path)
        {
            double dist = haversine(actual.latitude, actual.longitude,
                                    optimal.latitude, optimal.longitude);
            if (dist < min_dist) min_dist = dist;
        }

        total += min_dist;
    }


    return total / flight.actual_path.size();
}


std::vector<Coordinate> simulate_wind_drift(const std::vector<Coordinate>& path, double drift_angle_deg, double drift_magnitude_nm)
{
    if (path.size() < 2) return path;
    
    std::vector<Coordinate> drifted;
    const double R = 6371000.0;
    const double dist_m = drift_magnitude_nm / 0.000539957;

    for (size_t i = 0; i < path.size(); i++)
    {
        double seg_bearing = (i + 1 < path.size())
            ? bearing(path[i].latitude, path[i].longitude,
                      path[i+1].latitude, path[i+1].longitude)
            : bearing(path[i-1].latitude, path[i-1].longitude,
                      path[i].latitude, path[i].longitude);

        double theta = to_radians(std::fmod(seg_bearing + drift_angle_deg, 360.0));
        double lat1  = to_radians(path[i].latitude);
        double lon1  = to_radians(path[i].longitude);
        double d     = dist_m / R;

        double lat2 = std::asin(std::sin(lat1)*std::cos(d) + std::cos(lat1)*std::sin(d)*std::cos(theta));
        double lon2 = lon1 + std::atan2(std::sin(theta)*std::sin(d)*std::cos(lat1), std::cos(d) - std::sin(lat1)*std::sin(lat2));

        Coordinate c = path[i];
        c.latitude  = to_degrees(lat2);
        c.longitude = to_degrees(lon2);
        drifted.push_back(c);
    }

    return drifted;
}

std::vector<Coordinate> simulate_atc_reroute(const std::vector<Coordinate>& path, int waypoint_index, Coordinate detour_point)
{
    std::vector<Coordinate> rerouted(path.begin(), path.begin() + waypoint_index + 1);
    rerouted.push_back(detour_point);
    rerouted.insert(rerouted.end(), path.begin() + waypoint_index + 1, path.end());
    return rerouted;
}