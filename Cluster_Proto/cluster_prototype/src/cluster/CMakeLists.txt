add_library(cluster_lib
    InstrumentCluster.cpp
    Telltales.cpp
    WarningManager.cpp
)

target_include_directories(cluster_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(cluster_lib
    PUBLIC
        can_lib
        vehicle_lib
)
