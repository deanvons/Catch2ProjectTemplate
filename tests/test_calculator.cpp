#include <catch2/catch_test_macros.hpp>
#include "Calculator.h"

TEST_CASE("Adding two positive numbers", "[calculator]") {
    Calculator calc;
    REQUIRE(calc.add(2, 3) == 5);
}

TEST_CASE("Adding a negative number", "[calculator]") {
    Calculator calc;
    REQUIRE(calc.add(5, -2) == 3);
}

TEST_CASE("Adding zero does not change the value", "[calculator]") {
    Calculator calc;
    REQUIRE(calc.add(7, 0) == 7);
}
