/**
 * @file PoweredDevice.h
 * @brief Промежуточный класс: устройство, потребляющее энергию
 */
#pragma once
#include "SmartDevice.h"

class PoweredDevice : public SmartDevice {
public:
    PoweredDevice(const std::string& name, double powerW);

    double getPowerConsumption() const { return powerConsumptionW_; }

    /**
     * @brief Виртуальная функция с реализацией по умолчанию
     * @return Текущее потребление (0 если выключено)
     */
    virtual double getPowerUsage() const;

protected:
    double powerConsumptionW_;   // Вт в активном состоянии
};