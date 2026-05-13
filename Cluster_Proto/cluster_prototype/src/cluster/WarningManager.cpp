#include "WarningManager.h"
#include <iostream>

namespace cluster {

Warning::Warning(const std::string& msg, WarningLevel lvl)
    : message(msg), level(lvl) {}

std::string Warning::levelStr() const {
    switch (level) {
        case WarningLevel::Info:     return "INFO";
        case WarningLevel::Warning:  return "WARN";
        case WarningLevel::Critical: return "CRIT";
        default:                     return "NONE";
    }
}

void WarningManager::addWarning(const std::string& message, WarningLevel level) {
    warnings_.emplace_back(message, level);
}

void WarningManager::clearWarnings() {
    warnings_.clear();
}

void WarningManager::evaluateVehicleState(uint8_t fuel, int16_t temp, uint16_t rpm) {
    clearWarnings();

    if (fuel < 10) {
        addWarning("Fuel level critically low!", WarningLevel::Critical);
    } else if (fuel < 25) {
        addWarning("Low fuel warning", WarningLevel::Warning);
    }

    if (temp > 110) {
        addWarning("Engine overheating!", WarningLevel::Critical);
    } else if (temp > 95) {
        addWarning("High engine temperature", WarningLevel::Warning);
    }

    if (rpm > 7000) {
        addWarning("RPM in redline zone!", WarningLevel::Critical);
    } else if (rpm > 6000) {
        addWarning("High RPM warning", WarningLevel::Warning);
    }
}

void WarningManager::printActive() const {
    if (warnings_.empty()) return;
    std::cout << "  Warnings:\n";
    for (const auto& w : warnings_) {
        std::cout << "    [" << w.levelStr() << "] " << w.message << "\n";
    }
}

} // namespace cluster
