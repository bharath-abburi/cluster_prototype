#include "VehicleData.h"
#include <sstream>

namespace cluster { namespace vehicle {

void VehicleData::updateSpeed(uint16_t speed) {
    speedKmh = speed;
}

void VehicleData::updateRPM(uint16_t r) {
    rpm = r;
}

void VehicleData::updateFuel(uint8_t fuel) {
    fuelPercent = fuel;
}

void VehicleData::updateTemperature(int16_t temp) {
    tempCelsius = temp;
}

std::string VehicleData::toString() const {
    std::ostringstream oss;
    oss << "Speed: " << speedKmh << " km/h | "
        << "RPM: " << rpm << " | "
        << "Fuel: " << static_cast<int>(fuelPercent) << "% | "
        << "Temp: " << tempCelsius << " C";
    return oss.str();
}

}} // namespace cluster::vehicle
