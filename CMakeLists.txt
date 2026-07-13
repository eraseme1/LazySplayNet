cmake_minimum_required(VERSION 3.14)
project(splaynet LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra)

add_library(splaynet_core
    SplayTree/splay_tree.cpp
    SplayTree/utils.cpp
    Lazy/lazy_splaynet.cpp
)
target_include_directories(splaynet_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

option(BUILD_TESTS "Build gtest test suite" ON)
if(BUILD_TESTS)
    find_package(GTest REQUIRED)
    enable_testing()

    add_executable(splaynet_tests
        tests/splay_tree_test.cpp
        tests/utils_test.cpp
        tests/lazy_splaynet_test.cpp
    )
    target_link_libraries(splaynet_tests PRIVATE splaynet_core GTest::gtest GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(splaynet_tests)
endif()
