#include <catch2/catch.hpp>

#include "q2.h"

#include <filesystem>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

namespace {

struct result {
    std::string output;
    std::vector<q2::value> stack;
};

auto calculate(std::string const& tokens) -> result {
    auto input = std::istringstream{tokens};
    auto output = std::ostringstream{};
    auto calc = q2::calculator{};
    calc.run(input, output);
    return {output.str(), calc.stack()};
}

} // namespace

TEST_CASE("numbers are pushed with their original type") {
    auto const result = calculate("10 -2 3.5\n");

    REQUIRE(result.output.empty());
    REQUIRE(result.stack == std::vector<q2::value>{10, -2, 3.5});
    REQUIRE(std::holds_alternative<int>(result.stack[0]));
    REQUIRE(std::holds_alternative<double>(result.stack[2]));
}

TEST_CASE("binary commands pop the top operand first") {
    auto const result = calculate("10 3 sub 2 mult");

    REQUIRE(result.output == "3 - 10 = -7\n2 * -7 = -14\n");
    REQUIRE(result.stack == std::vector<q2::value>{-14});
}

TEST_CASE("mixed arithmetic promotes only when required") {
    auto const result = calculate("2 1.5 add 4 mult");

    REQUIRE(result.output ==
            "1.500 + 2 = 3.500\n"
            "4 * 3.500 = 14.000\n");
    REQUIRE(result.stack == std::vector<q2::value>{14.0});
    REQUIRE(std::holds_alternative<double>(result.stack.back()));
}

TEST_CASE("division follows exact integer division rules") {
    SECTION("exact integer result remains an int") {
        auto const result = calculate("2 8 div");
        REQUIRE(result.output == "8 / 2 = 4\n");
        REQUIRE(result.stack == std::vector<q2::value>{4});
    }

    SECTION("integer division with a remainder becomes a double") {
        auto const result = calculate("2 7 div");
        REQUIRE(result.output == "7 / 2 = 3.500\n");
        REQUIRE(result.stack == std::vector<q2::value>{3.5});
    }

    SECTION("a double operand produces a double") {
        auto const result = calculate("2.0 8 div");
        REQUIRE(result.output == "8 / 2.000 = 4.000\n");
        REQUIRE(result.stack == std::vector<q2::value>{4.0});
    }
}

TEST_CASE("sqrt always produces and prints a double") {
    auto const result = calculate("9 sqrt");

    REQUIRE(result.output == "sqrt 9 = 3.000\n");
    REQUIRE(result.stack == std::vector<q2::value>{3.0});
    REQUIRE(std::holds_alternative<double>(result.stack.back()));
}

TEST_CASE("pop and reverse modify stack order without output") {
    auto const result = calculate("99 pop 1 2 3 3 reverse");

    REQUIRE(result.output.empty());
    REQUIRE(result.stack == std::vector<q2::value>{3, 2, 1});
}

TEST_CASE("repeat delays commands and executes the block n times") {
    auto const result = calculate("10 3 repeat 2 add endrepeat");

    REQUIRE(result.output ==
            "2 + 10 = 12\n"
            "2 + 12 = 14\n"
            "2 + 14 = 16\n");
    REQUIRE(result.stack == std::vector<q2::value>{16});
}

TEST_CASE("a zero-count repeat consumes its block without executing it") {
    auto const result = calculate("5 0 repeat 100 add endrepeat");

    REQUIRE(result.output.empty());
    REQUIRE(result.stack == std::vector<q2::value>{5});
}

TEST_CASE("calculator can read the provided fixture from a file") {
    auto output = std::ostringstream{};
    auto calc = q2::calculator{};
    auto const fixture = std::filesystem::path{__FILE__}.parent_path().parent_path()
                       / "test" / "basic.txt";

    calc.run_file(fixture.string(), output);

    REQUIRE(output.str() == "4 + 6 = 10\nsqrt 10 = 3.162\n");
    REQUIRE(calc.stack() == std::vector<q2::value>{3.1622776601683795});
}
