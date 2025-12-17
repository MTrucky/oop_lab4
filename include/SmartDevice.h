/**
 * @file SmartDevice.h
 * @brief Абстрактный базовый класс любого умного устройства
 */
#pragma once
#include <string>

class SmartDevice {
public:
    explicit SmartDevice(const std::string& name);
    virtual ~SmartDevice();

    SmartDevice(const SmartDevice& other);
    SmartDevice& operator=(const SmartDevice& other);

    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual std::string getStatus() const = 0;

    const std::string& getName() const { return name_; }
    static double getTotalEnergyConsumed();   // кВт·ч
    
    void setName(const std::string& name) { name_ = name; }

protected:
    void addEnergy(double kwh);               // вызывается при выключении
    bool isOn() const { return isOn_; }
    void setOn(bool state) { isOn_ = state; }  // <-- ДОБАВЛЕНО

private:
    std::string name_;
    bool isOn_ = false;
    static double totalEnergyConsumed_;       // накопленный кВт·ч
};