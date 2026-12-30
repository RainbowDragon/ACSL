/**
 * ACSL 2019-2020 - Contest 1 - Number Transformation - Junior Division
 */

#include <array>
#include <cstddef>
#include <cstdlib>
#include <iostream>

long long transform_number(long long num, int pos, int delta) {
    long long place = 1;
    for (int i = 1; i < pos; ++i) {
        place *= 10;
    }

    long long prefix = num / (place * 10);
    int digit = static_cast<int>((num / place) % 10);
    int new_digit = 0;

    if (digit < 5) {
        new_digit = (digit + delta) % 10;
    } else {
        int diff = std::abs(digit - delta);
        while (diff > 9) {
            diff /= 10;
        }
        new_digit = diff;
    }

    return (prefix * 10 + new_digit) * place;
}

int main() {
    struct Input {
        long long num;
        int pos;
        int delta;
    };

    constexpr std::array<Input, 10> inputs = {{
        {124987LL, 2, 3},
        {540670LL, 3, 9},
        {7145042LL, 2, 8},
        {124987LL, 2, 523},
        {4386709LL, 1, 2},
        {4318762LL, 4, 3},
        {72431685LL, 1, 7},
        {123456789LL, 7, 8},
        {9876543210LL, 10, 25},
        {314159265358LL, 8, 428},
    }};

    constexpr std::array<long long, 10> expected_outputs = {
        124950LL,
        540300LL,
        7145020LL,
        124950LL,
        4386707LL,
        4315000LL,
        72431682LL,
        121000000LL,
        1000000000LL,
        314140000000LL,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        long long actual = transform_number(inputs[i].num, inputs[i].pos, inputs[i].delta);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}