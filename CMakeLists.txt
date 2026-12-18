cmake_minimum_required(VERSION 3.16)
project(EmbeddedTelemetry VERSION 1.0.0 LANGUAGES C CXX)

option(TELEMETRY_BUILD_TESTS "Build GoogleTest unit tests" ON)
option(TELEMETRY_ENABLE_SANITIZERS "Enable address/undefined sanitizers (GCC/Clang)" OFF)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_VERBOSE_MAKEFILE ON)

if(CPPTEST_COVERAGE)
  include(cpptest-coverage.cmake)
endif()

add_library(telemetry STATIC
    src/sensor_manager.c
    src/data_processing.c
    src/protocol_parser.c
    src/configuration.c
    src/data_logger.c
    src/device_state.c
    src/checksum.c
    src/diagnostics.c
)
target_include_directories(telemetry PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(telemetry PRIVATE
    $<$<C_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic>
)

add_executable(telemetry_demo src/main.c)
target_link_libraries(telemetry_demo PRIVATE telemetry)

if(TELEMETRY_ENABLE_SANITIZERS AND CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(telemetry PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(telemetry_demo PRIVATE -fsanitize=address,undefined)
endif()

if(TELEMETRY_BUILD_TESTS)
    include(CTest)
    enable_testing()
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(telemetry_tests
        tests/test_sensor_manager.cpp
        tests/test_data_processing.cpp
        tests/test_protocol_parser.cpp
        tests/test_configuration.cpp
        tests/test_data_logger.cpp
        tests/test_device_state.cpp
        tests/test_checksum.cpp
    )
    target_link_libraries(telemetry_tests PRIVATE telemetry GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(telemetry_tests)
endif()
