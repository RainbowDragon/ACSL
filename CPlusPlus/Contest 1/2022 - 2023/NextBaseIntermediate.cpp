/**
 * ACSL 2022-2023 - Contest 1 - Next Base - Intermediate Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <string>

/*
 * Complete the 'count_largest_digit' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER num
 *  2. INTEGER base
 *  3. INTEGER start
 */
int count_largest_digit(int num, int base, long long start) {
    long long start_value = std::stoll(std::to_string(start), nullptr, base);
    int largest_digit = base - 1;
    int result = 0;

    for (int i = 0; i < num; ++i) {
        long long number = start_value + i;
        while (number > 0) {
            if (number % base == largest_digit) {
                ++result;
            }
            number /= base;
        }
    }

    return result;
}

int main() {
    struct TestCase {
        int num;
        int base;
        long long start;
        int expected;
    };

    constexpr std::array<TestCase, 10> test_cases = {{
        {15, 8, 2LL, 2},
        {20, 3, 12LL, 21},
        {25, 5, 324LL, 24},
        {13, 9, 1652LL, 1},
        {45, 2, 1111011LL, 170},
        {1000, 8, 10LL, 357},
        {50, 4, 13LL, 34},
        {75, 9, 384LL, 13},
        {100, 6, 555LL, 31},
        {25, 2, 1100001110LL, 121},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        int result = count_largest_digit(tc.num, tc.base, tc.start);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}