cmake_minimum_required(VERSION 3.26)
project(CorePilot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(src/engine)
add_subdirectory(src/platform)
add_subdirectory(src/shared)
add_subdirectory(src/broker)

include_directories(${CMAKE_SOURCE_DIR}/third_party)