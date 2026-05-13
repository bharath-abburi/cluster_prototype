#pragma once

#include "Telltales.h"
#include "WarningManager.h"
#include "../vehicle/VehicleData.h"
#include "../can/CANBus.h"

namespace cluster {

class InstrumentCluster {
public:
    InstrumentCluster();

    void init();
    void update();
    void render() const;

    vehicle::VehicleData& vehicleData();
    can::CANBus& canBus();

private:
    void onSpeedMessage(const can::CANMessage& msg);
    void onRPMMessage(const can::CANMessage& msg);
    void onFuelMessage(const can::CANMessage& msg);
    void onTemperatureMessage(const can::CANMessage& msg);

    void updateTelltales();

    vehicle::VehicleData vehicleData_;
    can::CANBus          canBus_;
    TelltaleManager      telltales_;
    WarningManager       warnings_;
};

} // namespace cluster
