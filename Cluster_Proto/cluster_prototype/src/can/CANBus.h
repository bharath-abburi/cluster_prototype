#pragma once

#include "CANMessage.h"
#include <functional>
#include <unordered_map>
#include <vector>
#include <mutex>

namespace cluster { namespace can {

using CANCallback = std::function<void(const CANMessage&)>;

class CANBus {
public:
    CANBus();

    void registerCallback(uint32_t canId, CANCallback callback);
    void processMessage(const CANMessage& msg);
    void simulate();

private:
    std::unordered_map<uint32_t, std::vector<CANCallback>> callbacks_;
    std::mutex mutex_;
};

}} // namespace cluster::can
