cmake_minimum_required(VERSION 3.20)

project(import_app VERSION 1.0)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build)

if(CMAKE_VERSION VERSION_LESS "3.7.0")
    set(CMAKE_INCLUDE_CURRENT_DIR ON)
endif()

set(CMAKE_BUILD_TYPE Debug)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -lpqxx -lpq")

find_package(PkgConfig REQUIRED)
find_library(PQXX_LIB pqxx REQUIRED)
find_library(PQ_LIB pq)

pkg_check_modules(FFTW IMPORTED_TARGET REQUIRED fftw3)
pkg_check_modules(PQXX IMPORTED_TARGET REQUIRED libpqxx)

message("current source dir is ${CMAKE_CURRENT_SOURCE_DIR}")

include_directories(${PROJECT_SOURCE_DIR}
                    ${CMAKE_CURRENT_BINARY_DIR}
                    ${CMAKE_SOURCE_DIR}
                    ${PQXX_INCLUDE_DIR}
                    ${CMAKE_CURRENT_SOURCE_DIR}
)

set(CMAKE_BUILD_TYPE Debug)

set(HEADERS
)

set(SOURCES
    main.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} )

target_link_libraries(${PROJECT_NAME} PRIVATE -lpqxx -lpq db_data_access eop_dataaccess eop_fftw)
# db_data_access eop_dataaccess  eop_fftw
#message("eop data include dir ${eop_fftw_INCLUDE_DIRS}")
#message("database include dir ${db_data_access_INCLUDE_DIRS}")

install(TARGETS ${PROJECT_NAME}
  RUNTIME DESTINATION bin
)
