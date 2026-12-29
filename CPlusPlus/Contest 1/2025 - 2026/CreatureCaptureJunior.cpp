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
    struct TestCase {
        int guess;
        int deltas;
        std::string expected;
    };

    const std::array<TestCase, 12> test_cases = {{
        {45, 35, "10 98"},
        {56, 42, "14 98"},
        {46, 5, "41 96"},
        {47, 42, "5 89"},
        {85, 10, "75 95"},
        {64, 32, "32 96"},
        {34, 25, "19 86"},
        {45, 2, "25 65"},
        {5, 24, "21 47"},
        {57, 12, "36 78"},
        {46, 32, "14 78"},
        {63, 31, "32 94"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = find_creature(tc.guess, tc.deltas);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}