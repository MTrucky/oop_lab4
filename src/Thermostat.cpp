#include "Thermostat.h"
#include <sstream>

Thermostat::Thermostat(const std::string& name, double powerW, double temp, const std::string& mode)
    : PoweredDevice(name, powerW), temperature_(temp), mode_(mode) {}

Thermostat::Thermostat(const Thermostat& other)
    : PoweredDevice(other), temperature_(other.temperature_), mode_(other.mode_) {}

Thermostat& Thermostat::operator=(const Thermostat& other) {
    if (this != &other) {
        PoweredDevice::operator=(other);
        temperature_ = other.temperature_;
        mode_ = other.mode_;
    }
    return *this;
}

void Thermostat::turnOn() {
    setOn(true);
}

void Thermostat::turnOff() {
    setOn(false);
    addEnergy(0.001);
}

std::string Thermostat::getStatus() const {
    std::stringstream ss;
    ss << (isOn() ? "ON" : "OFF") << " (Mode: " << mode_ << ", Temp: " << temperature_ << "°C)";
    return ss.str();
}