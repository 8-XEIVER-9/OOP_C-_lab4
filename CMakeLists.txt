cmake_minimum_required(VERSION 3.14)

project(GeometryFiguresProject
    VERSION 1.0.0
    DESCRIPTION "Классы для работы с геометрическими фигурами"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

set(LIB_SOURCES
    ${SOURCE_DIR}/point.cpp
    ${SOURCE_DIR}/figure.cpp
    ${SOURCE_DIR}/array.cpp
    ${SOURCE_DIR}/trapezoid.cpp
    ${SOURCE_DIR}/square.cpp
    ${SOURCE_DIR}/rectangle.cpp
)

add_library(lab_02_lib ${LIB_SOURCES})

target_include_directories(lab_02_lib PUBLIC ${INCLUDE_DIR})

add_executable(lab_02_exe main.cpp)

target_link_libraries(lab_02_exe PRIVATE lab_02_lib)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(lab_02_lib PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(lab_02_exe PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(run_tests tests/test_figures.cpp) 

target_link_libraries(run_tests PRIVATE lab_02_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)