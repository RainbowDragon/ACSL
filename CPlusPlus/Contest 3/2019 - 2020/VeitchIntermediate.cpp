/**
 * ACSL 2019-2020 - Contest 3 - Veitch - Intermediate Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>

static constexpr std::array<const char*, 16> kGrid = {{
    "1100", "1110", "0110", "0100",
    "1101", "1111", "0111", "0101",
    "1001", "1011", "0011", "0001",
    "1000", "1010", "0010", "0000",
}};

std::string convert_expression(const std::string& expression) {
    static constexpr std::array<const char*, 4> kNegated = {"~A", "~B", "~C", "~D"};
    static constexpr std::array<const char*, 4> kVars = {"A", "B", "C", "D"};

    std::string result;
    result.reserve(4);

    for (std::size_t i = 0; i < 4; ++i) {
        if (expression.find(kNegated[i]) != std::string::npos) {
            result.push_back('0');
        } else if (expression.find(kVars[i]) != std::string::npos) {
            result.push_back('1');
        } else {
            result.push_back('*');
        }
    }

    return result;
}

bool check_match(const std::string& binary_expression, const char* cell) {
    for (std::size_t i = 0; i < 4; ++i) {
        if (binary_expression[i] != '*' && binary_expression[i] != cell[i]) {
            return false;
        }
    }
    return true;
}

std::string get_veitch_diagram(const std::string& boolean_expression) {
    static constexpr char kHexDigits[] = "0123456789ABCDEF";
    std::array<int, 16> veitch_diagram{};

    std::istringstream iss(boolean_expression);
    std::string expression;
    while (std::getline(iss, expression, '+')) {
        std::string binary_expression = convert_expression(expression);
        for (std::size_t i = 0; i < kGrid.size(); ++i) {
            if (check_match(binary_expression, kGrid[i])) {
                veitch_diagram[i] = 1;
            }
        }
    }

    std::string result;
    result.reserve(4);
    for (std::size_t i = 0; i < 16; i += 4) {
        int value = 8 * veitch_diagram[i]
                  + 4 * veitch_diagram[i + 1]
                  + 2 * veitch_diagram[i + 2]
                  + veitch_diagram[i + 3];
        result.push_back(kHexDigits[value]);
    }

    return result;
}

int main() {
    const std::array<std::string, 15> inputs = {
        "AB+~AB+~A~B",
        "AB~C~D+AB~CD+~A~B~CD",
        "AB~C~D+~AB~C~D+A~B~C~D",
        "B~D+~B~D",
        "~A~BD+~A~B~D",
        "B~D+~A~BD+A~B~C",
        "~B~C+BCD+B~C~D",
        "A~C+ACD+~A~CD",
        "AB~D+~ABD+A~BD+~A~B~D",
        "B~D+~A~CD+~A~B~C~D",
        "~A~B+AB+~CD+C~D",
        "B~D+AC+~A~B+CD",
        "~ABD+~BCD+D",
        "~A~BD+~A~BD+AC+BD",
        "~ABC~D+A~B~C~D+~A~B~C",
    };

    const std::array<std::string, 15> expected_outputs = {
        "FF33",
        "8810",
        "9008",
        "F00F",
        "0033",
        "F0B8",
        "9699",
        "8DD8",
        "C3C3",
        "F111",
        "EDB7",
        "F677",
        "0FF0",
        "4F74",
        "2019",
    };

    std::size_t passed = 0;
    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = get_veitch_diagram(inputs[i]);

        if (expected_outputs[i] == actual) {
            ++passed;
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    std::cout << "Summary: " << passed << "/" << inputs.size() << " passed.\n";

    return 0;
}