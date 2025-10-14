cmake_minimum_required(VERSION 3.20)

project(eop_dataaccess VERSION 1.0 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_BUILD_TYPE Debug)

find_library(PQXX_LIB pqxx)
find_library(PQ_LIB pq)

include_directories(${PROJECT_SOURCE_DIR}
                    ${CMAKE_CURRENT_BINARY_DIR}
                    ${CMAKE_SOURCE_DIR}
                    ${CMAKE_CURRENT_SOURCE_DIR}
                    #${db_data_access_INCLUDE_DIR}
                    #${eop_dataaccess_INCLUDE_DIR}
                    #${eop_fftw_INCLUDE_DIR}
                   )

set(CMAKE_BUILD_TYPE Debug)

set(HEADERS
    dbloader.h
    dbwriter.h
)

set(SOURCES
    dbloader.cpp
    dbwriter.cpp
)
add_library(${PROJECT_NAME} SHARED ${SOURCES} ${HEADERS} )

target_include_directories(${PROJECT_NAME} PUBLIC
                           "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
                           "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${eop_fftw_INCLUDE_DIR} ${db_data_access_INCLUDE_DIR} )
# Link the executable with the libpqxx libraries found by pkg-config
target_link_libraries(${PROJECT_NAME} db_data_access eop_fftw -lpqxx -lpq )
# Add the include directories
target_include_directories(${PROJECT_NAME} PRIVATE  ${db_data_access_INCLUDE_DIRS} ${eop_fftw_INCLUDE_DIRS})
install(TARGETS ${PROJECT_NAME}
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
    ARCHIVE DESTINATION lib
)
