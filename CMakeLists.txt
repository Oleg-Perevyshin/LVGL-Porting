# CMakeList.txt
# Главный файл предсборщика CMake

# 1. Задаем минимальную версию CMake
cmake_minimum_required(VERSION 3.22)

# 2. Подключаем ESP-IDF
include($ENV{IDF_PATH}/tools/cmake/project.cmake)


# 3. Активирем сборку с минимальным набором компонентов
idf_build_set_property(MINIMAL_BUILD ON)


# 4. Задаем имя проекта
project(LVGL_Porting)
