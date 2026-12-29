/**
 * ACSL 2020-2021 - Contest 4 - Graphs - Senior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>

long long dfs(
    const std::array<std::array<bool, 10>, 10>& graph,
    std::array<bool, 10>& visited,
    std::size_t node,
    int depth,
    int target_length,
    long long current_val
) {
    if (depth == target_length) {
        return current_val;
    }

    long long sum = 0;
    for (std::size_t next = 1; next < 10; ++next) {
        if (graph[node][next] && !visited[next]) {
            visited[next] = true;
            sum += dfs(
                graph,
                visited,
                next,
                depth + 1,
                target_length,
                current_val * 10 + static_cast<long long>(next)
            );
            visited[next] = false;
        }
    }
    return sum;
}

/*
 * Complete the 'sum_paths_of_length_n' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER length
 *  2. STRING edges
 */
long long sum_paths_of_length_n(int length, const std::string& edges) {
    std::array<std::array<bool, 10>, 10> graph{};

    std::istringstream iss(edges);
    int number = 0;
    while (iss >> number) {
        graph[static_cast<std::size_t>(number / 10)][static_cast<std::size_t>(number % 10)] = true;
    }

    std::array<bool, 10> visited{};
    long long total = 0;
    for (std::size_t start = 1; start < 10; ++start) {
        visited[start] = true;
        total += dfs(graph, visited, start, 0, length, static_cast<long long>(start));
        visited[start] = false;
    }

    return total;
}

int main() {
    struct TestCase {
        int length;
        std::string edges;
        long long expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {2, "12 23 34 41 31", 1653},
        {3, "12 23 34 41 13 32", 15242},
        {4, "67 75 54 12 13 23 31 34 41 45 56", 356313},
        {3, "34 45 56 63 64 61 13", 37651},
        {2, "12 21 13 15 53 33", 581},
        {2, "12 31 41 42 43 45 51 63 64 56 16", 8478},
        {3, "12 13 22 23 24 34 42 98 71 87 17 96 67", 74349},
        {4, "12 14 21 24 25 32 41 43 59 65 91 87 76 95", 754366},
        {3, "11 12 14 15 23 25 31 43 45 51 52 68 79 87 89", 59578},
        {2, "55 77 45 54", 0},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        long long result = sum_paths_of_length_n(tc.length, tc.edges);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}