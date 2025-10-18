cmake_minimum_required (VERSION 3.10)

project(eop_iers_downloader VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build)

if(CMAKE_VERSION VERSION_LESS "3.7.0")
    set(CMAKE_INCLUDE_CURRENT_DIR ON)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

find_package(Boost 1.70 REQUIRED COMPONENTS system)
find_package(CURL REQUIRED)

include_directories(${PROJECT_SOURCE_DIR}
                    ${CMAKE_CURRENT_BINARY_DIR}
                    ${CMAKE_CURRENT_SOURCE_DIR}
                    ${BOOST_INCLUDE_DIR}
                    )

set(CMAKE_BUILD_TYPE Debug)

set(HEADERS
    eop_downloader.hpp
)

set(SOURCES
    eop_downloader.cpp
)

add_library(${PROJECT_NAME} SHARED ${SOURCES} ${HEADERS} )

target_link_libraries(${PROJECT_NAME} PRIVATE CURL::libcurl eop_fftw)
target_include_directories(${PROJECT_NAME} PUBLIC
                           "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
                           "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
                           PRIVATE
                           # For this library's implementation
                           ${PROJECT_SOURCE_DIR}
                           ${CMAKE_CURRENT_BINARY_DIR}  # For generated headers
                           ${Boost_INCLUDE_DIRS}
)
