/**
 * ACSL 2022-2023 - Contest 1 - Next Base - Senior Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

/*
 * Complete the 'find_mode_count' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER num
 *  2. INTEGER base
 *  3. STRING start
 */
int find_mode_count(int num, int base, const std::string& start) {
    std::vector<int> counts(base, 0);
    long long start_value = std::stoll(start, nullptr, base);

    for (int i = 0; i < num; ++i) {
        long long number = start_value + i;
        while (number > 0) {
            ++counts[static_cast<std::size_t>(number % base)];
            number /= base;
        }
    }

    return *std::max_element(counts.begin(), counts.end());
}

int main() {
    struct TestCase {
        int num;
        int base;
        std::string start;
        int expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {15, 8, "2", 9},
        {25, 2, "1111011", 105},
        {20, 12, "9AB", 14},
        {10, 16, "ABCDEF", 10},
        {1000, 2, "1", 4938},
        {50, 4, "12", 42},
        {75, 9, "384", 88},
        {500, 14, "9CBA", 336},
        {700, 11, "AAA0", 940},
        {25, 2, "110000111010", 165},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        int result = find_mode_count(tc.num, tc.base, tc.start);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}