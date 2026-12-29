/**
 * ACSL 2023-2024 - Contest 4 - ACSL 2248 - Junior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>

static constexpr std::size_t kRows = 8;
static constexpr std::size_t kCols = 5;

int get_last_value(int total) {
    int last_value = 2;
    while (last_value < total) {
        last_value *= 2;
    }
    return last_value;
}

void shift_board(std::array<std::array<int, kCols>, kRows>& board) {
    for (std::size_t c = 0; c < kCols; ++c) {
        std::array<int, kRows> temp{};
        int index = static_cast<int>(kRows) - 1;
        for (int r = static_cast<int>(kRows) - 1; r >= 0; --r) {
            if (board[static_cast<std::size_t>(r)][c] > 0) {
                temp[static_cast<std::size_t>(index)] = board[static_cast<std::size_t>(r)][c];
                --index;
            }
        }
        for (std::size_t r = 0; r < kRows; ++r) {
            board[r][c] = temp[r];
        }
    }
}

void fill_board(std::array<std::array<int, kCols>, kRows>& board, int max_value, int min_value) {
    int value = max_value;
    for (std::size_t r = 0; r < kRows; ++r) {
        for (std::size_t c = 0; c < kCols; ++c) {
            if (board[r][c] == 0) {
                board[r][c] = value;
                value = (value > min_value) ? (value / 2) : max_value;
            }
        }
    }
}

/*
 * Complete the 'play2248' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING boardValues
 *  2. STRING pathValues
 */
std::string play2248(const std::string& boardValues, const std::string& pathValues) {
    std::array<std::array<int, kCols>, kRows> board{};
    std::istringstream board_iss(boardValues);
    for (std::size_t r = 0; r < kRows; ++r) {
        for (std::size_t c = 0; c < kCols; ++c) {
            board_iss >> board[r][c];
        }
    }

    int total = 0;
    std::size_t row = 0;
    std::size_t col = 0;
    std::istringstream path_iss(pathValues);
    int location = 0;
    while (path_iss >> location) {
        row = static_cast<std::size_t>(location / 10 - 1);
        col = static_cast<std::size_t>(location % 10 - 1);
        total += board[row][col];
        board[row][col] = 0;
    }

    board[row][col] = get_last_value(total);

    shift_board(board);
    fill_board(board, 256, 2);

    std::string result;
    for (std::size_t r = 0; r < kRows; ++r) {
        for (std::size_t c = 0; c < kCols; ++c) {
            if (r > 0 || c > 0) {
                result.push_back(' ');
            }
            result += std::to_string(board[r][c]);
        }
    }

    return result;
}

int main() {
    struct TestCase {
        std::string board;
        std::string path;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {
            "4 128 4 128 32 16 16 4 256 16 32 4 16 64 4 8 64 64 256 8 16 2 2 256 4 32 128 2 64 8 256 32 128 16 2 8 32 32 4 32",
            "13 23 32 41 51 61 72 82 83",
            "256 128 64 128 32 32 16 8 256 16 4 2 16 64 4 4 128 64 256 8 16 16 2 256 4 32 64 2 64 8 256 2 128 16 2 8 128 256 4 32"
        },
        {
            "256 128 64 128 32 32 16 8 256 16 4 2 16 64 4 4 128 64 256 8 16 16 2 256 4 32 64 2 64 8 256 2 128 16 2 8 128 256 4 32",
            "51 52 61 62 73 82 83",
            "256 128 64 128 32 32 16 64 256 16 256 8 8 64 4 32 128 16 256 8 4 16 64 256 4 4 2 2 64 8 256 128 2 16 2 8 2 1024 4 32"
        },
        {
            "256 16 256 2 32 2 16 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 2 4 8 32 128 16 16 32 64 256 4 16 128 4 8",
            "14 23 32 42 41 51 52 63 72 73 74 83",
            "256 128 64 32 32 16 8 4 2 8 256 256 128 16 16 2 64 256 64 32 32 16 256 2 2 2 16 128 256 128 16 4 32 32 256 4 16 512 4 8"
        },
        {
            "256 16 256 2 32 2 16 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 8 4 8 32 128 16 16 32 64 256 4 16 128 4 8",
            "14 23 32 41 51 52 61 71 72 82",
            "256 128 64 32 32 16 8 256 16 8 4 2 256 64 16 256 16 128 2 32 256 16 32 256 2 2 2 8 32 128 32 4 32 64 256 4 128 128 4 8"
        },
        {
            "256 8 4 16 128 64 4 32 256 256 32 32 8 4 2 64 128 8 2 8 64 32 64 16 128 4 4 4 16 64 64 2 8 8 32 128 128 128 64 4",
            "13 22 33 43 54 64 75 84 83 82 81",
            "256 256 128 64 32 64 16 8 4 128 32 8 2 256 256 64 32 128 16 2 64 128 32 256 8 4 32 64 4 128 64 4 4 2 64 1024 2 8 8 4"
        },
        {
            "2 2 32 32 8 2 4 128 256 2 64 128 64 32 8 64 128 16 8 16 8 4 256 64 64 64 256 64 64 4 8 128 64 32 256 256 256 128 64 8",
            "54 55 64 63 73 72 83 82 81",
            "2 256 128 64 32 2 16 8 4 8 64 2 2 32 2 64 4 32 256 8 8 128 128 32 16 64 128 64 8 4 8 4 16 32 256 2048 256 256 64 8"
        },
        {
            "128 8 16 2 4 32 32 8 256 128 16 8 128 4 4 32 2 4 16 128 16 64 2 128 64 128 2 8 4 64 128 2 128 64 32 16 128 256 16 2",
            "12 23 32 31 41 52 61 71 82 83",
            "256 128 64 2 4 32 16 16 256 128 8 4 128 4 4 2 256 4 16 128 128 32 2 128 64 32 2 8 4 64 16 2 128 64 32 16 2 1024 16 2"
        },
        {
            "2 128 4 8 64 8 128 32 2 64 128 256 256 2 4 8 32 8 4 16 8 32 16 32 4 128 256 16 256 256 256 32 8 16 16 2 8 64 2 32",
            "24 34 35 44 43 53 63 74 75 85",
            "2 128 256 128 64 8 128 32 16 8 128 256 4 2 64 8 32 4 256 64 8 32 32 8 16 128 256 256 32 4 256 32 8 256 256 2 8 64 2 128"
        },
        {
            "2 2 32 32 8 2 4 128 256 32 64 128 8 32 32 64 128 16 8 64 8 4 256 64 64 64 256 64 64 4 8 128 64 32 256 256 256 128 64 8",
            "13 14 25 34 45 54 55 64 63 73 72 83 82 81",
            "2 256 128 64 32 2 16 8 4 2 64 2 256 128 64 64 4 32 16 8 8 128 128 256 32 64 128 8 8 4 8 4 16 32 256 2048 256 256 64 8"
        },
        {
            "16 4 8 2 16 256 128 256 32 16 32 256 128 32 64 256 256 8 128 256 4 2 64 128 4 32 32 256 256 64 128 32 32 256 4 16 256 8 256 8",
            "15 25 24 34 35 44 54 63 64 74 84",
            "16 4 256 128 64 256 128 8 32 16 32 256 256 8 4 256 256 128 2 256 4 2 8 256 4 32 32 64 128 64 128 32 32 2 4 16 256 8 2048 8"
        },
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = play2248(tc.board, tc.path);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}