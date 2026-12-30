/**
 * ACSL 2020-2021 - Contest 4 - Graphs - Junior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

/*
 * Complete the 'find_characteristic' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER choice
 *  2. STRING edges
 */
int find_characteristic(int choice, const std::string& edges) {
    std::array<std::array<bool, 10>, 10> graph{};

    std::istringstream iss(edges);
    int number = 0;
    while (iss >> number) {
        graph[static_cast<std::size_t>(number / 10)][static_cast<std::size_t>(number % 10)] = true;
    }

    if (choice == 1) {
        int cycles_1 = 0;
        int cycles_2 = 0;
        for (std::size_t i = 1; i < 10; ++i) {
            if (graph[i][i]) {
                ++cycles_1;
            }
            for (std::size_t j = i + 1; j < 10; ++j) {
                if (graph[i][j] && graph[j][i]) {
                    ++cycles_2;
                }
            }
        }
        return cycles_1 + cycles_2;
    }

    if (choice == 2) {
        int max_degree = -1;
        int best_sum = 0;
        for (std::size_t i = 1; i < 10; ++i) {
            int degree = 0;
            int edge_sum = 0;
            for (std::size_t j = 1; j < 10; ++j) {
                if (graph[i][j]) {
                    ++degree;
                    edge_sum += static_cast<int>(i * 10 + j);
                }
            }
            if (degree > max_degree) {
                max_degree = degree;
                best_sum = edge_sum;
            }
        }
        return best_sum;
    }

    if (choice == 3) {
        int paths = 0;
        for (std::size_t i = 1; i < 10; ++i) {
            for (std::size_t j = 1; j < 10; ++j) {
                if (!graph[i][j]) {
                    continue;
                }
                for (std::size_t k = 1; k < 10; ++k) {
                    if (graph[j][k]) {
                        ++paths;
                    }
                }
            }
        }
        return paths;
    }

    return 0;
}

int main() {
    const std::array<std::pair<int, std::string>, 10> inputs = {{
        {2, "12 13 23 31 34 41"},
        {1, "12 23 34 11 21 32 45 53 95 43 99 29 91"},
        {3, "12 23 34 41 31 52 45 61 14 21 33 55 13 54 32 56 36"},
        {1, "12 11 33 34 43 55 52 41 31 25 88 79 98 45 13 42 87 35 51 21 14 78"},
        {2, "12 11 33 34 43 55 52 41 31 25 88 79 98 45 13 42 87 35 51 21 14 78"},
        {1, "12 31 41 42 43 45 51 63 64 56 16"},
        {2, "12 13 22 23 24 34 42 98 71 87 17 96 67"},
        {3, "12 14 21 24 25 32 41 43 59 65 91 87 76 95"},
        {2, "11 12 14 15 23 25 31 43 45 51 52 68 79 87 89"},
        {3, "55 77 45 54"},
    }};

    const std::array<int, 10> expected_outputs = {
        25,
        5,
        49,
        10,
        50,
        0,
        42,
        24,
        52,
        6,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        const int actual = find_characteristic(inputs[i].first, inputs[i].second);

        if (expected_outputs[i] == actual) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}