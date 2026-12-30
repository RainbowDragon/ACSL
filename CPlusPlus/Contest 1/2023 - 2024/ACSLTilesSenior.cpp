/**
 * ACSL 2023-2024 - Contest 1 - ACSL Tiles - Senior Division
 */

#include <array>
#include <cstddef>
#include <deque>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

/*
 * Complete the 'find_hand_sum' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER original_rows
 *  2. STRING hand_tiles
 *  3. STRING draw_pile
 */
int find_hand_sum(int original_rows, const std::string& hand_tiles, const std::string& draw_pile) {
    std::array<int, 4> rows{};
    for (int i = 3; i >= 0; --i) {
        rows[static_cast<std::size_t>(i)] = original_rows % 10;
        original_rows /= 10;
    }

    std::vector<int> hands;
    {
        std::istringstream iss(hand_tiles);
        int tile = 0;
        while (iss >> tile) {
            hands.push_back(tile);
        }
    }

    std::deque<int> draws;
    {
        std::istringstream iss(draw_pile);
        int tile = 0;
        while (iss >> tile) {
            draws.push_back(tile);
        }
    }

    int start_index = 0;
    bool is_last_double = false;

    while (!hands.empty()) {
        bool is_matched = false;

        for (std::size_t i = 0; i < hands.size(); ++i) {
            int tile = hands[i];
            int front = tile / 10;
            int back = tile % 10;
            int checks = is_last_double ? 1 : 4;
            int matched_row = -1;

            for (int k = 0; k < checks; ++k) {
                int row_idx = (start_index + k) % 4;
                if (rows[static_cast<std::size_t>(row_idx)] == front) {
                    rows[static_cast<std::size_t>(row_idx)] = back;
                    matched_row = row_idx;
                    break;
                }
                if (rows[static_cast<std::size_t>(row_idx)] == back) {
                    rows[static_cast<std::size_t>(row_idx)] = front;
                    matched_row = row_idx;
                    break;
                }
            }

            if (matched_row != -1) {
                is_last_double = (front == back);
                start_index = is_last_double ? matched_row : (matched_row + 1) % 4;
                hands.erase(hands.begin() + static_cast<std::ptrdiff_t>(i));
                is_matched = true;
                break;
            }
        }

        if (!is_matched) {
            if (!draws.empty()) {
                hands.push_back(draws.front());
                draws.pop_front();
            } else {
                break;
            }
        }
    }

    int result = 0;
    for (int tile : hands) {
        result += (tile / 10) + (tile % 10);
    }

    return result;
}

int main() {
    struct Input {
        int original_rows;
        std::string hand_tiles;
        std::string draw_pile;
    };

    const std::array<Input, 10> inputs = {{
        {5923, "56 27 73 34 99 45 32 17 64 57 18 11", "36 92 22 50 82"},
        {1324, "85 31 32 96 25 1 68", "30 35 42 11 78 39 19 9 81"},
        {7836, "57 62 19 97 3 11 28 92 66 87 45", "68 55 58 98 38 14 53 88 44 94 81 76 74 99 27 20"},
        {4, "50 0 39 98 2 99 63 46 92 74 14 58 68 33 37", "51 42 95 60 67 77 84 7 96 8 35 10 19 22 11 82 40"},
        {8937, "63 84 6 57 8 2 30 9 87 52 5", "58 40 62 54 27 96 35 99 61 56 14 51 88 13"},
        {1453, "24 63 52 9 85 43 6 77 19", "1 33 47 57 46 21 13 84 56 82 39 50 55 16 92 70"},
        {655, "23 55 55 45 94 99 12 99 89 32", "0"},
        {2594, "53 44 48 68 93 95 12 3 0 87 81 74 91 15 23 63", "72 24 83 5 76 33 26 29 7 34 8 64 16"},
        {51, "84 4 70 32 58 17 38 63 51 56 27", "60 43 0 99 50 95 20 82 25 88 10 64 14 45 66 81 53"},
        {0, "93 70 65 9 66 14 46 68 20 63 21 71 88 30 31 1 75", "80 84 85 47 19 89 37 26 4 76 79 92 49 51 45 53 78"},
    }};

    constexpr std::array<int, 10> expected_outputs = {
        16,
        0,
        102,
        16,
        71,
        38,
        13,
        11,
        67,
        0,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        int actual = find_hand_sum(
            inputs[i].original_rows, inputs[i].hand_tiles, inputs[i].draw_pile
        );

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}