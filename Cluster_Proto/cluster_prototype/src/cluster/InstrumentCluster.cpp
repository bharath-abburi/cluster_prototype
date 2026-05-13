#include "InstrumentCluster.h"
#include <iostream>
#include <cstring>

namespace cluster {

InstrumentCluster::InstrumentCluster() = default;

void InstrumentCluster::init() {
    canBus_.registerCallback(0x100, [this](const can::CANMessage& m) { onSpeedMessage(m); });
    canBus_.registerCallback(0x101, [this](const can::CANMessage& m) { onRPMMessage(m); });
    canBus_.registerCallback(0x102, [this](const can::CANMessage& m) { onFuelMessage(m); });
    canBus_.registerCallback(0x103, [this](const can::CANMessage& m) { onTemperatureMessage(m); });
}

void InstrumentCluster::update() {
    canBus_.simulate();
    updateTelltales();
    warnings_.evaluateVehicleState(
        vehicleData_.fuelPercent,
        vehicleData_.tempCelsius,
        vehicleData_.rpm
    );
}

void InstrumentCluster::render() const {
    std::cout << "====================================\n";
    std::cout << "   INSTRUMENT CLUSTER DISPLAY\n";
    std::cout << "====================================\n";
    std::cout << "  " << vehicleData_.toString() << "\n";
    telltales_.printAll();
    warnings_.printActive();
    std::cout << "====================================\n\n";
}

vehicle::VehicleData& InstrumentCluster::vehicleData() {
    return vehicleData_;
}

can::CANBus& InstrumentCluster::canBus() {
    return canBus_;
}

void InstrumentCluster::onSpeedMessage(const can::CANMessage& msg) {
    uint16_t speed = static_cast<uint16_t>(msg.data[0] | (msg.data[1] << 8));
    vehicleData_.updateSpeed(speed);
}

void InstrumentCluster::onRPMMessage(const can::CANMessage& msg) {
    uint16_t rpm = static_cast<uint16_t>(msg.data[0] | (msg.data[1] << 8));
    vehicleData_.updateRPM(rpm);
}

void InstrumentCluster::onFuelMessage(const can::CANMessage& msg) {
    vehicleData_.updateFuel(msg.data[0]);
}

void InstrumentCluster::onTemperatureMessage(const can::CANMessage& msg) {
    int16_t temp = static_cast<int16_t>(msg.data[0] | (msg.data[1] << 8));
    vehicleData_.updateTemperature(temp);
}

void InstrumentCluster::updateTelltales() {
    telltales_.setState("LowFuel",
        vehicleData_.fuelPercent < 15 ? TelltaleState::On : TelltaleState::Off);
    telltales_.setState("HighTemp",
        vehicleData_.tempCelsius > 100 ? TelltaleState::Blinking : TelltaleState::Off);
    telltales_.setState("EngineCheck",
        vehicleData_.rpm > 7000 ? TelltaleState::Blinking : TelltaleState::Off);
}

} // namespace cluster
