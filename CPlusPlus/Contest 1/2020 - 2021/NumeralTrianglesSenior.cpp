/**
 * ACSL 2020-2021 - Contest 1 - Numeral Triangles - Senior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <string>

/*
 * Complete the 'sum_of_last_row' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING s
 *  2. STRING d
 *  3. INTEGER r
 */
std::string sum_of_last_row(const std::string& s, const std::string& d, int r) {
    long long start = std::stoll(s, nullptr, 16) % 15;
    long long delta = std::stoll(d, nullptr, 16) % 15;
    long long skipped = (1LL * r * (r - 1) / 2) % 15;

    long long first_in_row = (start + delta * skipped) % 15;
    int total = static_cast<int>((r % 15 * first_in_row + delta * skipped) % 15);
    int single_hex_digit = (total == 0) ? 15 : total;

    constexpr const char* hex_digits = "0123456789ABCDEF";
    return std::string(1, hex_digits[single_hex_digit]);
}

int main() {
    struct Input {
        std::string s;
        std::string d;
        int r;
    };

    const std::array<Input, 10> inputs = {{
        {"A", "9", 5},
        {"ABC", "F", 4},
        {"BAD", "50", 10},
        {"FED", "ABC", 25},
        {"184", "231", 35},
        {"ABE", "CAB", 40},
        {"31415", "92653", 60},
        {"DEAF", "BED", 72},
        {"BAD", "DAD", 100},
        {"704", "1776", 244},
    }};

    const std::array<std::string, 10> expected_outputs = {
        "5",
        "C",
        "A",
        "F",
        "5",
        "5",
        "F",
        "3",
        "A",
        "E",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = sum_of_last_row(inputs[i].s, inputs[i].d, inputs[i].r);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}