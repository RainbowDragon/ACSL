/**
 * ACSL 2023-2024 - Contest 1 - ACSL Tiles - Intermediate Division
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
    int start_index = 0;
    bool is_last_double = false;

    std::istringstream iss(tiles);
    int cur = 0;

    while (iss >> cur) {
        int front = cur / 10;
        int back = cur % 10;
        int checks = is_last_double ? 1 : 4;
        int matched_index = -1;

        for (int k = 0; k < checks; ++k) {
            int index = (start_index + k) % 4;
            if (rows[static_cast<std::size_t>(index)] == front) {
                rows[static_cast<std::size_t>(index)] = back;
                matched_index = index;
                break;
            }
            if (rows[static_cast<std::size_t>(index)] == back) {
                rows[static_cast<std::size_t>(index)] = front;
                matched_index = index;
                break;
            }
        }

        if (matched_index == -1) {
            result += front + back;
        } else {
            is_last_double = (front == back);
            start_index = is_last_double ? matched_index : (matched_index + 1) % 4;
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
        {5923, "56 27 73 34 99 45 32 19 64 57 18"},
        {4687, "81 72 15 89 36 21 13 67 42 93 48 83 45 47 52 94 62"},
        {1932, "94 81 13 43 21 31 89 69 18 28 86 88 29 89 92"},
        {1957, "32 69 87 73 31 88 62"},
        {1542, "24 44 39 32 92 63 47 76 37 78 38"},
        {5179, "14 92 71 51 42 19 18 28 89 29 96 46 13 57 78 27"},
        {4287, "69 36 21 93 94 35 83 62 88 97 18 72 42 73 75 31 28 52 66 87"},
        {1745, "21 37 92 42 93 96 19 72 78 18 71 36 56 85 99 97 31 98 23"},
        {6655, "23 55 55 45 94 99 12 99 89 32 77 65 58 57 66 27 16 76"},
        {3333, "43 35 55 34 37 53 23 49 13 22 98 12 33 11 53 79 57 39 77 43 72 22 12 48 17 15 75"},
    }};

    constexpr std::array<int, 10> expected_outputs = {
        21,
        86,
        11,
        23,
        46,
        16,
        114,
        61,
        36,
        67,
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