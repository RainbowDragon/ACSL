/**
 * ACSL 2025-2026 - Contest 1 - Creature Capture - Junior Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>

/*
 * Complete the 'find_creature' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER guess
 *  2. INTEGER deltas
 */
std::string find_creature(int guess, int deltas) {
    int guess_row = guess / 10;
    int guess_col = guess % 10;
    int d1 = deltas / 10;
    int d2 = deltas % 10;

    const std::array<std::array<int, 2>, 8> offsets = {{
        {d1, d2}, {d1, -d2}, {-d1, d2}, {-d1, -d2},
        {d2, d1}, {d2, -d1}, {-d2, d1}, {-d2, -d1},
    }};

    int min_cell = 100;
    int max_cell = -1;

    for (const auto& [dr, dc] : offsets) {
        int row = guess_row + dr;
        int col = guess_col + dc;
        if (row >= 0 && row < 10 && col >= 0 && col < 10) {
            int cell = row * 10 + col;
            min_cell = std::min(min_cell, cell);
            max_cell = std::max(max_cell, cell);
        }
    }

    return std::to_string(min_cell) + " " + std::to_string(max_cell);
}

int main() {
    struct Input {
        int guess;
        int deltas;
    };

    constexpr std::array<Input, 12> inputs = {{
        {45, 35},
        {56, 42},
        {46, 5},
        {47, 42},
        {85, 10},
        {64, 32},
        {34, 25},
        {45, 2},
        {5, 24},
        {57, 12},
        {46, 32},
        {63, 31},
    }};

    const std::array<std::string, 12> expected_outputs = {
        "10 98",
        "14 98",
        "41 96",
        "5 89",
        "75 95",
        "32 96",
        "19 86",
        "25 65",
        "21 47",
        "36 78",
        "14 78",
        "32 94",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = find_creature(inputs[i].guess, inputs[i].deltas);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}