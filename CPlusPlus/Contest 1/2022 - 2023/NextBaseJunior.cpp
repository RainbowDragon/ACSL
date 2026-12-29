/**
 * ACSL 2022-2023 - Contest 1 - Next Base - Junior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <string>

/*
 * Complete the 'find_digit_sum' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER num
 *  2. INTEGER base
 *  3. INTEGER start
 */
int find_digit_sum(int num, int base, long long start) {
    long long start_value = std::stoll(std::to_string(start), nullptr, base);
    int result = 0;

    for (int i = 0; i < num; ++i) {
        long long number = start_value + i;
        while (number > 0) {
            result += static_cast<int>(number % base);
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
        {15, 8, 2LL, 65},
        {20, 3, 12LL, 64},
        {25, 5, 324LL, 189},
        {13, 9, 1652LL, 212},
        {45, 2, 1111011LL, 170},
        {1000, 8, 10LL, 10948},
        {50, 4, 13LL, 225},
        {75, 9, 384LL, 876},
        {100, 6, 555LL, 675},
        {25, 2, 1100001110LL, 121},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        int result = find_digit_sum(tc.num, tc.base, tc.start);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}