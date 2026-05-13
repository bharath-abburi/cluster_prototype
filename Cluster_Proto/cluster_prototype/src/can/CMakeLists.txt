add_library(can_lib
    CANMessage.cpp
    CANBus.cpp
)

target_include_directories(can_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
