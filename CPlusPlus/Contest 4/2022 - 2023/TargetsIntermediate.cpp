/**
 * ACSL 2022-2023 - Contest 4 - Targets - Intermediate Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr std::array<int, 8> kDr = {0, -1, 0, 1, -1, -1, 1, 1};
constexpr std::array<int, 8> kDc = {-1, 0, 1, 0, -1, 1, 1, -1};

void record_first_hit(
    const std::vector<std::vector<bool>>& grid,
    std::vector<std::vector<int>>& hits,
    int size,
    int row,
    int col
) {
    for (int k = 0; k < 8; ++k) {
        int sr = row + kDr[static_cast<std::size_t>(k)];
        int sc = col + kDc[static_cast<std::size_t>(k)];
        while (sr >= 0 && sr < size && sc >= 0 && sc < size) {
            if (grid[static_cast<std::size_t>(sr)][static_cast<std::size_t>(sc)]) {
                ++hits[static_cast<std::size_t>(sr)][static_cast<std::size_t>(sc)];
                break;
            }
            sr += kDr[static_cast<std::size_t>(k)];
            sc += kDc[static_cast<std::size_t>(k)];
        }
    }
}

}  // namespace

/*
 * Complete the 'targets_with_most_arrows' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER size
 *  2. STRING targets
 */
std::string targets_with_most_arrows(int size, const std::string& targets) {
    std::vector<std::vector<bool>> grid(
        static_cast<std::size_t>(size),
        std::vector<bool>(static_cast<std::size_t>(size), false)
    );
    std::set<std::pair<int, int>> target_coords;

    std::istringstream iss(targets);
    std::string token;
    while (iss >> token) {
        const int number = std::stoi(token);
        const int row = number / 10;
        const int col = number % 10;
        if (row >= 0 && row < size && col >= 0 && col < size) {
            grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = true;
            target_coords.insert({row, col});
        }
    }

    std::vector<std::vector<int>> hits(
        static_cast<std::size_t>(size),
        std::vector<int>(static_cast<std::size_t>(size), 0)
    );

    for (int j = 0; j < size; ++j) {
        record_first_hit(grid, hits, size, 0, j);
    }

    for (int j = 1; j < size - 1; ++j) {
        record_first_hit(grid, hits, size, j, 0);
        record_first_hit(grid, hits, size, j, size - 1);
    }

    for (int j = 0; j < size; ++j) {
        record_first_hit(grid, hits, size, size - 1, j);
    }

    if (target_coords.empty()) {
        return "";
    }

    int max_hits = 0;
    for (const auto& [r, c] : target_coords) {
        max_hits = std::max(max_hits, hits[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)]);
    }

    std::string result;
    for (const auto& [r, c] : target_coords) {
        if (hits[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] == max_hits) {
            if (!result.empty()) {
                result += ' ';
            }
            result += std::to_string(r) + std::to_string(c);
        }
    }

    return result;
}

int main() {
    const std::array<std::pair<int, std::string>, 10> test_input = {{
        {6, "13 21 41 42 44"},
        {5, "31 21 13 32 11 12"},
        {10, "81 84 86 87 88 71 73 75 77 32 33 45 47 48 11 13 15 16"},
        {8, "65 45 55 32 42 54 13 14 41 61 24"},
        {4, "12 22 21"},
        {9, "11 14 17 22 24 26 31 33 35 37 45 41 53 57 62 64 66 71 77"},
        {7, "15 23 24 25 32 35 31"},
        {6, "11 22 33 44 14 23 41"},
        {10, "45 55 44 71 82 63 54 45 56 75 77 88 21 24 26 27 28 12 13 15 34 35 33 37"},
        {5, "11 12 13 21 22 23 31 32 33"},
    }};

    const std::array<std::string, 10> test_output = {{
        "13",
        "11 13",
        "16 32",
        "13 61",
        "12 21 22",
        "45",
        "31",
        "11 14 22 33 41 44",
        "63",
        "11 13 31 33",
    }};

    for (std::size_t i = 0; i < test_input.size(); ++i) {
        const std::string result = targets_with_most_arrows(
            test_input[i].first, test_input[i].second
        );
        if (result == test_output[i]) {
            std::cout << "Test Case " << i << ": Passed!\n";
        } else {
            std::cout << "Test Case " << i << ": Failed!\n";
            std::cout << "Expected output: " << test_output[i] << '\n';
            std::cout << "Your output: " << result << '\n';
        }
    }

    return 0;
}