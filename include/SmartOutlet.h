/**
 * @file SmartOutlet.h
 * @brief Составное устройство: розетка + датчик напряжения
 */
#pragma once
#include "PoweredDevice.h"
#include "ISensor.h"

class SmartOutlet : public PoweredDevice, public ISensor {
public:
    SmartOutlet(const std::string& name, double powerW,
                double maxPower = 3600.0, double voltage = 230.0);

    SmartOutlet(const SmartOutlet& other);
    SmartOutlet& operator=(const SmartOutlet& other);

    void turnOn() override;
    void turnOff() override;
    std::string getStatus() const override;
    double getPowerUsage() const override;
    double getCurrentVoltage() const override { return currentVoltage_; }

private:
    double maxPowerW_;
    double currentVoltage_;
};