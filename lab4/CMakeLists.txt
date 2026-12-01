cmake_minimum_required(VERSION 3.14)
project(ppois_lab4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(LAB4_ENABLE_COVERAGE "Собирать проект с инструментацией покрытия (gcov)" OFF)

# Флаги покрытия подключаются только к нашим целям, но не к GoogleTest.
add_library(lab4_coverage INTERFACE)
if(LAB4_ENABLE_COVERAGE)
    target_compile_options(lab4_coverage INTERFACE --coverage -O0 -g)
    target_link_options(lab4_coverage INTERFACE --coverage)
endif()

# Обобщённые алгоритмы и контейнер: только заголовки (шаблоны).
add_library(lab4_generic INTERFACE)
target_include_directories(lab4_generic INTERFACE include)
target_compile_features(lab4_generic INTERFACE cxx_std_17)
target_link_libraries(lab4_generic INTERFACE lab4_coverage)

# Консольный интерфейс.
add_library(lab4_cli STATIC cli/Menu.cpp cli/SortingMenu.cpp cli/GraphMenu.cpp)
target_include_directories(lab4_cli PUBLIC cli)
target_compile_options(lab4_cli PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(lab4_cli PUBLIC lab4_generic)

add_executable(lab4_app cli/main.cpp)
target_link_libraries(lab4_app PRIVATE lab4_cli)

# Модульные тесты (GoogleTest скачивается при конфигурации).
enable_testing()
include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(lab4_tests
    tests/SortingTests.cpp
    tests/StudentTests.cpp
    tests/GraphTests.cpp
    tests/GraphIteratorTests.cpp
    tests/CliTests.cpp)
target_compile_options(lab4_tests PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(lab4_tests PRIVATE lab4_cli GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab4_tests)
