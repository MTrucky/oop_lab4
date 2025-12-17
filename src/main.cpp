/**
 * @file main.cpp
 * @brief Тестовое приложение для демонстрации иерархии устройств умного дома
 */

#include <iostream>
#include "LightBulb.h"
#include "Thermostat.h"
#include "SmartOutlet.h"

using namespace std;

/**
 * @brief Вывод разделителя с заголовком
 * @param title Заголовок раздела
 */
void printSeparator(const char* title) {
    cout << "\n========== " << title << " ==========" << endl;
}

/**
 * @brief Точка входа в программу
 * @return Код завершения
 */
int main() {
    // Массив указателей на устройства (динамический массив)
    SmartDevice** devices = nullptr;
    const int DEVICE_COUNT = 3;
    
    try {
        // Выделение памяти под массив указателей
        devices = new SmartDevice*[DEVICE_COUNT];
        for (int i = 0; i < DEVICE_COUNT; ++i) {
            devices[i] = nullptr;
        }
        
        printSeparator("Создание объектов всех типов");
        
        // Создание объектов через new (может выбросить исключение)
        devices[0] = new LightBulb("Bedroom light", 9.0, 80, 0xffaa00);
        devices[1] = new Thermostat("Living room T", 5.0, 24.5, "heat");
        devices[2] = new SmartOutlet("Kitchen outlet", 0.5, 3600, 230);
        
        // Проверка создания
        for (int i = 0; i < DEVICE_COUNT; ++i) {
            cout << "✓ Создано: " << devices[i]->getName() << endl;
        }
        
        printSeparator("Полиморфный вызов (выключенные устройства)");
        for (int i = 0; i < DEVICE_COUNT; ++i) {
            cout << devices[i]->getName() << ": " << devices[i]->getStatus() << endl;
        }
        
        printSeparator("Включение устройств");
        for (int i = 0; i < DEVICE_COUNT; ++i) {
            devices[i]->turnOn();
            cout << "✓ " << devices[i]->getName() << " включено" << endl;
        }
        
        printSeparator("Полиморфный вызов (включенные устройства)");
        for (int i = 0; i < DEVICE_COUNT; ++i) {
            cout << devices[i]->getName() << ": " << devices[i]->getStatus() 
                 << ", Потребление: " << static_cast<PoweredDevice*>(devices[i])->getPowerUsage() << " Вт" 
                 << endl;
        }
        
        printSeparator("Работа статических членов");
        cout << "Общая потребленная энергия: " << SmartDevice::getTotalEnergyConsumed() << " кВт·ч" << endl;
        
        printSeparator("Тест копирования и присваивания");
        
        // Тест конструктора копирования
        LightBulb original("Original", 7.0, 50, 0x0000ff);
        original.turnOn();
        LightBulb copy(original);  // Конструктор копирования
        copy.setName("Copy");
        copy.setBrightness(75);
        copy.setColor(0x00ff00);
        
        cout << "Оригинал: " << original.getName() 
             << ", яркость=" << (int)original.getBrightness() 
             << ", цвет=" << original.getColor() << endl;
        cout << "Копия: " << copy.getName() 
             << ", яркость=" << (int)copy.getBrightness() 
             << ", цвет=" << copy.getColor() << endl;
        
        // Тест оператора присваивания
        LightBulb assign("Assign", 10.0);
        assign = original;  // Оператор присваивания
        assign.setName("Assigned");
        assign.setColor(0xff0000);
        
        cout << "После присваивания: " << assign.getName() 
             << ", яркость=" << (int)assign.getBrightness() 
             << ", цвет=" << assign.getColor() << endl;
        
        printSeparator("Множественное наследование (SmartOutlet + ISensor)");
        SmartOutlet* outlet = dynamic_cast<SmartOutlet*>(devices[2]);
        if (outlet != nullptr) {
            cout << "SmartOutlet напряжение: " << outlet->getCurrentVoltage() << "В" << endl;
            
            // Приведение к интерфейсу
            ISensor* sensor = outlet;
            cout << "ISensor напряжение: " << sensor->getCurrentVoltage() << "В" << endl;
        }
        
        printSeparator("Выключение устройств и очистка памяти");
        for (int i = 0; i < DEVICE_COUNT; ++i) {
            devices[i]->turnOff();
            cout << "✓ " << devices[i]->getName() << " выключено" << endl;
            
            // Удаление объекта (вызов виртуального деструктора)
            delete devices[i];
            devices[i] = nullptr;
        }
        
        // Удаление массива указателей
        delete[] devices;
        devices = nullptr;
        
        printSeparator("Финальная статистика");
        cout << "Общая потребленная энергия: " << SmartDevice::getTotalEnergyConsumed() << " кВт·ч" << endl;
        
    } catch (const bad_alloc& e) {
        cerr << " Ошибка выделения памяти: " << e.what() << endl;
        
        // Очистка в случае ошибки
        if (devices != nullptr) {
            for (int i = 0; i < DEVICE_COUNT; ++i) {
                if (devices[i] != nullptr) {
                    delete devices[i];
                    devices[i] = nullptr;
                }
            }
            delete[] devices;
            devices = nullptr;
        }
        return 1;
    } catch (const exception& e) {
        cerr << " Исключение: " << e.what() << endl;
        return 1;
    } catch (...) {
        cerr << " Неизвестное исключение!" << endl;
        return 1;
    }
    
    return 0;
}