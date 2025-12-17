/**
 * @file test_dynamic.cpp
 * @brief Тестовая программа для динамической библиотеки liblab3.so
 */

#include <iostream>
#include "client.cpp" // Подключаем общий клиентский код

int main() {
    std::cout << "=== Тестирование ДИНАМИЧЕСКОЙ библиотеки ===" << std::endl;
    runClientTests();
    std::cout << "\n=== Тестирование ДИНАМИЧЕСКОЙ библиотеки завершено ===" << std::endl;
    return 0;
}