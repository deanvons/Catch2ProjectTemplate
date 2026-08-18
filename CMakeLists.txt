cmake_minimum_required(VERSION 3.14)
project(Catch2Project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# =====================================================================
# Step 1: Get the Catch2 library's source code onto disk.
#
# Catch2 is not a header you can just #include out of nowhere - the code
# has to physically exist somewhere on your machine before the compiler
# can find it. FetchContent is CMake's tool for that: at configure time
# (when you run `cmake -S . -B build`) it git-clones the requested tag
# into build/_deps/catch2-src, so you never have to manually download,
# install, or vendor the library yourself.
#
# This only happens once - after the first configure, CMake sees the
# clone already exists in build/_deps and skips re-downloading it.
# =====================================================================
include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.6.0
)

# This actually runs the clone and then runs Catch2's own CMakeLists.txt
# (add_subdirectory under the hood), which defines two build targets we
# can now link against: Catch2::Catch2 and Catch2::Catch2WithMain.
FetchContent_MakeAvailable(Catch2)

# =====================================================================
# Step 2: The code under test - an ordinary CMake library, nothing
# Catch2-specific about it.
# =====================================================================
add_library(calculator src/Calculator.cpp)
target_include_directories(calculator PUBLIC src)

# =====================================================================
# Step 3: The test executable.
#
# target_link_libraries is the part that actually "brings in" Catch2 for
# our test file: it adds Catch2's include folder to the compiler's search
# path and links its compiled .a/.lib into our tests.exe.
#
# We use Catch2::Catch2WithMain (not plain Catch2::Catch2) because it
# additionally provides an already-written main() that runs all your
# TEST_CASEs - so tests/test_calculator.cpp doesn't need its own main().
# =====================================================================
add_executable(tests tests/test_calculator.cpp)
target_link_libraries(tests PRIVATE calculator Catch2::Catch2WithMain)

# =====================================================================
# Step 4 (optional): Let `ctest` see each TEST_CASE as its own test.
#
# Without this, CTest only knows about one big test named "tests" (the
# whole executable). catch_discover_tests asks tests.exe to list its
# TEST_CASEs at configure time and registers each one with CTest
# individually, so `ctest` output shows them by name.
#
# catch_discover_tests is defined in a .cmake file that ships inside the
# Catch2 source we just fetched, under its extras/ folder - so we have to
# add that folder to CMAKE_MODULE_PATH before we can include(Catch).
# =====================================================================
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(CTest)
include(Catch)
catch_discover_tests(tests)
