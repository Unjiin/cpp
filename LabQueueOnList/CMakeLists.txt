cmake_minimum_required(VERSION 3.20...3.31)
project(LabQueueOnList LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(QueueOnList INTERFACE)
target_include_directories(QueueOnList INTERFACE include ../LabList/include)

add_executable(QueueOnListApp app/main.cpp)
target_link_libraries(QueueOnListApp PRIVATE QueueOnList)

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

    add_executable(QueueOnListTests tests/test_queue_on_list.cpp)
    target_link_libraries(QueueOnListTests PRIVATE QueueOnList GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(QueueOnListTests)
endif()
