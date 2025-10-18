cmake_minimum_required(VERSION 3.20)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_BUILD_TYPE Debug)

find_library(PQXX_LIB pqxx)
find_library(PQ_LIB pq)

add_subdirectory(dbconnect)
add_subdirectory(eop_time_series)
add_subdirectory(datafactory)
add_subdirectory(eop_iers_downloader)

set(CMAKE_BUILD_TYPE Debug)
