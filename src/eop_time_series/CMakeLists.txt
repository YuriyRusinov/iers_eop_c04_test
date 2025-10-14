cmake_minimum_required(VERSION 3.20)

project(eop_fftw VERSION 1.0 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_BUILD_TYPE Debug)

find_package(PkgConfig REQUIRED)
pkg_search_module(FFTW REQUIRED fftw3 IMPORTED_TARGET)

find_library(PQXX_LIB pqxx)
find_library(PQ_LIB pq)

include_directories(${PROJECT_SOURCE_DIR}
                    ${CMAKE_CURRENT_BINARY_DIR}
                    PkgConfig::FFTW
                    )

set(CMAKE_BUILD_TYPE Debug)

set(HEADERS
    eopdata.h
    sdate.h
    fftw_eop.h
)

set(SOURCES
    eopdata.cpp
    fftw_eop.cpp
)
link_libraries(PkgConfig::FFTW -lfftw3_threads)
add_library(${PROJECT_NAME} SHARED ${SOURCES} ${HEADERS} )

target_include_directories(${PROJECT_NAME} PUBLIC
                           "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
                           "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
# Link the executable with the libpqxx libraries found by pkg-config
target_link_libraries(${PROJECT_NAME} -lpqxx -lpq PkgConfig::FFTW ${FFTW_THREADS_LIB} ${db_data_access})
# Add the include directories
target_include_directories(${PROJECT_NAME} PRIVATE PkgConfig::FFTW ${db_data_access_INCLUDE_DIRS})
install(TARGETS ${PROJECT_NAME}
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
    ARCHIVE DESTINATION lib
)
