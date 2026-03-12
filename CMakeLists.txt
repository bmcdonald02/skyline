# cmake .. -DCMAKE_TOOLCHAIN_FILE=D:/vcpkg/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-mingw-static -G "Ninja" -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
# cmake --build .
# ctest --output-on-failure

cmake_minimum_required(VERSION 3.20)
project(skyline VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(Catch2 REQUIRED)
find_package(httplib REQUIRED)

add_library(skyline_lib
    src/core/geo_math.cpp
    src/core/flight_tracker.cpp
    src/ingestion/opensky_client.cpp
    src/simulation/deviation_engine.cpp
    src/visualization/geojson_exporter.cpp
)

target_include_directories(skyline_lib PUBLIC 
    src/core/
    src/models/
    src/ingestion/
    src/simulation/
    src/visualization/
)

target_link_libraries(skyline_lib
    PRIVATE CURL::libcurl
    PRIVATE nlohmann_json::nlohmann_json
)

add_executable(skyline src/main.cpp)
target_link_libraries(skyline PRIVATE skyline_lib httplib::httplib)

enable_testing()

add_executable(skyline_tests
    src/tests/test_geo_math.cpp
)

target_link_libraries(skyline_tests
    PRIVATE skyline_lib
    PRIVATE Catch2::Catch2WithMain
)

include(CTest)
include(Catch)
catch_discover_tests(skyline_tests)