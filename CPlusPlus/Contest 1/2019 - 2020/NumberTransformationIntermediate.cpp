/**
 * ACSL 2019-2020 - Contest 1 - Number Transformation - Intermediate Division
 */

#include <array>
#include <cstddef>
#include <cstdlib>
#include <iostream>

/*
 * Complete the 'transform_number' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. LONG_INTEGER num
 *  2. INTEGER pos
 */
long long transform_number(long long num, int pos) {
    long long place = 1;
    for (int i = 1; i < pos; ++i) {
        place *= 10;
    }
    int pivot = static_cast<int>((num / place) % 10);

    long long result = 0;
    long long base = 1;
    int index = 1;

    while (num > 0) {
        int digit = static_cast<int>(num % 10);
        if (index > pos) {
            digit = (digit + pivot) % 10;
        } else if (index < pos) {
            digit = std::abs(digit - pivot);
        }

        result += digit * base;
        base *= 10;
        num /= 10;
        ++index;
    }

    return result;
}

int main() {
    struct Input {
        long long num;
        int pos;
    };

    constexpr std::array<Input, 10> inputs = {{
        {296351LL, 5},
        {762184LL, 3},
        {45873216LL, 7},
        {19750418LL, 6},
        {386257914LL, 5},
        {4318672LL, 4},
        {35197545LL, 1},
        {975318642LL, 9},
        {9876543210LL, 5},
        {314159265358LL, 10},
    }};

    constexpr std::array<long long, 10> expected_outputs = {
        193648LL,
        873173LL,
        95322341LL,
        86727361LL,
        831752441LL,
        2198216LL,
        80642095LL,
        924681357LL,
        3210941234LL,
        754315221114LL,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        long long actual = transform_number(inputs[i].num, inputs[i].pos);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}