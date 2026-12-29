/**
 * ACSL 2021-2022 - Contest 3 - Fibonacci & Pascal - Intermediate Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>

int get_fibonacci_index(int fib_number) {
    int index = 1;
    int first = 1;
    int second = 1;

    while (second < fib_number) {
        int temp = first;
        first = second;
        second += temp;
        ++index;
    }

    return index;
}

/*
 * Complete the 'find_odd_even_max' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts INTEGER fib_number as parameter.
 */
std::string find_odd_even_max(int fib_number) {
    int n = get_fibonacci_index(fib_number);
    int k = 0;

    int odd_count = 1;
    int even_count = 0;
    long long max_val = 1;
    long long current = 1;

    while (k + 1 < n) {
        current = (current * (n - k) * (n - k - 1)) / (static_cast<long long>(n) * (k + 1));
        --n;
        ++k;
        if (current % 2 == 0) {
            ++even_count;
        } else {
            ++odd_count;
        }
        max_val = std::max(max_val, current);
    }

    return std::to_string(odd_count) + " "
        + std::to_string(even_count) + " "
        + std::to_string(max_val);
}

int main() {
    struct TestCase {
        int fib_number;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {8, "2 1 4"},
        {89, "5 1 35"},
        {610, "4 4 210"},
        {10946, "8 3 3003"},
        {317811, "3 11 77520"},
        {55, "3 2 21"},
        {1597, "5 4 495"},
        {832040, "4 11 203490"},
        {9227465, "9 9 2042975"},
        {1836311903, "7 16 354817320"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = find_odd_even_max(tc.fib_number);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}