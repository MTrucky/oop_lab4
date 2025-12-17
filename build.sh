#!/bin/bash

# Директории
INCLUDE_DIR="./include"
SRC_DIR="./src"
BUILD_DIR="./build"

# Создание директории для сборки
mkdir -p $BUILD_DIR

# Компиляция объектных файлов для библиотеки
echo "=== Компиляция объектных файлов ==="
g++ -std=c++17 -I$INCLUDE_DIR -fPIC -c $SRC_DIR/SmartDevice.cpp -o $BUILD_DIR/SmartDevice.o
g++ -std=c++17 -I$INCLUDE_DIR -fPIC -c $SRC_DIR/PoweredDevice.cpp -o $BUILD_DIR/PoweredDevice.o
g++ -std=c++17 -I$INCLUDE_DIR -fPIC -c $SRC_DIR/LightBulb.cpp -o $BUILD_DIR/LightBulb.o
g++ -std=c++17 -I$INCLUDE_DIR -fPIC -c $SRC_DIR/Thermostat.cpp -o $BUILD_DIR/Thermostat.o
g++ -std=c++17 -I$INCLUDE_DIR -fPIC -c $SRC_DIR/SmartOutlet.cpp -o $BUILD_DIR/SmartOutlet.o

echo "=== Создание СТАТИЧЕСКОЙ библиотеки ==="
ar rcs $BUILD_DIR/liblab3.a $BUILD_DIR/*.o

echo "=== Создание ДИНАМИЧЕСКОЙ библиотеки ==="
g++ -shared -o $BUILD_DIR/liblab3.so $BUILD_DIR/*.o

# Компиляция тестовой программы для СТАТИЧЕСКОЙ библиотеки
echo "=== Компиляция тестовой программы (статическая библиотека) test_static ==="
g++ -std=c++17 -I$INCLUDE_DIR -c client.cpp -o $BUILD_DIR/client_static.o
g++ -std=c++17 -I$INCLUDE_DIR -c test_static.cpp -o $BUILD_DIR/test_static.o
g++ -o $BUILD_DIR/test_static $BUILD_DIR/client_static.o $BUILD_DIR/test_static.o -L$BUILD_DIR -llab3

# Компиляция тестовой программы для ДИНАМИЧЕСКОЙ библиотеки
echo "=== Компиляция тестовой программы (динамическая библиотека) test_dynamic ==="
g++ -std=c++17 -I$INCLUDE_DIR -c client.cpp -o $BUILD_DIR/client_dynamic.o
g++ -std=c++17 -I$INCLUDE_DIR -c test_dynamic.cpp -o $BUILD_DIR/test_dynamic.o
g++ -o $BUILD_DIR/test_dynamic $BUILD_DIR/client_dynamic.o $BUILD_DIR/test_dynamic.o -L$BUILD_DIR -llab3

# Установка пути к динамической библиотеке
export LD_LIBRARY_PATH=$BUILD_DIR:$LD_LIBRARY_PATH

echo ""
echo "=== Сборка завершена успешно ==="
echo "Статическая библиотека: $BUILD_DIR/liblab3.a"
echo "Динамическая библиотека: $BUILD_DIR/liblab3.so"
echo "Тестовая программа (статическая): $BUILD_DIR/test_static"
echo "Тестовая программа (динамическая): $BUILD_DIR/test_dynamic"
echo ""
echo "Запуск тестов:"
echo "  $BUILD_DIR/test_static"
echo "  $BUILD_DIR/test_dynamic"