#pragma once

#include <string>
#include <vector>


#include "flight.h"

//Pre: N/A
//Post: Raw response body from the opensky-network endpoint
//Desc: Fetches the opensky network api for all traffic data
std::string fetch_raw_states();

//Pre: N/A
//Post: an organized vector of Flight objects
//Desc: Fetches the opensky network api for all traffic data
std::vector<Flight> fetch_flights();