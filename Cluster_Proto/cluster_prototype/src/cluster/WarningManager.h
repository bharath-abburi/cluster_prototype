#pragma once

#include <cluster_prototype/common.h>
#include <string>
#include <vector>

namespace cluster {

struct Warning {
    std::string  message;
    WarningLevel level;

    Warning(const std::string& msg, WarningLevel lvl);
    std::string levelStr() const;
};

class WarningManager {
public:
    void addWarning(const std::string& message, WarningLevel level);
    void clearWarnings();
    void evaluateVehicleState(uint8_t fuel, int16_t temp, uint16_t rpm);
    void printActive() const;

private:
    std::vector<Warning> warnings_;
};

} // namespace cluster
