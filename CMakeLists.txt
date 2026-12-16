
cmake_minimum_required(VERSION 3.10)

project(TrafficSimulator)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SFML location
set(SFML_DIR "C:/SFML-2.6.2/lib/cmake/SFML")

# Find SFML
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Project source files
file(GLOB SOURCES src/*.cpp)

add_executable(TrafficSimulator ${SOURCES})

# Link SFML
target_link_libraries(TrafficSimulator
    sfml-graphics
    sfml-window
    sfml-system
)

# Copy project resources
file(COPY data assets DESTINATION ${CMAKE_BINARY_DIR})

set(SFML_DIR "C:/SFML-2.6.2/lib/cmake/SFML")

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

target_link_libraries(TrafficSimulator
    sfml-graphics
    sfml-window
    sfml-system
)
