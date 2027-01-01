# Host tests: hardware-independent code compiled and run on the development computer, without ESP-IDF.
#
#   cmake -S tests/host -B build/host -G Ninja
#   cmake --build build/host
#   ctest --test-dir build/host --output-on-failure
cmake_minimum_required(VERSION 3.24)
project(selective_pet_access_host_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

option(HOST_TESTS_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" ON)
if(HOST_TESTS_SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
    URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
)
set(INSTALL_GTEST OFF)
FetchContent_MakeAvailable(googletest)

set(FIRMWARE_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../..)

add_library(beacon_core STATIC ${FIRMWARE_ROOT}/components/bluetooth/beacon_core/EddystoneParser.cpp)
target_include_directories(beacon_core PUBLIC ${FIRMWARE_ROOT}/components/bluetooth/beacon_core/include)
target_compile_options(beacon_core PRIVATE -Wall -Wextra -fno-exceptions -fno-rtti)

enable_testing()
include(GoogleTest)

add_executable(eddystone_parser_test EddystoneParserTest.cpp)
target_link_libraries(eddystone_parser_test PRIVATE beacon_core GTest::gtest_main)
target_compile_options(eddystone_parser_test PRIVATE -Wall -Wextra)
gtest_discover_tests(eddystone_parser_test)
