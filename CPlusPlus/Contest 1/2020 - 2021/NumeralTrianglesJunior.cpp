/**
 * ACSL 2020-2021 - Contest 1 - Numeral Triangles - Junior Division
 */

#include <array>
#include <cstddef>
#include <iostream>

int transform_to_single_digit(int number) {
    return (number - 1) % 9 + 1;
}

/*
 * Complete the 'sum_of_last_row' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER s
 *  2. INTEGER d
 *  3. INTEGER r
 */
int sum_of_last_row(int s, int d, int r) {
    long long numbers_to_skip = 1LL * r * (r - 1) / 2;
    int start = transform_to_single_digit(s);
    int step = transform_to_single_digit(d);
    int current = transform_to_single_digit(
        static_cast<int>(start + (numbers_to_skip % 9) * step)
    );

    int sum = 0;
    for (int i = 0; i < r; ++i) {
        sum += current;
        current = transform_to_single_digit(current + step);
    }
    return sum;
}

int main() {
    struct TestCase {
        int s, d, r, expected;
    };

    constexpr std::array<TestCase, 10> test_cases = {{
        {2, 3, 5, 28},
        {221, 2, 4, 17},
        {184, 231, 35, 140},
        {71, 5, 27, 135},
        {1, 24, 100, 397},
        {599, 23, 43, 218},
        {4326, 1234, 80, 399},
        {704, 1776, 200, 1003},
        {6283, 185, 31, 154},
        {3141, 59, 26, 126},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        int result = sum_of_last_row(tc.s, tc.d, tc.r);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}