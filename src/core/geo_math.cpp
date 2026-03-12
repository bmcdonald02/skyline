#include "geo_math.h"
#include <cmath>

constexpr double PI = 3.14159265358979323846;

//Helper function to calculate degrees to radians
double to_radians(double degrees) {
    return degrees * (PI / 180.0);
}

//Helper function to calculate radians to degrees
double to_degrees(double radians) {
    return radians * (180.0 / PI);
}

double haversine(double lat1, double lon1, double lat2, double lon2)
{

    //Convert degrees to radians

    double lat1_rad = to_radians(lat1);
    double lon1_rad = to_radians(lon1);

    double lat2_rad = to_radians(lat2);
    double lon2_rad = to_radians(lon2);

    //First part of Haversine
    double a = std::pow(std::sin((lat2_rad - lat1_rad) / 2), 2) + std::cos(lat1_rad) * std::cos(lat2_rad) * std::pow(std::sin((lon2_rad - lon1_rad) / 2), 2);

    //Second part
    double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));

    double distance_km = 6371 * c;

    //Convert to Nautical miles

    double nautical_miles = 0.539957 * distance_km;

    return nautical_miles;

}

double bearing(double lat1, double lon1, double lat2, double lon2)
{
    double lat1_rad = to_radians(lat1);
    double lon1_rad = to_radians(lon1);

    double lat2_rad = to_radians(lat2);
    double lon2_rad = to_radians(lon2);

    //Start of Bearing calculation

    double x = std::sin(lon2_rad - lon1_rad) * std::cos(lat2_rad);

    double y = std::cos(lat1_rad) * std::sin(lat2_rad) - std::sin(lat1_rad) * std::cos(lat2_rad);

    //Obtain Theta, converted to degrees
    double theta = to_degrees(std::atan2(x, y));

    double bearing = std::fmod(theta + 360, 360);

    return bearing;
}


Coordinate interpolate_point(Coordinate start, Coordinate end, double fraction)
{
    Coordinate result;

    result.latitude = start.latitude + fraction * (end.latitude - start.latitude);

    result.longitude = start.longitude + fraction * (end.longitude - start.longitude);

    result.altitude_ft = start.altitude_ft + fraction * (end.altitude_ft - start.altitude_ft);

    result.timestamp = start.timestamp + fraction * (end.timestamp - start.timestamp);

    return result;
}


std::vector<Coordinate> great_circle_path(Coordinate start, Coordinate end, int steps)
{
    std::vector<Coordinate> path_points;

    double fraction;

    for (int i = 0; i < steps; i++)
    {
        fraction = (double)i / (steps - 1);

        path_points.push_back(interpolate_point(start, end, fraction));

    }

    return path_points;

}