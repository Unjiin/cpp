cmake_minimum_required(VERSION 3.20...3.31)
project(LabSet LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(BitField STATIC src/BitField.cpp)
target_include_directories(BitField PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(Set STATIC src/Set.cpp)
target_include_directories(Set PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(Set PUBLIC BitField)

add_executable(SieveApp app/main.cpp app/sieve.cpp)
target_link_libraries(SieveApp PRIVATE Set)
target_include_directories(SieveApp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/app)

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

    add_executable(LabSetTests
        tests/test_bitfield.cpp
        tests/test_set.cpp
        tests/test_sieve.cpp
        app/sieve.cpp)
    target_link_libraries(LabSetTests PRIVATE Set GTest::gtest_main)
    target_include_directories(LabSetTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/app)
    include(GoogleTest)
    gtest_discover_tests(LabSetTests)
endif()
