/**
 * ACSL 2019-2020 - Contest 3 - Veitch - Senior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <string>

static constexpr std::array<const char*, 80> kBinaryExpressions = {{
    "*1**", "***1", "*0**", "1***", "**1*", "0***", "**0*", "***0",
    "*1*0", "*1*1", "*0*1", "*0*0", "1*0*", "1*1*", "0*1*", "0*0*",
    "11**", "*11*", "01**", "1**1", "**11", "0**1", "10**", "*01*",
    "00**", "*10*", "**01", "*00*", "1**0", "**10", "0**0", "**00",
    "11*0", "*110", "01*0", "11*1", "*111", "01*1", "10*1", "*011",
    "00*1", "10*0", "*010", "00*0", "110*", "1*01", "100*", "111*",
    "1*11", "101*", "011*", "0*11", "001*", "010*", "0*01", "000*",
    "*100", "*101", "*001", "*000", "1*00", "1*10", "0*10", "0*00",
    "1100", "1110", "0110", "0100", "1101", "1111", "0111", "0101",
    "1001", "1011", "0011", "0001", "1000", "1010", "0010", "0000",
}};

static constexpr std::array<const char*, 16> kGrid = {{
    "1100", "1110", "0110", "0100",
    "1101", "1111", "0111", "0101",
    "1001", "1011", "0011", "0001",
    "1000", "1010", "0010", "0000",
}};

bool check_match(const char* binary_expression, const char* cell) {
    for (std::size_t i = 0; i < 4; ++i) {
        if (binary_expression[i] != '*' && binary_expression[i] != cell[i]) {
            return false;
        }
    }
    return true;
}

int get_integer_from_binary_expression(const char* binary_expression) {
    int result = 0;
    for (const char* cell : kGrid) {
        result = (result << 1) | (check_match(binary_expression, cell) ? 1 : 0);
    }
    return result;
}

std::string get_boolean_expression_from_binary_expression(const char* binary_expression) {
    static constexpr char kInputs[] = "ABCD";
    std::string result;
    result.reserve(8);

    for (std::size_t i = 0; i < 4; ++i) {
        if (binary_expression[i] == '1') {
            result.push_back(kInputs[i]);
        } else if (binary_expression[i] == '0') {
            result.push_back('~');
            result.push_back(kInputs[i]);
        }
    }

    return result;
}

std::string get_boolean_expression(const std::string& veitch_diagram) {
    int number = std::stoi(veitch_diagram, nullptr, 16);
    std::string result;

    for (const char* binary_expression : kBinaryExpressions) {
        int mask = get_integer_from_binary_expression(binary_expression);
        if ((number & mask) == mask) {
            if (!result.empty()) {
                result.push_back('+');
            }
            result += get_boolean_expression_from_binary_expression(binary_expression);
            number -= mask;
        }
    }

    return result;
}

int main() {
    const std::array<std::string, 15> inputs = {
        "FF33",
        "00CC",
        "6090",
        "8810",
        "9008",
        "F0B8",
        "9699",
        "8DD8",
        "C3C3",
        "F111",
        "F620",
        "F677",
        "910A",
        "4F74",
        "2019",
    };

    const std::array<std::string, 15> expected_outputs = {
        "B+~A~B",
        "A~B",
        "BC~D+~B~CD",
        "AB~C+~A~B~CD",
        "B~C~D+A~B~C~D",
        "B~D+~A~BD+A~B~C",
        "~B~C+BCD+B~C~D",
        "A~C+ACD+~A~CD",
        "AB~D+~ABD+A~BD+~A~B~D",
        "B~D+~A~CD+~A~B~C~D",
        "B~D+BCD+~A~BCD",
        "C+~A~B~C+B~C~D",
        "~AB~C+A~C~D+~A~BC~D",
        "BD+~BCD+AC~D+~A~B~CD",
        "~A~B~C+~ABC~D+A~B~C~D",
    };

    std::size_t passed = 0;
    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = get_boolean_expression(inputs[i]);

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