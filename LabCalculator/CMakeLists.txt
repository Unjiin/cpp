cmake_minimum_required(VERSION 3.20...3.31)
project(LabCalculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_library(Calculator STATIC
    src/Calculator.cpp
    src/Expression.cpp
    src/Lexem.cpp
    src/Parser.cpp
    src/Series.cpp)
target_include_directories(Calculator PUBLIC
    include ../LabList/include ../LabStackOnList/include)

add_executable(CalculatorApp app/main.cpp)
target_link_libraries(CalculatorApp PRIVATE Calculator)

include(CTest)
if(BUILD_TESTING)
    if(NOT TARGET GTest::gtest_main)
        find_package(GTest QUIET)
        if(NOT GTest_FOUND)
            include(FetchContent)
            set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
            set(BUILD_GMOCK OFF CACHE BOOL "")
            FetchContent_Declare(googletest
                URL https://codeload.github.com/google/googletest/zip/refs/tags/v1.17.0
                URL_HASH SHA256=40d4ec942217dcc84a9ebe2a68584ada7d4a33a8ee958755763278ea1c5e18ff)
            FetchContent_MakeAvailable(googletest)
        endif()
    endif()

    add_executable(CalculatorTests tests/test_expression.cpp
        tests/test_parser.cpp tests/test_series.cpp tests/test_menu.cpp)
    target_link_libraries(CalculatorTests PRIVATE Calculator GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(CalculatorTests)
endif()

find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND)
    add_custom_target(CalculatorLint
        COMMAND "${Python3_EXECUTABLE}" -m cpplint --recursive
            app include src tests ../LabList/include/List.h
            ../LabStackOnList/include/StackOnList.h
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        VERBATIM)
endif()
