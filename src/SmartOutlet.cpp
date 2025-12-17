#include "SmartOutlet.h"
#include <sstream>

SmartOutlet::SmartOutlet(const std::string& name, double powerW, double maxPower, double voltage)
    : PoweredDevice(name, powerW), maxPowerW_(maxPower), currentVoltage_(voltage) {}

SmartOutlet::SmartOutlet(const SmartOutlet& other)
    : PoweredDevice(other), maxPowerW_(other.maxPowerW_), currentVoltage_(other.currentVoltage_) {}

SmartOutlet& SmartOutlet::operator=(const SmartOutlet& other) {
    if (this != &other) {
        PoweredDevice::operator=(other);
        maxPowerW_ = other.maxPowerW_;
        currentVoltage_ = other.currentVoltage_;
    }
    return *this;
}

void SmartOutlet::turnOn() {
    setOn(true);
}

void SmartOutlet::turnOff() {
    setOn(false);
    addEnergy(0.001);
}

std::string SmartOutlet::getStatus() const {
    std::stringstream ss;
    ss << (isOn() ? "ON" : "OFF") << " (Voltage: " << currentVoltage_ << "V)";
    return ss.str();
}

double SmartOutlet::getPowerUsage() const {
    return isOn() ? powerConsumptionW_ : 0.0;
}