# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What This Repo Is

A C++ learning/revision project organized as numbered exercises (e.g., `001-circular-buffer`). Each exercise is self-contained with a header implementation, a manual demo (`main.cpp`), and a Catch2 test file.

## Build and Run Commands

All compilation uses direct `g++` — there is no CMake or Makefile.

**Build and run a demo:**
```bash
g++ 001-circular-buffer/main.cpp -std=c++17 -O2 -Wall -Wextra -o 001-circular-buffer/app.exe && ./001-circular-buffer/app.exe
```

**Build and run tests (Catch2 v2 single-header):**
```bash
g++ 001-circular-buffer/test_buffer.cpp -std=c++17 -O2 -Wall -Wextra -o 001-circular-buffer/test.exe && ./001-circular-buffer/test.exe
```

Run a single test case by name:
```bash
./001-circular-buffer/test.exe "FIFO order"
```

## Code Conventions

- C++17 (`-std=c++17`) throughout.
- `std::optional<T>` for return values that may be absent — no exceptions for embedded-safe code.
- Template parameters use `std::size_t` for sizes and indices, never `int`.
- `using namespace std;` is avoided, especially in headers.
- `std::array` (stack-allocated) is preferred over heap containers for fixed-size buffers.

## Testing

Tests use **Catch2 v2** via the bundled single-header `catch.hpp`. Each exercise's test file defines `CATCH_CONFIG_MAIN` so no separate test runner is needed. New test files must `#define CATCH_CONFIG_MAIN` and `#include "catch.hpp"` before any other includes.

## Structure Pattern

Each exercise folder contains:
- `<name>.hpp` — the implementation (header-only)
- `main.cpp` — manual demo / exploratory driver
- `test_<name>.cpp` — Catch2 unit tests
- `catch.hpp` — Catch2 v2 single-header copy

The `vcpkg/` directory at the repo root is reserved for future dependency management but is currently empty.
