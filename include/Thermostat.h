/**
 * @file Thermostat.h
 * @brief Конкретное устройство: термостат
 */
#pragma once
#include "PoweredDevice.h"
#include <string>

class Thermostat : public PoweredDevice {
public:
    Thermostat(const std::string& name, double powerW,
               double temp = 22.0, const std::string& mode = "auto");

    Thermostat(const Thermostat& other);
    Thermostat& operator=(const Thermostat& other);

    void turnOn() override;
    void turnOff() override;
    std::string getStatus() const override;

    void setTemperature(double t) { temperature_ = t; }
    void setMode(const std::string& m) { mode_ = m; }

private:
    double temperature_;
    std::string mode_;
};