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
    struct Input {
        int s;
        int d;
        int r;
    };

    constexpr std::array<Input, 10> inputs = {{
        {2, 3, 5},
        {221, 2, 4},
        {184, 231, 35},
        {71, 5, 27},
        {1, 24, 100},
        {599, 23, 43},
        {4326, 1234, 80},
        {704, 1776, 200},
        {6283, 185, 31},
        {3141, 59, 26},
    }};

    constexpr std::array<int, 10> expected_outputs = {
        28,
        17,
        140,
        135,
        397,
        218,
        399,
        1003,
        154,
        126,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        int actual = sum_of_last_row(inputs[i].s, inputs[i].d, inputs[i].r);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}