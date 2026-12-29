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
 * The function is expected to return a CHARACTER.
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

    constexpr const char* kHexDigits = "0123456789ABCDEF";
    return std::string(1, kHexDigits[single_hex_digit]);
}

int main() {
    struct TestCase {
        std::string s;
        std::string d;
        int r;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {"A", "9", 5, "5"},
        {"ABC", "F", 4, "C"},
        {"BAD", "50", 10, "A"},
        {"FED", "ABC", 25, "F"},
        {"184", "231", 35, "5"},
        {"ABE", "CAB", 40, "5"},
        {"31415", "92653", 60, "F"},
        {"DEAF", "BED", 72, "3"},
        {"BAD", "DAD", 100, "A"},
        {"704", "1776", 244, "E"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = sum_of_last_row(tc.s, tc.d, tc.r);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}