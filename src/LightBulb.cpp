#include "LightBulb.h"
#include <sstream>
#include <iomanip>

LightBulb::LightBulb(const std::string& name, double powerW, uint8_t brightness, uint32_t color)
    : PoweredDevice(name, powerW), brightness_(brightness), color_(color) {}

LightBulb::LightBulb(const LightBulb& other) 
    : PoweredDevice(other), brightness_(other.brightness_), color_(other.color_) {}

LightBulb& LightBulb::operator=(const LightBulb& other) {
    if (this != &other) {
        PoweredDevice::operator=(other);
        brightness_ = other.brightness_;
        color_ = other.color_;
    }
    return *this;
}

void LightBulb::turnOn() {
    setOn(true);
}

void LightBulb::turnOff() {
    setOn(false);
    addEnergy(0.001); // Добавляем энергию для демонстрации (1 Вт·ч)
}

std::string LightBulb::getStatus() const {
    std::stringstream ss;
    ss << (isOn() ? "ON" : "OFF") << " (Brightness: " << static_cast<int>(brightness_) << "%, Color: " 
       << std::hex << std::setw(6) << std::setfill('0') << color_ << std::dec << ")";
    return ss.str();
}

double LightBulb::getPowerUsage() const {
    return isOn() ? powerConsumptionW_ * brightness_ / 100.0 : 0.0;
}