#pragma once

#include <vector>
#include <string>
#include "flight.h"

//Pre:  A vector of flights : const vector<Flight>&
//Post: A GeoJSON FeatureCollection string : string
//Desc: Serializes all flight paths as a GeoJSON FeatureCollection with actual, optimal, and wind-drift paths
std::string generate_geojson(const std::vector<Flight>& flights);