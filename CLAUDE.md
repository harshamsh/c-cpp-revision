# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Repository Purpose

A C++17 learning/revision project focused on embedded and safety-critical systems concepts. Exercises are numbered directories (`NNN-exercise-name`), each self-contained with its own implementation headers, a manual driver (`main.cpp`), tests, and a bundled Catch2 header.

## Build Commands

There is no build system (no CMake, no Makefile). Each exercise is compiled directly with `g++`.

**Build and run the main driver:**
```sh
g++ 001-circular-buffer/main.cpp -std=c++17 -O2 -Wall -Wextra -o 001-circular-buffer/app && ./001-circular-buffer/app
```

**Build and run tests:**
```sh
g++ 001-circular-buffer/test_buffer.cpp -std=c++17 -o 001-circular-buffer/test && ./001-circular-buffer/test
```

**Run a single test case by name:**
```sh
./001-circular-buffer/test "FIFO order"
```

## Exercise Structure

Each numbered exercise directory contains:
- One or more `.hpp` files with the implementation (header-only)
- `main.cpp` — manual driver for interactive exploration
- `test_*.cpp` — Catch2 test suite
- `catch.hpp` — Catch2 v2.13.10 single-header (bundled per exercise, do not replace with Catch2 v3)

The `vcpkg/` directory is present but empty; it is reserved for future dependency management.

## C++ Conventions

- **Standard:** C++17 (`-std=c++17`)
- **No exceptions in production paths** — use `std::optional<T>` for fallible returns instead of `throw`. The codebase explicitly follows MISRA C++ guidance where exceptions are banned.
- **No `using namespace std;` in headers** — always qualify with `std::`.
- **Index and size types:** use `std::size_t`, not `int`, for array indices and sizes.
- **Prefer stack/value semantics** — data members are direct values (e.g., `std::array<T, N>`), not heap-allocated pointers, to avoid ownership ambiguity in safety-critical contexts.
- **Template classes are header-only** by necessity; keep implementations in `.hpp` files.

## Testing

Tests use Catch2 v2 (`CATCH_CONFIG_MAIN` + `#include "catch.hpp"`). Test files define `CATCH_CONFIG_MAIN` once at the top, which generates `main()` automatically — do not add a manual `main()`.

Incomplete test cases marked `// YOUR TURN` are intentional learning exercises; do not auto-complete them unless asked.
