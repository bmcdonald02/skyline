#include <iostream>
#include "flight_tracker.h"
#include <httplib.h>

int main()
{
    FlightTracker tracker;
    httplib::Server svr;

    svr.Get("/api/flights", [&tracker](const httplib::Request&, httplib::Response& res) {
        res.set_content(tracker.get_geojson(), "application/json");
    });

    std::cout << "Listening on port 4000\n" << std::flush;
    svr.listen("0.0.0.0", 4000);

    return 0;
}