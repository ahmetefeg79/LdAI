cmake_minimum_required(VERSION 3.21)
project(ldai VERSION 1.0.0)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Imported Geode project but GEODE_SDK is not defined! Set the GEODE_SDK environment variable to the path of the Geode SDK.")
endif()

include(FetchContent)
file(TO_CMAKE_PATH "$ENV{GEODE_SDK}" GEODE_SDK_PATH)
FetchContent_Declare(geode-sdk SOURCE_DIR "${GEODE_SDK_PATH}")
FetchContent_MakeAvailable(geode-sdk)

setup_geode_mod(${PROJECT_NAME})
