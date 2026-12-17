cmake_minimum_required(VERSION 3.20...3.31)
project(LabMultiStack LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(MultiStack INTERFACE)
target_include_directories(MultiStack INTERFACE include)

add_executable(MultiStackApp app/main.cpp)
target_link_libraries(MultiStackApp PRIVATE MultiStack)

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

    add_executable(MultiStackTests tests/test_multi_stack.cpp)
    target_link_libraries(MultiStackTests PRIVATE MultiStack GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(MultiStackTests)
endif()
