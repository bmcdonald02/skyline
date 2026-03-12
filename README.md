# skyline

I built this to track live flights on a map, compare where planes actually fly against the mathematically optimal great-circle route, and simulate how wind drift pulls them off course. The backend is C++20, the frontend is plain Vue 3, and the whole thing runs in Docker.

## How to run

1. Copy `.env.example` to `.env` and add your OpenSky client credentials
2. Run `docker compose up --build`
3. Open `http://localhost:8080`

Click a flight in the sidebar to see its actual path, optimal path, and wind drift overlay. Use the refresh button in the header to pull fresh data on demand.

## Why I made the choices I did

**C++ for the core** I wanted to own the math, not wrap a library. Haversine, bearing, great-circle interpolation, and deviation scoring are all implemented from scratch as pure functions. They have no side effects and are easy to unit test, which I do with Catch2.

**I gave the C++ binary its own HTTP server** Rather than writing a file to disk and having nginx serve it, I used cpp-httplib to host a `GET /api/flights` endpoint directly inside the binary. nginx proxies `/api/` to it and serves the static frontend. No shared volumes, no polling a file, just a normal HTTP request from the frontend to the backend.

**Fetching is driven by the frontend** The backend only calls OpenSky when the frontend asks for data. I added a 10-second TTL so the two simultaneous requests at startup (map and sidebar both mount at the same time) collapse into one OpenSky call. Between polls nothing runs.

**FlightTracker is the single source of truth** One class holds the in-memory flight map behind a mutex. When a request comes in, `get_geojson()` locks, checks the TTL, refreshes if stale, copies the map, releases the lock, then serializes. I release the lock before generating JSON so the mutex is never held during a slow operation.

**I only render paths when you select a flight** Loading 500+ flights with full LineString geometry for each one at once was killing the map. Now I just render plane icons by default (capped at 500) and only draw the actual path, great-circle, and wind drift for the selected flight.

**No build step on the frontend** Vue 3 loads from CDN, components are plain `.js` files, no npm or webpack. I wanted the frontend to be easy to inspect and modify without a toolchain getting in the way.

**Zoom crash fix** Leaflet throws a null reference if you remove layers while a zoom animation is running. I track zoom state with `zoomstart`/`zoomend` events and queue any render requests that arrive mid-zoom, then flush them once the animation settles.

## Build (local, Windows)

```bash
cmake -B build \
    -DCMAKE_TOOLCHAIN_FILE=<vcpkg_root>/scripts/buildsystems/vcpkg.cmake \
    -DVCPKG_TARGET_TRIPLET=x64-mingw-static \
    -G Ninja \
    -DCMAKE_C_COMPILER=gcc \
    -DCMAKE_CXX_COMPILER=g++
cmake --build build
ctest --output-on-failure
```
