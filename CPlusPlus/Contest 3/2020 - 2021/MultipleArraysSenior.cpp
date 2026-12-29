/**
 * ACSL 2020-2021 - Contest 3 - Multiple Arrays - Senior Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

std::vector<int> parse_array(const std::string& s) {
    std::vector<int> values;
    std::istringstream iss(s);
    int value = 0;
    while (iss >> value) {
        values.push_back(value);
    }
    return values;
}

/*
 * Complete the 'sum_of_min_along_path' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING dim
 *  2. STRING_ARRAY arrays
 */
int sum_of_min_along_path(
    const std::string& dim,
    const std::vector<std::string>& arrays
) {
    std::istringstream dims(dim);
    int rows = 0;
    int cols = 0;
    dims >> rows >> cols;

    std::vector<std::vector<int>> boards;
    boards.reserve(arrays.size());
    for (const auto& s : arrays) {
        boards.push_back(parse_array(s));
    }

    const std::array<int, 8> dr = {-1, -1, -1, 0, 0, 1, 1, 1};
    const std::array<int, 8> dc = {-1, 0, 1, -1, 1, -1, 0, 1};

    std::vector<bool> visited(static_cast<std::size_t>(rows * cols), false);
    int r = 0;
    int c = 0;
    int result = 0;

    while (!visited[static_cast<std::size_t>(r * cols + c)]) {
        std::size_t idx = static_cast<std::size_t>(r * cols + c);
        visited[idx] = true;

        int smallest = std::numeric_limits<int>::max();
        for (const auto& board : boards) {
            smallest = std::min(smallest, board[idx]);
        }
        result += smallest;

        std::unordered_map<int, int> count_map;
        std::unordered_map<int, std::pair<int, int>> first_pos;

        for (std::size_t k = 0; k < 8; ++k) {
            int nr = r + dr[k];
            int nc = c + dc[k];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                std::size_t nidx = static_cast<std::size_t>(nr * cols + nc);
                for (const auto& board : boards) {
                    int val = board[nidx];
                    if (count_map[val]++ == 0) {
                        first_pos[val] = {nr, nc};
                    }
                }
            }
        }

        int max_unique = std::numeric_limits<int>::min();
        for (const auto& [val, count] : count_map) {
            if (count == 1 && val > max_unique) {
                max_unique = val;
            }
        }

        r = first_pos[max_unique].first;
        c = first_pos[max_unique].second;
    }

    return result;
}

int main() {
    struct TestCase {
        std::string dim;
        std::vector<std::string> arrays;
        int expected;
    };

    const std::array<TestCase, 8> test_cases = {{
        {
            "3 4",
            {
                "6 2 7 4 6 1 5 7 5 6 7 8",
                "4 8 6 4 4 5 7 2 7 6 5 4",
                "3 6 9 2 4 8 2 6 3 2 1 4",
                "4 3 5 7 6 8 9 1 2 9 3 5",
            },
            6,
        },
        {
            "4 4",
            {
                "5 2 8 3 1 8 5 3 0 7 1 7 9 5 8 6",
                "5 4 0 9 5 4 6 2 8 1 8 2 8 1 7 2",
                "2 7 1 8 2 8 5 8 2 8 4 5 9 0 4 5",
            },
            12,
        },
        {
            "5 3",
            {
                "9 9 9 8 8 8 7 7 7 6 6 6 5 5 5",
                "5 6 7 8 5 5 6 7 8 9 5 6 7 8 9",
                "5 6 3 2 1 9 4 3 2 1 5 4 3 2 1",
                "5 5 5 6 6 6 7 7 7 8 8 8 9 9 9",
                "1 2 3 4 5 6 7 8 9 8 7 6 5 4 3",
            },
            6,
        },
        {
            "3 5",
            {
                "5 3 4 5 6 7 8 9 8 7 6 5 4 3 2",
                "1 3 5 7 9 7 5 9 1 2 4 3 8 6 4",
                "3 2 4 5 1 6 5 8 9 2 3 8 1 4 6",
            },
            17,
        },
        {
            "5 3",
            {
                "8 6 4 2 5 2 4 6 8 7 8 6 4 2 0",
                "7 9 7 5 3 8 3 6 7 9 1 9 7 5 3",
                "5 2 3 4 8 6 7 8 9 5 2 3 4 5 6",
                "9 4 9 2 3 9 1 8 7 6 5 4 3 2 8",
                "1 5 4 7 8 9 3 2 1 4 5 6 9 8 7",
            },
            9,
        },
        {
            "5 6",
            {
                "3 1 4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 3 8 3 2 7",
                "7 2 3 8 3 3 4 6 2 6 4 8 3 2 3 9 7 9 8 5 3 5 6 2 9 5 1 4 1 3",
                "6 2 8 3 1 8 5 3 6 7 1 8 6 2 5 3 1 8 5 3 4 7 6 8 6 2 8 3 1 8",
                "2 7 1 8 2 8 1 8 2 8 4 6 2 7 1 8 2 8 1 8 2 8 4 6 2 7 1 8 2 8",
                "1 4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 3 8 3 2 7 3",
                "4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 3 8 3 2 7 3 1",
            },
            14,
        },
        {
            "5 4",
            {
                "11 12 13 14 15 16 17 18 19 20 11 12 13 14 15 16 17 18 19 20",
                "21 22 23 24 24 14 16 18 20 18 28 38 10 12 14 12 12 12 14 14",
                "12 11 23 13 15 25 17 27 19 29 11 11 13 13 15 15 17 17 19 19",
                "21 31 15 27 11 23 27 19 23 29 31 19 18 17 16 15 14 13 12 11",
            },
            60,
        },
        {
            "4 5",
            {
                "-2 -1 -4 -1 -5 -9 -2 -6 -5 -3 -5 -4 -9 -7 -9 -3 -2 -3 -8 -4",
                "-6 -2 -6 -4 -3 -3 -8 -3 -2 -7 -1 -2 -4 -8 -4 -2 -1 -1 -3 -9",
                "-2 -4 -6 -8 -6 -5 -2 -3 -3 -5 -7 -9 -7 -5 -3 -5 -2 -3 -5 -7",
                "-4 -5 -2 -6 -9 -1 -3 -6 -8 -9 -1 -2 -5 -6 -2 -9 -6 -5 -3 -2",
                "-3 -1 -4 -1 -5 -9 -2 -6 -5 -3 -5 -8 -9 -7 -9 -3 -2 -3 -8 -4",
                "-6 -2 -6 -4 -3 -3 -8 -3 -2 -7 -3 -1 -8 -1 -5 -9 -2 -6 -5 -3",
                "-5 -8 -9 -7 -9 -3 -2 -3 -8 -4 -6 -2 -6 -4 -3 -3 -8 -3 -2 -7",
            },
            -48,
        },
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        int result = sum_of_min_along_path(tc.dim, tc.arrays);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}