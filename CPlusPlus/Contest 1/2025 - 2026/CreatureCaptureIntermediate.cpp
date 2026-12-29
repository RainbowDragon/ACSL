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
    struct TestCase {
        std::string guess;
        std::string distance;
        std::string expected;
    };

    const std::array<TestCase, 12> test_cases = {{
        {"C6", "4", "86 F7"},
        {"3D", "5", "0B 8D"},
        {"0F", "3", "0C 3F"},
        {"88", "6", "28 E8"},
        {"61", "7", "00 D1"},
        {"45", "A", "0B E5"},
        {"65", "3", "35 95"},
        {"43", "5", "02 93"},
        {"D7", "8", "57 FD"},
        {"5B", "7", "09 CB"},
        {"CA", "9", "3A F4"},
        {"00", "6", "06 60"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = find_creature(tc.guess, tc.distance);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}