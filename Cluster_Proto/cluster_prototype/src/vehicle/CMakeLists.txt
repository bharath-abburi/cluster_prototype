add_library(vehicle_lib
    VehicleData.cpp
)

target_include_directories(vehicle_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/include
)
