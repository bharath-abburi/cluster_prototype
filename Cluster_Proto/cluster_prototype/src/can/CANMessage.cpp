#include "CANMessage.h"
#include <cstring>
#include <sstream>
#include <iomanip>

namespace cluster { namespace can {

CANMessage::CANMessage() : id(0), dlc(0) {
    std::memset(data, 0, sizeof(data));
}

CANMessage::CANMessage(uint32_t id, uint8_t dlc, const uint8_t* payload)
    : id(id), dlc(dlc) {
    std::memset(data, 0, sizeof(data));
    if (payload && dlc <= 8) {
        std::memcpy(data, payload, dlc);
    }
}

std::string CANMessage::toString() const {
    std::ostringstream oss;
    oss << "CAN [0x" << std::hex << std::uppercase << std::setw(3) << std::setfill('0') << id
        << "] DLC=" << std::dec << static_cast<int>(dlc) << " Data=";
    for (uint8_t i = 0; i < dlc; ++i) {
        oss << std::hex << std::uppercase << std::setw(2) << std::setfill('0')
            << static_cast<int>(data[i]) << " ";
    }
    return oss.str();
}

}} // namespace cluster::can
