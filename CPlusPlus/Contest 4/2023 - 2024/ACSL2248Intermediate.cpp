/**
 * ACSL 2023-2024 - Contest 4 - ACSL 2248 - Intermediate Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

constexpr std::size_t kRowCount = 8;
constexpr std::size_t kColCount = 5;
constexpr std::array<int, 5> kDr = {0, 0, 1, 1, 1};
constexpr std::array<int, 5> kDc = {-1, 1, -1, 0, 1};

using Board = std::vector<std::vector<int>>;

int get_last_value(int sum) {
    int last_value = 2;
    while (last_value < sum) {
        last_value *= 2;
    }
    return last_value;
}

void replenish_board(Board& board, int min_value) {
    for (std::size_t i = 0; i < kRowCount; ++i) {
        for (std::size_t j = 0; j < kColCount; ++j) {
            if (board[i][j] < min_value) {
                board[i][j] = 0;
            }
        }
    }
}

void shift_board(Board& board) {
    for (std::size_t j = 0; j < kColCount; ++j) {
        std::vector<int> temp(kRowCount, 0);
        std::size_t index = kRowCount - 1;
        for (std::size_t i = kRowCount; i > 0; --i) {
            const std::size_t row = i - 1;
            if (board[row][j] > 0) {
                temp[index] = board[row][j];
                if (index > 0) {
                    --index;
                }
            }
        }
        for (std::size_t i = 0; i < kRowCount; ++i) {
            board[i][j] = temp[i];
        }
    }
}

void fill_board(Board& board, int max_value, int min_value) {
    int value = max_value;
    for (std::size_t i = 0; i < kRowCount; ++i) {
        for (std::size_t j = 0; j < kColCount; ++j) {
            if (board[i][j] == 0) {
                board[i][j] = value;
                value = (value > min_value) ? (value / 2) : max_value;
            }
        }
    }
}

std::string get_board_as_string(const Board& board) {
    std::string result;
    result.reserve(kRowCount * kColCount * 5);
    for (std::size_t i = 0; i < kRowCount; ++i) {
        for (std::size_t j = 0; j < kColCount; ++j) {
            if (i > 0 || j > 0) {
                result.push_back(' ');
            }
            result += std::to_string(board[i][j]);
        }
    }
    return result;
}

/*
 * Complete the 'play_2248' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING boardValues as parameter.
 */
std::string play_2248(const std::string& boardValues) {
    Board board(kRowCount, std::vector<int>(kColCount, 0));
    std::istringstream iss(boardValues);
    int max_value = 0;
    for (std::size_t i = 0; i < kRowCount; ++i) {
        for (std::size_t j = 0; j < kColCount; ++j) {
            iss >> board[i][j];
            max_value = std::max(max_value, board[i][j]);
        }
    }

    int sum = 0;
    bool found = false;
    int last_value = 0;
    std::size_t hit_row = 0;
    std::size_t hit_col = 0;

    for (std::size_t i = 0; i < kRowCount && !found; ++i) {
        for (std::size_t j = 0; j < kColCount && !found; ++j) {
            for (std::size_t k = 1; k < kDr.size(); ++k) {
                const int nr = static_cast<int>(i) + kDr[k];
                const int nc = static_cast<int>(j) + kDc[k];
                if (nr >= 0 && nr < static_cast<int>(kRowCount) &&
                    nc >= 0 && nc < static_cast<int>(kColCount)) {
                    const std::size_t r = static_cast<std::size_t>(nr);
                    const std::size_t c = static_cast<std::size_t>(nc);
                    if (board[i][j] == board[r][c]) {
                        found = true;
                        last_value = board[i][j];
                        sum += last_value * 2;
                        board[i][j] = 0;
                        board[r][c] = 0;
                        hit_row = r;
                        hit_col = c;
                        break;
                    }
                }
            }
        }
    }

    std::size_t row = hit_row;
    std::size_t col = hit_col;
    bool is_done = false;
    while (!is_done) {
        is_done = true;
        for (std::size_t k = 0; k < kDr.size(); ++k) {
            const int nr = static_cast<int>(row) + kDr[k];
            const int nc = static_cast<int>(col) + kDc[k];
            if (nr >= 0 && nr < static_cast<int>(kRowCount) &&
                nc >= 0 && nc < static_cast<int>(kColCount)) {
                const std::size_t next_row = static_cast<std::size_t>(nr);
                const std::size_t next_col = static_cast<std::size_t>(nc);
                const int candidate = board[next_row][next_col];
                if (candidate == last_value || candidate == (last_value * 2)) {
                    is_done = false;
                    last_value = candidate;
                    sum += last_value;
                    row = next_row;
                    col = next_col;
                    board[next_row][next_col] = 0;
                    break;
                }
            }
        }
    }

    board[row][col] = get_last_value(sum);

    max_value = std::max(max_value, board[row][col]);
    const int min_value = max_value / 128;
    replenish_board(board, min_value);
    shift_board(board);
    fill_board(board, max_value, min_value);

    return get_board_as_string(board);
}

int main() {
    const std::array<std::string, 10> inputs = {
        "8 128 4 128 32 16 16 4 256 16 32 4 16 64 4 8 64 64 256 8 16 2 2 256 4 32 128 2 64 8 256 32 128 16 2 8 64 64 128 32",
        "256 128 64 128 32 32 16 8 256 16 4 2 16 64 4 4 128 32 256 8 16 16 64 256 4 32 64 2 64 8 256 2 128 16 2 8 128 256 4 32",
        "256 16 256 2 32 2 32 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 2 4 8 32 128 2 16 32 64 256 4 2 128 4 8",
        "8 8 16 64 64 256 2 128 16 4 4 64 4 64 16 256 16 64 64 32 32 64 64 256 128 8 128 64 2 16 4 16 256 4 8 64 256 32 16 64",
        "4 16 8 2 32 2 2 8 32 4 2 16 16 4 128 128 32 4 2 128 128 64 8 128 128 4 2 16 32 16 8 8 128 64 32 32 8 128 2 128",
        "2 2 32 16 2 2 8 256 2 128 4 16 64 16 32 8 8 4 16 4 8 8 32 64 2 64 8 64 8 256 128 256 16 8 32 16 32 64 128 2",
        "2 4 256 128 4 256 32 8 64 64 64 128 16 256 64 64 4 4 64 64 64 4 8 64 2 32 4 2 128 256 16 64 64 2 8 256 32 32 32 2",
        "256 8 4 16 128 64 4 32 256 256 8 32 8 4 2 64 8 8 2 8 64 16 64 16 128 4 4 4 32 64 64 2 8 8 32 128 128 128 64 4",
        "256 16 256 2 32 2 32 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 2 4 8 32 128 16 16 32 64 256 4 16 128 4 8",
        "2 64 32 32 8 32 32 128 256 32 64 128 64 32 32 64 128 16 8 64 8 4 256 64 64 64 256 64 64 4 8 128 64 32 256 256 256 128 64 8",
    };

    const std::array<std::string, 10> expected_outputs = {
        "512 256 128 128 64 32 16 8 256 32 4 512 256 64 16 8 128 64 256 4 16 128 32 256 8 32 16 16 64 4 256 64 64 16 8 8 128 128 512 32",
        "1024 512 256 128 64 32 16 8 128 1024 256 512 256 256 128 32 64 32 64 32 16 16 8 256 16 32 128 64 256 8 256 128 8 64 8 8 16 1024 16 32",
        "512 256 128 64 32 16 8 4 512 32 256 128 64 32 8 16 8 256 16 16 4 512 256 64 32 256 16 128 256 128 32 32 32 32 256 4 4 512 4 8",
        "1024 512 256 128 64 32 16 8 1024 512 256 128 64 32 16 256 8 1024 512 64 256 64 256 64 128 32 16 128 64 16 8 16 64 256 8 64 1024 32 16 64",
        "512 256 128 64 32 32 16 8 4 4 4 512 256 128 128 128 64 4 32 128 512 32 8 4 128 4 16 16 128 16 8 8 128 32 32 32 8 128 64 128",
        "512 256 128 64 32 16 8 4 16 512 256 128 32 16 64 32 16 256 16 128 8 4 64 64 32 64 8 4 8 4 128 16 32 8 256 16 256 64 512 32",
        "1024 512 256 128 64 256 32 16 8 1024 64 512 256 256 128 64 64 8 32 16 64 32 16 8 1024 32 128 8 128 512 16 64 64 256 1024 256 32 32 32 8",
        "256 128 64 16 128 256 32 16 256 256 64 8 32 4 2 64 32 8 2 8 64 64 64 16 128 4 4 4 32 64 64 2 8 8 32 128 128 128 64 4",
        "256 128 64 32 32 16 8 4 16 8 2 256 256 64 16 256 16 256 2 32 2 32 128 256 2 32 2 32 32 128 2 4 32 64 256 4 128 128 4 8",
        "1024 512 256 128 64 32 32 16 8 1024 64 512 256 256 8 64 64 128 8 32 8 32 16 64 64 64 1024 64 64 64 8 128 64 32 256 256 256 128 64 8",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        const std::string actual = play_2248(inputs[i]);

        if (expected_outputs[i] == actual) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}