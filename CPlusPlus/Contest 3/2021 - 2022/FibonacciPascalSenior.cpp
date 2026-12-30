/**
 * ACSL 2021-2022 - Contest 3 - Fibonacci & Pascal - Senior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <unordered_map>

int get_fibonacci_index(long long fib_number) {
    int index = 1;
    long long first = 1;
    long long second = 1;

    while (second < fib_number) {
        long long temp = first;
        first = second;
        second += temp;
        ++index;
    }

    return index;
}

/*
 * Complete the 'count_unique_values' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts LONG_INTEGER fib_number as parameter.
 */
int count_unique_values(long long fib_number) {
    int index = get_fibonacci_index(fib_number);
    std::unordered_map<long long, int> count_map;

    for (int k = 1; k <= index; ++k) {
        int i = 0;
        int n = k;
        long long current = 1;
        ++count_map[current];

        while (i + 1 < n) {
            current = (current * (n - i) * (n - i - 1)) / (static_cast<long long>(n) * (i + 1));
            --n;
            ++i;
            ++count_map[current];
        }
    }

    int result = 0;
    for (const auto& [val, count] : count_map) {
        if (count == 1) {
            ++result;
        }
    }

    return result;
}

int main() {
    const std::array<long long, 10> inputs = {
        8,
        89,
        610,
        10946,
        317811,
        55,
        1597,
        832040,
        9227465,
        1836311903,
    };

    const std::array<int, 10> expected_outputs = {
        2,
        8,
        16,
        31,
        58,
        6,
        21,
        67,
        96,
        171,
    };

    std::size_t passed = 0;
    for (std::size_t i = 0; i < inputs.size(); ++i) {
        int actual = count_unique_values(inputs[i]);

        if (expected_outputs[i] == actual) {
            ++passed;
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    std::cout << "Summary: " << passed << "/" << inputs.size() << " passed.\n";

    return 0;
}