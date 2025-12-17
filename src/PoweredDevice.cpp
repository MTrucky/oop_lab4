#include "PoweredDevice.h"

PoweredDevice::PoweredDevice(const std::string& name, double powerW) 
    : SmartDevice(name), powerConsumptionW_(powerW) {}

double PoweredDevice::getPowerUsage() const {
    return isOn() ? powerConsumptionW_ : 0.0;
}