cmake_minimum_required(VERSION 3.16)
project(cluster_prototype VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Sub-modules
add_subdirectory(src/can)
add_subdirectory(src/vehicle)
add_subdirectory(src/cluster)

# Main executable
add_executable(${PROJECT_NAME} src/main.cpp)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        cluster_lib
        can_lib
        vehicle_lib
)
