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
 *  3. LONG_INTEGER start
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
    struct Input {
        int num;
        int base;
        long long start;
    };

    constexpr std::array<Input, 10> inputs = {{
        {15, 8, 2LL},
        {20, 3, 12LL},
        {25, 5, 324LL},
        {13, 9, 1652LL},
        {45, 2, 1111011LL},
        {1000, 8, 10LL},
        {50, 4, 13LL},
        {75, 9, 384LL},
        {100, 6, 555LL},
        {25, 2, 1100001110LL},
    }};

    constexpr std::array<int, 10> expected_outputs = {
        65,
        64,
        189,
        212,
        170,
        10948,
        225,
        876,
        675,
        121,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        int actual = find_digit_sum(inputs[i].num, inputs[i].base, inputs[i].start);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}