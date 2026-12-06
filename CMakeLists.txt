cmake_minimum_required(VERSION 3.16)

project(ArithmeticTranslator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(translator_of_arithmetic_operations
    src/main.cpp
    src/lexer/lexer.h
    src/parser/parser.h
    src/evaluator/evaluator.h
)

target_include_directories(translator_of_arithmetic_operations PRIVATE
    src
)
