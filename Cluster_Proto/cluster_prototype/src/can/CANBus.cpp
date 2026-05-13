#include "CANBus.h"
#include <iostream>
#include <cstdlib>

namespace cluster { namespace can {

CANBus::CANBus() = default;

void CANBus::registerCallback(uint32_t canId, CANCallback callback) {
    std::lock_guard<std::mutex> lock(mutex_);
    callbacks_[canId].push_back(std::move(callback));
}

void CANBus::processMessage(const CANMessage& msg) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = callbacks_.find(msg.id);
    if (it != callbacks_.end()) {
        for (auto& cb : it->second) {
            cb(msg);
        }
    }
}

void CANBus::simulate() {
    // Simulate speed message (ID 0x100)
    {
        uint8_t payload[8] = {};
        uint16_t speed = static_cast<uint16_t>(std::rand() % 240);
        payload[0] = static_cast<uint8_t>(speed & 0xFF);
        payload[1] = static_cast<uint8_t>((speed >> 8) & 0xFF);
        CANMessage msg(0x100, 2, payload);
        std::cout << "  TX: " << msg.toString() << "\n";
        processMessage(msg);
    }

    // Simulate RPM message (ID 0x101)
    {
        uint8_t payload[8] = {};
        uint16_t rpm = static_cast<uint16_t>(std::rand() % 8000);
        payload[0] = static_cast<uint8_t>(rpm & 0xFF);
        payload[1] = static_cast<uint8_t>((rpm >> 8) & 0xFF);
        CANMessage msg(0x101, 2, payload);
        std::cout << "  TX: " << msg.toString() << "\n";
        processMessage(msg);
    }

    // Simulate fuel level message (ID 0x102)
    {
        uint8_t payload[8] = {};
        payload[0] = static_cast<uint8_t>(std::rand() % 101);
        CANMessage msg(0x102, 1, payload);
        std::cout << "  TX: " << msg.toString() << "\n";
        processMessage(msg);
    }

    // Simulate temperature message (ID 0x103)
    {
        uint8_t payload[8] = {};
        int16_t temp = static_cast<int16_t>(60 + std::rand() % 60);
        payload[0] = static_cast<uint8_t>(temp & 0xFF);
        payload[1] = static_cast<uint8_t>((temp >> 8) & 0xFF);
        CANMessage msg(0x103, 2, payload);
        std::cout << "  TX: " << msg.toString() << "\n";
        processMessage(msg);
    }
}

}} // namespace cluster::can
