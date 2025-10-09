cmake_minimum_required (VERSION 3.10)

project(db_data_access VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build)

if(CMAKE_VERSION VERSION_LESS "3.7.0")
    set(CMAKE_INCLUDE_CURRENT_DIR ON)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -lpqxx -lpq")

find_package(Qt5 COMPONENTS Core REQUIRED)
find_package(PkgConfig REQUIRED)

find_library(PQXX_LIB pqxx)
find_library(PQ_LIB pq)

include_directories(${PROJECT_SOURCE_DIR}
                    ${CMAKE_CURRENT_BINARY_DIR}
                    ${CMAKE_CURRENT_SOURCE_DIR}
                    )

set(CMAKE_BUILD_TYPE Debug)

set(HEADERS
    eopdatabase.h
    eoppgdatabase.h
    eopdbresult.h
    eopdbpgresult.h
)

set(SOURCES
    eopdatabase.cpp
    eoppgdatabase.cpp
    eopdbresult.cpp
    eopdbpgresult.cpp
)

add_library(${PROJECT_NAME} SHARED ${SOURCES} ${HEADERS} )

target_link_libraries(${PROJECT_NAME} -lpqxx -lpq)
message("dbconnect source dir ${CMAKE_CURRENT_SOURCE_DIR}")
target_include_directories(${PROJECT_NAME} PUBLIC
                           "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
                           "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/)
