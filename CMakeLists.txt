cmake_minimum_required(VERSION 3.20)

project(ArithmeticTranslator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Основная программа
add_executable(ArithmeticTranslator
    src/main.cpp
 src/common/variableTable.h)

# Подключение GoogleTest
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.16.0.zip
)

# Для Windows
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# Включаем тестирование
enable_testing()

# Общий исполняемый файл тестов
add_executable(ArithmeticTranslatorTests
    tests/evaluator_tests.cpp
    tests/lexer_tests.cpp
    tests/parser_tests.cpp)

target_link_libraries(ArithmeticTranslatorTests
    PRIVATE
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(ArithmeticTranslatorTests)
