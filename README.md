# EmbeddedTelemetry — intentionally defective C demo project

A medium-sized, host-buildable C99 telemetry application intended for static-analysis,
unit-testing, code-coverage and build-integration demonstrations.

**Important:** this is a deliberately defective training/demo project. It is not production
software, is not safety-qualified, and must not be used to control real equipment.

## Contents

- C99 application and static library
- GCC Makefile build
- CMake build
- GoogleTest-based C++ unit tests for the C API
- Intentionally seeded defects documented in `DEFECT_CATALOG.md`

## Requirements

- GCC (or another C99-compatible host compiler)
- GNU Make (for the Makefile build)
- CMake 3.16+
- C++14 compiler for GoogleTest tests
- Internet access on the first CMake test build, because GoogleTest is fetched from GitHub

## Build with GCC / Make

```sh
make clean
make
./build/telemetry_demo
```

This builds the application and `build/libtelemetry.a`. It does not build the GoogleTest
suite, so it can be used as a simple compiler/build-system demo without external dependencies.

## Build with CMake

```sh
cmake -S . -B cmake-build -DTELEMETRY_BUILD_TESTS=ON
cmake --build cmake-build
ctest --test-dir cmake-build --output-on-failure
```

To build only the C application/library without fetching GoogleTest:

```sh
cmake -S . -B cmake-build-no-tests -DTELEMETRY_BUILD_TESTS=OFF
cmake --build cmake-build-no-tests
```

## Suggested Parasoft demo flow

1. Import the project and run static analysis on `src/`.
2. Review the seeded defects in `DEFECT_CATALOG.md`.
3. Build the application with GCC and then with CMake.
4. Configure C/C++test to build and execute the GoogleTest test binary.
5. Review unit-test results and coverage.
6. Fix selected defects and rerun analysis/tests to show the before/after delta.
7. Optionally enable sanitizers in a separate build:
   `cmake -S . -B sanitizer-build -DTELEMETRY_ENABLE_SANITIZERS=ON -DTELEMETRY_BUILD_TESTS=OFF`

## Notes on tests

Some tests are intentionally expected to fail against the defective implementation.
The supplied unit tests are designed to avoid deliberately triggering the most severe
memory-corruption paths. Static analysis should be run before experimenting with malformed
protocol buffers, null pointers, or logger writes beyond capacity. Those scenarios can cause
undefined behavior and should only be exercised in an isolated environment.
