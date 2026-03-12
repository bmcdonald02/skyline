#pragma once

#include <vector>


#include "coordinate.h"

//Helper Functions
double to_radians(double degrees);
double to_degrees(double radians);


//Pre: 2 points with latitude, longitude; lat1 : double, lon1 : double, lat2 : double, lon2 : double
//Post: double, returns the great-circle distance between the two points in nautical miles
//Desc: Calculate the great-circle distance between two points in nautical miles (Haversine formula)
double haversine(double lat1, double lon1, double lat2, double lon2);


//Pre: 2 points with latitude, longitude; lat1 : double, lon1 : double, lat2 : double, lon2 : double
//Post: double, initial bearing in degrees (0-360) from Point A to Point B
//Desc: Calculates the initial bearing
double bearing(double lat1, double lon1, double lat2, double lon2);


//Pre: A starting and ending coordinate and a fraction, start : Coordinate, end : Coordinate, fraction : double
//Post: Returns a point alonge the great-circle path at the fraction provided i.e (0.0 start, 1.0 end)
//Desc: Linearly interpolates latitude, longitude, and altitude using the fraction value
//Note: Spherical Interpolation a possible expansion on this project
Coordinate interpolate_point(Coordinate start, Coordinate end, double fraction);

//Pre: A starting and ending coordinate and steps, start : Coordinate, end : Coordinate, steps : int
//Post: Return evenly spaced points along the great-circle between start and end (inclusive)
//Desc: Uses interpolate point, iterating fraction from 0.0 to 1.0
std::vector<Coordinate> great_circle_path(Coordinate start, Coordinate end, int steps);