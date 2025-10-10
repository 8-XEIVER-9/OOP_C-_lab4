cmake_minimum_required(VERSION 3.14)

# --- Настройка Проекта ---
project(BinaryClassProject
    VERSION 1.0.0
    DESCRIPTION "Класс для работы с бинарными числами"
    LANGUAGES CXX
)

# Настройка стандарта C++11
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Директории ---
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

# --- Создание Библиотеки (lab_02_lib) ---
add_library(lab_02_lib ${SOURCE_DIR}/binary.cpp)

# Добавляем директорию с заголовочными файлами, чтобы другие модули могли использовать класс Binary
target_include_directories(lab_02_lib PUBLIC ${INCLUDE_DIR})

# --- Создание Исполняемого Файла (lab_02_exe) ---
add_executable(lab_02_exe main.cpp)

# Связывание библиотеки с исполняемым файлом
target_link_libraries(lab_02_exe PRIVATE lab_02_lib)

# --- Настройка Компилятора ---
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(lab_02_lib PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(lab_02_exe PRIVATE -Wall -Wextra -Wpedantic)
endif()

# --- Интеграция Google Test ---
enable_testing()

# Современный способ подключения GTest (скачивание при необходимости)
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

# Создание исполняемого файла для тестов
add_executable(run_tests tests/test_binary.cpp)

# Связывание тестов с вашей библиотекой и GTest
target_link_libraries(run_tests PRIVATE lab_02_lib GTest::gtest_main)

# Автоматический поиск и добавление тестов в CTest
include(GoogleTest)
gtest_discover_tests(run_tests)