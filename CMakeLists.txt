cmake_minimum_required(VERSION 3.10)

project(astar)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Include headers
include_directories(include)

# Find SFML
find_package(SFML 2.5 COMPONENTS system window graphics network audio REQUIRED)

# Collect all source files
file(GLOB SOURCES "src/*.cpp")

# ✅ Build executable FIRST
add_executable(astar ${SOURCES})

# ✅ THEN link SFML libraries
target_link_libraries(astar sfml-system sfml-window sfml-graphics)
