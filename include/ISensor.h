/**
 * @file ISensor.h
 * @brief Интерфейс датчика (для множественного наследования)
 */
#pragma once

class ISensor {
public:
    virtual ~ISensor() = default;
    virtual double getCurrentVoltage() const = 0;
};