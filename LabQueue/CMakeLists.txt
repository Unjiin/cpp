cmake_minimum_required(VERSION 3.20...3.31)
project(LabQueue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(Queue STATIC src/queue.cpp)
target_include_directories(Queue PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(QueueApp app/main.cpp)
target_link_libraries(QueueApp PRIVATE Queue)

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

    add_executable(QueueTests tests/test_queue.cpp)
    target_link_libraries(QueueTests PRIVATE Queue GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(QueueTests)
endif()
