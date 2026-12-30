/**
 * ACSL 2023-2024 - Contest 1 - ACSL Tiles - Junior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>

/*
 * Complete the 'find_discard_sum' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER original_rows
 *  2. STRING tiles
 */
int find_discard_sum(int original_rows, const std::string& tiles) {
    std::array<int, 4> rows{};
    for (int i = 3; i >= 0; --i) {
        rows[static_cast<std::size_t>(i)] = original_rows % 10;
        original_rows /= 10;
    }

    int result = 0;
    std::istringstream iss(tiles);
    int cur = 0;

    while (iss >> cur) {
        int front = cur / 10;
        int back = cur % 10;
        bool is_matched = false;

        for (int& row_val : rows) {
            if (row_val == front) {
                is_matched = true;
                row_val = back;
                break;
            }
            if (row_val == back) {
                is_matched = true;
                row_val = front;
                break;
            }
        }

        if (!is_matched) {
            result += front + back;
        }
    }

    return result;
}

int main() {
    struct Input {
        int original_rows;
        std::string tiles;
    };

    const std::array<Input, 10> inputs = {{
        {5923, "56 85 27 73 14 34 62"},
        {8423, "74 92 57 93 26 87 14 63 82 54 12"},
        {1253, "51 81 35 84 95 26 59 13 71 35 46 28"},
        {2694, "69 76 41 89 16 78 64 36 12 95 52"},
        {6479, "58 73 92 54 75 35 78 25 81 24 16 95 36 82 14 27 43 13 51"},
        {3972, "18 17 65 61 37 51 57 38 72 92 54 59 43 41 31 28"},
        {9146, "95 74 51 19 75 26 32 39 35 31 25 73"},
        {7918, "63 18 56 98 48 52 26 92 83 13 17 58 91 67 58"},
        {9758, "52 14 51 27 77 62 76 82 96 56 46 49 87"},
        {7169, "71 56 15 65 98 71 89 71 11 55 77 17 66 51"},
    }};

    constexpr std::array<int, 10> expected_outputs = {
        18,
        26,
        31,
        22,
        45,
        56,
        0,
        59,
        48,
        14,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        int actual = find_discard_sum(inputs[i].original_rows, inputs[i].tiles);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}