cmake_minimum_required(VERSION 3.20)

project(eopdownload_app VERSION 1.0)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build)

if(CMAKE_VERSION VERSION_LESS "3.7.0")
    set(CMAKE_INCLUDE_CURRENT_DIR ON)
endif()

set(CMAKE_BUILD_TYPE Debug)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ")

if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

find_package(Boost 1.70 REQUIRED COMPONENTS system filesystem)
find_package(OpenSSL REQUIRED)

message("current source dir is ${CMAKE_CURRENT_SOURCE_DIR}")

include_directories(${PROJECT_SOURCE_DIR}
                    ${CMAKE_CURRENT_BINARY_DIR}
                    ${CMAKE_SOURCE_DIR}
                    ${CMAKE_CURRENT_SOURCE_DIR}
)

set(CMAKE_BUILD_TYPE Debug)

set(HEADERS
)

set(SOURCES
    main.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} )
target_link_libraries(${PROJECT_NAME} PRIVATE eop_fftw eop_iers_downloader)

target_include_directories(${PROJECT_NAME} PRIVATE  ${eop_iers_downloader} ${eop_fftw_INCLUDE_DIRS})

target_link_libraries(${PROJECT_NAME} PRIVATE
    Boost::system
    Boost::filesystem
    OpenSSL::SSL
    OpenSSL::Crypto
)
# Optional: Add compiler flags
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
install(TARGETS ${PROJECT_NAME}
  RUNTIME DESTINATION bin
)
