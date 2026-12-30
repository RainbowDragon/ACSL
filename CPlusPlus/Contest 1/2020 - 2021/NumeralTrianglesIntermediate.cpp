/**
 * ACSL 2020-2021 - Contest 1 - Numeral Triangles - Intermediate Division
 */

#include <array>
#include <cstddef>
#include <iostream>

int oct_to_decimal(int oct_number) {
    int number = 0;
    int base = 1;

    while (oct_number > 0) {
        int digit = oct_number % 10;
        number += digit * base;
        base *= 8;
        oct_number /= 10;
    }
    return number;
}

int sum_of_oct_digit(long long number) {
    int sum = 0;

    while (number > 0) {
        sum += static_cast<int>(number % 8);
        number /= 8;
    }
    return sum;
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
    long long start = oct_to_decimal(s);
    long long delta = oct_to_decimal(d);
    long long current = start + delta * numbers_to_skip;

    int sum = 0;
    for (int i = 0; i < r; ++i) {
        sum += sum_of_oct_digit(current);
        current += delta;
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
        {1, 4, 20},
        {10, 10, 10},
        {3245, 5, 11},
        {4567, 7, 65},
        {3141, 5, 26},
        {765, 43, 21},
        {704, 1776, 20},
        {77, 7, 100},
    }};

    constexpr std::array<int, 10> expected_outputs = {
        36,
        38,
        230,
        99,
        178,
        1038,
        429,
        329,
        374,
        1547,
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