#pragma once

#include <cluster_prototype/common.h>
#include <cstdint>
#include <string>

namespace cluster { namespace vehicle {

struct VehicleData {
    uint16_t speedKmh     = 0;
    uint16_t rpm          = 0;
    uint8_t  fuelPercent  = 0;
    int16_t  tempCelsius  = 0;
    bool     seatbelt     = false;
    bool     handbrake    = false;
    bool     engineCheck  = false;
    bool     doorOpen     = false;

    void updateSpeed(uint16_t speed);
    void updateRPM(uint16_t rpm);
    void updateFuel(uint8_t fuel);
    void updateTemperature(int16_t temp);

    std::string toString() const;
};

}} // namespace cluster::vehicle
