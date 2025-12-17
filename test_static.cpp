/**
 * @file test_static.cpp
 * @brief Тестовая программа для статической библиотеки liblab3.a
 */

#include <iostream>
#include "client.cpp" // Подключаем общий клиентский код

int main() {
    std::cout << "=== Тестирование СТАТИЧЕСКОЙ библиотеки ===" << std::endl;
    runClientTests();
    std::cout << "\n=== Тестирование СТАТИЧЕСКОЙ библиотеки завершено ===" << std::endl;
    return 0;
}