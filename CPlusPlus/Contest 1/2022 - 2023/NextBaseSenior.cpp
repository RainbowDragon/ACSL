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
    struct Input {
        int num;
        int base;
        std::string start;
    };

    const std::array<Input, 10> inputs = {{
        {15, 8, "2"},
        {25, 2, "1111011"},
        {20, 12, "9AB"},
        {10, 16, "ABCDEF"},
        {1000, 2, "1"},
        {50, 4, "12"},
        {75, 9, "384"},
        {500, 14, "9CBA"},
        {700, 11, "AAA0"},
        {25, 2, "110000111010"},
    }};

    constexpr std::array<int, 10> expected_outputs = {
        9,
        105,
        14,
        10,
        4938,
        42,
        88,
        336,
        940,
        165,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        int actual = find_mode_count(inputs[i].num, inputs[i].base, inputs[i].start);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}