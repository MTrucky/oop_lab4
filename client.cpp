/**
 * @file client.cpp
 * @brief Общий клиентский код для тестирования библиотеки
 */

#include <iostream>
#include "LightBulb.h"
#include "Thermostat.h"
#include "SmartOutlet.h"


using namespace std;

/**
 * @brief Выполняет тестирование функциональности библиотеки
 */
void runClientTests() {
    try {
        // Создание массива устройств (динамический массив)
        SmartDevice** devices = new SmartDevice*[3];
        
        // Создание объектов всех типов
        devices[0] = new LightBulb("Bedroom light", 9.0, 80, 0xffaa00);
        devices[1] = new Thermostat("Living room T", 5.0, 24.5, "heat");
        devices[2] = new SmartOutlet("Kitchen outlet", 0.5, 3600, 230);
        
        cout << "\n--- Создание объектов всех типов ---" << endl;
        for (int i = 0; i < 3; ++i) {
            cout << "✓ Создано: " << devices[i]->getName() << endl;
        }
        
        cout << "\n--- Полиморфный вызов (до включения) ---" << endl;
        for (int i = 0; i < 3; ++i) {
            cout << devices[i]->getName() << ": " << devices[i]->getStatus() << endl;
        }
        
        cout << "\n--- Включение устройств ---" << endl;
        for (int i = 0; i < 3; ++i) {
            devices[i]->turnOn();
            cout << "✓ " << devices[i]->getName() << " включено" << endl;
        }
        
        cout << "\n--- Полиморфный вызов (после включения) ---" << endl;
        for (int i = 0; i < 3; ++i) {
            cout << devices[i]->getName() << ": " << devices[i]->getStatus() 
                 << ", Потребление: " << static_cast<PoweredDevice*>(devices[i])->getPowerUsage() << " Вт" 
                 << endl;
        }
        
        cout << "\n--- Работа статических членов ---" << endl;
        cout << "Общая потребленная энергия: " << SmartDevice::getTotalEnergyConsumed() << " кВт·ч" << endl;
        
        cout << "\n--- Тест копирования и присваивания ---" << endl;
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
        
        LightBulb assign("Assign", 10.0);
        assign = original;  // Оператор присваивания
        assign.setName("Assigned");
        assign.setColor(0xff0000);
        
        cout << "После присваивания: " << assign.getName() 
             << ", яркость=" << (int)assign.getBrightness() 
             << ", цвет=" << assign.getColor() << endl;
        
        cout << "\n--- Множественное наследование (SmartOutlet + ISensor) ---" << endl;
        SmartOutlet* outlet = dynamic_cast<SmartOutlet*>(devices[2]);
        if (outlet != nullptr) {
            cout << "SmartOutlet напряжение: " << outlet->getCurrentVoltage() << "В" << endl;
            
            // Приведение к интерфейсу ISensor
            ISensor* sensor = outlet;
            cout << "ISensor напряжение: " << sensor->getCurrentVoltage() << "В" << endl;
        }
        
        cout << "\n--- Выкключение устройств ---" << endl;
        for (int i = 0; i < 3; ++i) {
            devices[i]->turnOff();
            cout << "✓ " << devices[i]->getName() << " выключено" << endl;
        }
        
        cout << "\n--- Финальная статистика ---" << endl;
        cout << "Общая потребленная энергия: " << SmartDevice::getTotalEnergyConsumed() << " кВт·ч" << endl;
        
        // Освобождение памяти
        for (int i = 0; i < 3; ++i) {
            delete devices[i];
        }
        delete[] devices;
        
    } catch (const std::bad_alloc& e) {
        cerr << "Ошибка выделения памяти: " << e.what() << endl;
    } catch (const std::exception& e) {
        cerr << "Исключение: " << e.what() << endl;
    }
}