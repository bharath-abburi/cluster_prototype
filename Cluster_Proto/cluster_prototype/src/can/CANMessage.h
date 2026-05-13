#pragma once

#include <cstdint>
#include <vector>
#include <string>

namespace cluster { namespace can {

struct CANMessage {
    uint32_t id;
    uint8_t  dlc;
    uint8_t  data[8];

    CANMessage();
    CANMessage(uint32_t id, uint8_t dlc, const uint8_t* payload);

    std::string toString() const;
};

}} // namespace cluster::can
