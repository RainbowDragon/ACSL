/**
 * ACSL 2020-2021 - Contest 4 - Graphs - Intermediate Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>

/*
 * Complete the 'sum_paths_of_length2' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING edges as parameter.
 */
int sum_paths_of_length2(const std::string& edges) {
    std::array<std::array<bool, 10>, 10> graph{};

    std::istringstream iss(edges);
    int number = 0;
    while (iss >> number) {
        graph[static_cast<std::size_t>(number / 10)][static_cast<std::size_t>(number % 10)] = true;
    }

    int result = 0;
    for (std::size_t i = 1; i < 10; ++i) {
        for (std::size_t j = 1; j < 10; ++j) {
            if (i == j || !graph[i][j]) {
                continue;
            }
            for (std::size_t k = 1; k < 10; ++k) {
                if (k != i && k != j && graph[j][k]) {
                    result += static_cast<int>(i * 100 + j * 10 + k);
                }
            }
        }
    }

    return result;
}

int main() {
    const std::array<std::string, 10> inputs = {
        "12 23 34 41 31",
        "12 23 34 41 13 32",
        "76 75 12 13 23 31 34 41 56",
        "34 45 56 63 64 61 13",
        "12 21 13 15 53 33",
        "12 31 41 42 43 45 51 63 64 56 16",
        "12 13 22 23 24 34 42 98 71 87 17 96 67",
        "12 14 21 24 25 32 41 43 59 65 91 87 76 95",
        "11 12 14 15 23 25 31 43 45 51 52 68 79 87 89",
        "55 77 45 54",
    };

    const std::array<int, 10> expected_outputs = {
        1653,
        1789,
        2956,
        4515,
        581,
        8478,
        6301,
        7880,
        7249,
        0,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        const int actual = sum_paths_of_length2(inputs[i]);

        if (expected_outputs[i] == actual) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}