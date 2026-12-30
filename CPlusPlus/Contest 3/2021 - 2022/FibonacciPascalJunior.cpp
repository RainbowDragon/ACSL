/**
 * ACSL 2021-2022 - Contest 3 - Fibonacci & Pascal - Junior Division
 */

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
 * Complete the 'print_numbers' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts INTEGER fib_number as parameter.
 */
std::string print_numbers(int fib_number) {
    int n = get_fibonacci_index(fib_number);
    int k = 0;
    long long current = 1;
    std::string result = "1";

    while (k + 1 < n) {
        current = (current * (n - k) * (n - k - 1)) / (static_cast<long long>(n) * (k + 1));
        --n;
        ++k;
        result.push_back(' ');
        result += std::to_string(current);
    }

    return result;
}

int main() {
    const std::array<int, 10> inputs = {
        8,
        89,
        610,
        10946,
        317811,
        2,
        55,
        1597,
        17711,
        832040,
    };

    const std::array<std::string, 10> expected_outputs = {
        "1 4 3",
        "1 9 28 35 15 1",
        "1 13 66 165 210 126 28 1",
        "1 19 153 680 1820 3003 3003 1716 495 55 1",
        "1 26 300 2024 8855 26334 54264 77520 75582 48620 19448 4368 455 14",
        "1 1",
        "1 8 21 20 5",
        "1 15 91 286 495 462 210 36 1",
        "1 20 171 816 2380 4368 5005 3432 1287 220 11",
        "1 28 351 2600 12650 42504 100947 170544 203490 167960 92378 31824 6188 560 15",
    };

    std::size_t passed = 0;
    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = print_numbers(inputs[i]);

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