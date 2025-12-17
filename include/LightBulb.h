/**
 * @file LightBulb.h
 * @brief Конкретное устройство: умная лампочка
 */
#pragma once
#include "PoweredDevice.h"
#include <cstdint>

class LightBulb : public PoweredDevice {
public:
    LightBulb(const std::string& name, double powerW, 
              uint8_t brightness = 100, uint32_t color = 0xffffff);

    LightBulb(const LightBulb& other);
    LightBulb& operator=(const LightBulb& other);

    void turnOn() override;
    void turnOff() override;
    std::string getStatus() const override;
    double getPowerUsage() const override;

    void setBrightness(uint8_t b) { brightness_ = b; }
    void setColor(uint32_t rgb) { color_ = rgb; }
    uint8_t getBrightness() const { return brightness_; }
    uint32_t getColor() const { return color_; }

private:
    uint8_t brightness_ = 100;
    uint32_t color_ = 0xffffff;
};