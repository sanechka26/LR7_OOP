cmake_minimum_required(VERSION 3.14)
project(lr7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${CMAKE_SOURCE_DIR}/include)

file(GLOB_RECURSE CORE_SOURCES
    ${CMAKE_SOURCE_DIR}/src/*.cpp
)
list(REMOVE_ITEM CORE_SOURCES "${CMAKE_SOURCE_DIR}/src/main.cpp")

add_library(lr7_core STATIC ${CORE_SOURCES})
target_include_directories(lr7_core PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_executable(lr7 ${CMAKE_SOURCE_DIR}/src/main.cpp)
target_link_libraries(lr7 lr7_core)

find_package(GTest REQUIRED)

file(GLOB_RECURSE TEST_SOURCES ${CMAKE_SOURCE_DIR}/tests/*.cpp)
add_executable(lr7_tests ${TEST_SOURCES})
target_link_libraries(lr7_tests lr7_core GTest::gtest GTest::gtest_main)
target_include_directories(lr7_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)

enable_testing()
add_test(NAME lr7_tests COMMAND lr7_tests)