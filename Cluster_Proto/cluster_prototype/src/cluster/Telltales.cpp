#include "Telltales.h"
#include <iostream>
#include <algorithm>

namespace cluster {

Telltale::Telltale(const std::string& name, TelltaleState state)
    : name(name), state(state) {}

std::string Telltale::stateStr() const {
    switch (state) {
        case TelltaleState::Off:      return "OFF";
        case TelltaleState::On:       return "ON";
        case TelltaleState::Blinking: return "BLINK";
        default:                      return "UNKNOWN";
    }
}

TelltaleManager::TelltaleManager() {
    telltales_.emplace_back("Seatbelt");
    telltales_.emplace_back("Handbrake");
    telltales_.emplace_back("EngineCheck");
    telltales_.emplace_back("DoorOpen");
    telltales_.emplace_back("LowFuel");
    telltales_.emplace_back("HighTemp");
    telltales_.emplace_back("TurnLeft");
    telltales_.emplace_back("TurnRight");
    telltales_.emplace_back("HighBeam");
}

void TelltaleManager::setState(const std::string& name, TelltaleState state) {
    auto it = std::find_if(telltales_.begin(), telltales_.end(),
        [&](const Telltale& t) { return t.name == name; });
    if (it != telltales_.end()) {
        it->state = state;
    }
}

TelltaleState TelltaleManager::getState(const std::string& name) const {
    auto it = std::find_if(telltales_.begin(), telltales_.end(),
        [&](const Telltale& t) { return t.name == name; });
    if (it != telltales_.end()) {
        return it->state;
    }
    return TelltaleState::Off;
}

void TelltaleManager::printAll() const {
    std::cout << "  Telltales:\n";
    for (const auto& t : telltales_) {
        if (t.state != TelltaleState::Off) {
            std::cout << "    [" << t.stateStr() << "] " << t.name << "\n";
        }
    }
}

} // namespace cluster
