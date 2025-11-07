# Требуемая версия CMake
cmake_minimum_required(VERSION 3.14)
# Название проекта
project(FigureProject CXX)

# Устанавливаем стандарт C++20 (нужен для <concepts>)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Подключаем Google Test ---
# Используем FetchContent, чтобы скачать gtest автоматом
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# Для пользователей Windows, чтобы gtest не ругался
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# --- Наше основное приложение ---
# Исполняемый файл 'main' из 'main.cpp'
add_executable(main main.cpp)
# Говорим, где искать хэдеры (.h файлы)
target_include_directories(main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)


# --- Наше тестовое приложение ---
# Включаем CTest (система тестирования CMake)
enable_testing()

# Исполняемый файл 'run_tests' из 'tests/test_runner.cpp'
add_executable(run_tests tests/test_runner.cpp)
# Тестам тоже нужны наши хэдеры
target_include_directories(run_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Линкуем (подключаем) gtest к нашему тестовому файлу
# gtest_main сам создаст функцию main() для тестов
target_link_libraries(run_tests PRIVATE gtest_main)

# Автоматически находить тесты в 'run_tests'
include(GoogleTest)
gtest_discover_tests(run_tests)
