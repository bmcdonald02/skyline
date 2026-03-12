#pragma once

#include <vector>
#include "flight.h"
#include "geo_math.h"

//Pre: A Flight reference : const Flight&
//Post: Returns the average lateral deviation in nautical miles : double
//Desc: Computes the average lateral deviation between the flight's actual path and optimal great-circle path
double compute_deviation(const Flight& flight);

//Pre: A path, drift angle in degrees, drift magnitude in nautical miles : const vector<Coordinate>&, double, double
//Post: Returns a new path offset laterally to simulate wind : vector<Coordinate>
//Desc: Offsets every point in the path perpendicular to the flight direction by drift_magnitude_nm
std::vector<Coordinate> simulate_wind_drift(const std::vector<Coordinate>& path, double drift_angle_deg, double drift_magnitude_nm);

//Pre: A path, waypoint index, and detour coordinate : const vector<Coordinate>&, int, Coordinate
//Post: Returns a new path with the detour point inserted at waypoint_index : vector<Coordinate>
//Desc: Inserts a detour point to simulate ATC issuing a reroute at a given waypoint
std::vector<Coordinate> simulate_atc_reroute(const std::vector<Coordinate>& path, int waypoint_index, Coordinate detour_point);