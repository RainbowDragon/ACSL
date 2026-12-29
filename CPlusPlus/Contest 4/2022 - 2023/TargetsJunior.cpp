/**
 * ACSL 2022-2023 - Contest 4 - Targets - Junior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr std::array<int, 8> kDr = {0, -1, 0, 1, -1, -1, 1, 1};
constexpr std::array<int, 8> kDc = {-1, 0, 1, 0, -1, 1, 1, -1};

void update_most_targets(
    const std::vector<std::vector<bool>>& grid,
    int size,
    int row,
    int col,
    std::pair<int, std::string>& result
) {
    for (int k = 0; k < 8; ++k) {
        int count = 0;
        bool in_target = false;
        int sr = row;
        int sc = col;

        while (sr >= 0 && sr < size && sc >= 0 && sc < size) {
            const bool has_target = grid[static_cast<std::size_t>(sr)][static_cast<std::size_t>(sc)];
            if (!in_target) {
                if (has_target) {
                    in_target = true;
                    ++count;
                }
            } else if (has_target) {
                ++count;
            } else {
                break;
            }

            sr += kDr[static_cast<std::size_t>(k)];
            sc += kDc[static_cast<std::size_t>(k)];
        }

        if (count > result.first) {
            result.first = count;
            result.second = std::to_string(row) + std::to_string(col)
                          + static_cast<char>('A' + k);
        }
    }
}

}  // namespace

/*
 * Complete the 'arrow_for_most_targets' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER size
 *  2. STRING targets
 */
std::string arrow_for_most_targets(int size, const std::string& targets) {
    std::vector<std::vector<bool>> grid(
        static_cast<std::size_t>(size),
        std::vector<bool>(static_cast<std::size_t>(size), false)
    );

    std::istringstream iss(targets);
    std::string token;
    while (iss >> token) {
        const int number = std::stoi(token);
        const int row = number / 10;
        const int col = number % 10;
        if (row >= 0 && row < size && col >= 0 && col < size) {
            grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = true;
        }
    }

    std::pair<int, std::string> result{-1, ""};

    for (int j = 0; j < size; ++j) {
        update_most_targets(grid, size, 0, j, result);
    }

    for (int j = 1; j < size - 1; ++j) {
        update_most_targets(grid, size, j, 0, result);
        update_most_targets(grid, size, j, size - 1, result);
    }

    for (int j = 0; j < size; ++j) {
        update_most_targets(grid, size, size - 1, j, result);
    }

    return result.second;
}

int main() {
    const std::array<std::pair<int, std::string>, 10> test_input = {{
        {6, "13 21 41 42 44"},
        {5, "31 21 13 32 11 12"},
        {10, "81 84 86 87 88 71 73 75 77 32 33 45 47 48 11 13 15 16"},
        {8, "65 45 55 32 42 54 13 14 41 61 24"},
        {4, "12 22 21"},
        {9, "11 14 17 33 44 24 31 35 37 45 41 53 57 62 64 66 71 77"},
        {7, "15 23 24 32 35 31 45 55 44"},
        {6, "43 33 44 14 23 41"},
        {10, "25 71 82 63 54 45 56 75 77 88 21 24 26 27 28 12 13 15 34 35 33 37"},
        {8, "12 13 16 21 22 31 34 35 36 45 43 41 52 54 56 66 65 64 63 61"},
    }};

    const std::array<std::string, 10> test_output = {{
        "40C", "01D", "89A", "05D", "02D",
        "80F", "65B", "03D", "29A", "27H",
    }};

    for (std::size_t i = 0; i < test_input.size(); ++i) {
        const std::string result = arrow_for_most_targets(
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