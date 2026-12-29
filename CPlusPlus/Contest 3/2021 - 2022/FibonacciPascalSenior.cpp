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
    struct TestCase {
        long long fib_number;
        int expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {8, 2},
        {89, 8},
        {610, 16},
        {10946, 31},
        {317811, 58},
        {55, 6},
        {1597, 21},
        {832040, 67},
        {9227465, 96},
        {1836311903, 171},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        int result = count_unique_values(tc.fib_number);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}