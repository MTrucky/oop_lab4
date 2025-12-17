#include "SmartDevice.h"

double SmartDevice::totalEnergyConsumed_ = 0.0;

SmartDevice::SmartDevice(const std::string& name) : name_(name), isOn_(false) {}
SmartDevice::~SmartDevice() = default;

SmartDevice::SmartDevice(const SmartDevice& other) 
    : name_(other.name_), isOn_(other.isOn_) {}

SmartDevice& SmartDevice::operator=(const SmartDevice& other) {
    if (this != &other) {
        name_ = other.name_;
        isOn_ = other.isOn_;
    }
    return *this;
}

void SmartDevice::addEnergy(double kwh) {
    totalEnergyConsumed_ += kwh;
}

double SmartDevice::getTotalEnergyConsumed() {
    return totalEnergyConsumed_;
}