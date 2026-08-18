# Catch2Project

A minimal example of pulling the [Catch2](https://github.com/catchorg/Catch2)
C++ testing library into a project and running it - no test framework
experience assumed.

## Layout

```
Catch2Project/
├── CMakeLists.txt         # brings in Catch2 + builds everything (see comments in it)
├── src/
│   ├── Calculator.h
│   └── Calculator.cpp     # ordinary code, nothing test-related
└── tests/
    └── test_calculator.cpp  # uses Catch2's macros
```

## What "bring in a library" actually means here

There are three ingredients, and [CMakeLists.txt](CMakeLists.txt) is heavily
commented to show exactly where each one happens:

1. **Get the source code onto disk.** Catch2 has to physically exist
   somewhere before the compiler can use it. We use CMake's
   `FetchContent` to git-clone it into `build/_deps/` automatically the
   first time you configure - no manual download, no installer, nothing
   to commit into this repo.
2. **Point the compiler at it.** `target_link_libraries(tests ... Catch2::Catch2WithMain)`
   adds Catch2's headers to the include path and links its compiled code
   into `tests.exe`.
3. **Get a `main()`.** Catch2 ships a ready-made `main()` that discovers
   and runs every `TEST_CASE` in the binary. Linking against
   `Catch2::Catch2WithMain` (instead of plain `Catch2::Catch2`) gives you
   that for free, so `test_calculator.cpp` never writes its own `main`.

That's the whole integration. Everything else in the CMakeLists
(`catch_discover_tests`) is optional convenience for making `ctest` list
tests individually instead of as one lump.

## Build & run

```
cmake -S . -B build
cmake --build build
```

The first `cmake -S . -B build` is the slow one - it clones and compiles
Catch2 itself. Every run after that is fast because it's cached.

Then run the tests. Two ways:

```
build/tests            # run Catch2's binary directly (Linux/macOS: ./build/tests)
ctest --test-dir build --output-on-failure   # run via CTest, one line per TEST_CASE
```

Running `build/tests` directly gives you Catch2's own reporter, plus its
CLI:

```
build/tests --list-tests        # see every TEST_CASE without running them
build/tests "[calculator]"      # run only tests tagged [calculator]
build/tests -s                  # print successful assertions too, not just failures
```

## What's in test_calculator.cpp

```cpp
#include <catch2/catch_test_macros.hpp>   // pulls in TEST_CASE / REQUIRE
#include "Calculator.h"

TEST_CASE("Adding two positive numbers", "[calculator]") {
    Calculator calc;
    REQUIRE(calc.add(2, 3) == 5);
}
```

- `TEST_CASE("name", "[tag]")` registers a test with Catch2. No manual
  registration list, no `main()` calling it - `TEST_CASE` is a macro that
  self-registers the block with Catch2's global test registry when the
  program starts.
- `REQUIRE(...)` is an assertion. If the expression inside is false, this
  test is marked failed and Catch2 prints exactly which expression and
  values caused it.
- The `[calculator]` string is just a tag for filtering (see
  `build/tests "[calculator]"` above) - not required.
