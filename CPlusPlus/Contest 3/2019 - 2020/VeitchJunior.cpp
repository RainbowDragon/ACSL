/**
 * ACSL 2019-2020 - Contest 3 - Veitch - Junior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <string>

struct Pattern {
    int mask;
    const char* expression;
};

static constexpr std::array<Pattern, 26> kPatterns = {{
    {240, "B"}, {15, "~B"}, {204, "A"}, {102, "C"}, {51, "~A"}, {153, "~C"},
    {192, "AB"}, {96, "BC"}, {48, "~AB"}, {12, "A~B"}, {6, "~BC"}, {3, "~A~B"},
    {136, "A~C"}, {68, "AC"}, {34, "~AC"}, {17, "~A~C"}, {144, "B~C"}, {9, "~B~C"},
    {128, "AB~C"}, {64, "ABC"}, {32, "~ABC"}, {16, "~AB~C"},
    {8, "A~B~C"}, {4, "A~BC"}, {2, "~A~BC"}, {1, "~A~B~C"},
}};

std::string get_boolean_expression(const std::string& veitch_diagram) {
    int number = std::stoi(veitch_diagram, nullptr, 16);
    std::string result;

    for (const auto& pattern : kPatterns) {
        if ((number & pattern.mask) == pattern.mask) {
            if (!result.empty()) {
                result.push_back('+');
            }
            result += pattern.expression;
            number -= pattern.mask;
        }
    }

    return result;
}

int main() {
    struct TestCase {
        std::string diagram;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {"33", "~A"},
        {"3C", "~AB+A~B"},
        {"94", "B~C+A~BC"},
        {"77", "C+~A~C"},
        {"95", "~A~C+AB~C+A~BC"},
        {"F0", "B"},
        {"1D", "A~B+~A~C"},
        {"9D", "~C+A~BC"},
        {"E9", "AB+~B~C+~ABC"},
        {"E7", "C+AB~C+~A~B~C"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = get_boolean_expression(tc.diagram);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}