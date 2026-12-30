/**
 * ACSL 2025-2026 - Contest 1 - Creature Capture - Intermediate Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

/*
 * Complete the 'find_creature' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING guess
 *  2. STRING distance
 */
std::string find_creature(const std::string& guess, const std::string& distance) {
    int guess_value = std::stoi(guess, nullptr, 16);
    int guess_row = guess_value / 16;
    int guess_col = guess_value % 16;
    int dist = std::stoi(distance, nullptr, 16);

    int min_cell = 256;
    int max_cell = -1;

    for (int dr = -dist; dr <= dist; ++dr) {
        int row = guess_row + dr;
        if (row < 0 || row >= 16) {
            continue;
        }
        int dc = dist - std::abs(dr);
        const std::array<int, 2> cols = {guess_col - dc, guess_col + dc};
        for (int col : cols) {
            if (col >= 0 && col < 16) {
                int cell = row * 16 + col;
                min_cell = std::min(min_cell, cell);
                max_cell = std::max(max_cell, cell);
            }
        }
    }

    std::ostringstream oss;
    oss << std::uppercase << std::hex
        << std::setw(2) << std::setfill('0') << min_cell
        << ' '
        << std::setw(2) << std::setfill('0') << max_cell;
    return oss.str();
}

int main() {
    struct Input {
        std::string guess;
        std::string distance;
    };

    const std::array<Input, 12> inputs = {{
        {"C6", "4"},
        {"3D", "5"},
        {"0F", "3"},
        {"88", "6"},
        {"61", "7"},
        {"45", "A"},
        {"65", "3"},
        {"43", "5"},
        {"D7", "8"},
        {"5B", "7"},
        {"CA", "9"},
        {"00", "6"},
    }};

    const std::array<std::string, 12> expected_outputs = {
        "86 F7",
        "0B 8D",
        "0C 3F",
        "28 E8",
        "00 D1",
        "0B E5",
        "35 95",
        "02 93",
        "57 FD",
        "09 CB",
        "3A F4",
        "06 60",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = find_creature(inputs[i].guess, inputs[i].distance);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}