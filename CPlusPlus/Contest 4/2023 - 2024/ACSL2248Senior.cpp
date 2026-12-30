/**
 * ACSL 2023-2024 - Contest 4 - ACSL 2248 - Senior Division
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
constexpr std::array<int, 8> kDr = {0, -1, 0, 1, -1, -1, 1, 1};
constexpr std::array<int, 8> kDc = {-1, 0, 1, 0, -1, 1, 1, -1};

using Board = std::vector<std::vector<int>>;

int get_last_value(int sum) {
    int last_value = 2;
    while (last_value < sum) {
        last_value *= 2;
    }
    return last_value;
}

int get_max_value(const Board& board) {
    int max_value = 0;
    for (std::size_t i = 0; i < kRowCount; ++i) {
        for (std::size_t j = 0; j < kColCount; ++j) {
            max_value = std::max(max_value, board[i][j]);
        }
    }
    return max_value;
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

void replenish_board(Board& board, int min_value) {
    for (std::size_t i = 0; i < kRowCount; ++i) {
        for (std::size_t j = 0; j < kColCount; ++j) {
            if (board[i][j] < min_value) {
                board[i][j] = 0;
            }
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
    result.reserve(kRowCount * kColCount * 6);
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

void find_best_path(
    Board& board,
    std::string& best_path,
    std::size_t& max_len,
    std::size_t row,
    std::size_t col,
    std::string& current_path,
    bool is_first,
    int last_value
) {
    constexpr int rows = static_cast<int>(kRowCount);
    constexpr int cols = static_cast<int>(kColCount);

    bool found = false;
    for (std::size_t k = 0; k < kDr.size(); ++k) {
        const int nr = static_cast<int>(row) + kDr[k];
        const int nc = static_cast<int>(col) + kDc[k];
        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
            continue;
        }
        const std::size_t next_row = static_cast<std::size_t>(nr);
        const std::size_t next_col = static_cast<std::size_t>(nc);

        if (is_first) {
            if (board[next_row][next_col] == board[row][col]) {
                const int value = board[row][col];
                const std::size_t prev_len = current_path.size();
                board[row][col] = 0;
                board[next_row][next_col] = 0;

                current_path.push_back(static_cast<char>('0' + row));
                current_path.push_back(static_cast<char>('0' + col));
                current_path.push_back(' ');
                current_path.push_back(static_cast<char>('0' + next_row));
                current_path.push_back(static_cast<char>('0' + next_col));

                find_best_path(
                    board, best_path, max_len, next_row, next_col, current_path, false, value
                );

                current_path.resize(prev_len);
                board[row][col] = value;
                board[next_row][next_col] = value;
            }
        } else {
            if (board[next_row][next_col] == last_value ||
                board[next_row][next_col] == (last_value * 2)) {
                found = true;
                const int value = board[next_row][next_col];
                const std::size_t prev_len = current_path.size();
                board[next_row][next_col] = 0;

                current_path.push_back(' ');
                current_path.push_back(static_cast<char>('0' + next_row));
                current_path.push_back(static_cast<char>('0' + next_col));

                find_best_path(
                    board, best_path, max_len, next_row, next_col, current_path, false, value
                );

                current_path.resize(prev_len);
                board[next_row][next_col] = value;
            }
        }
    }

    if (!is_first && !found) {
        if (current_path.length() > max_len ||
            (current_path.length() == max_len && current_path < best_path)) {
            best_path = current_path;
            max_len = current_path.length();
        }
    }
}

void play_one_round(Board& board) {
    std::string best_path;
    std::string current_path;
    std::size_t max_len = 0;

    for (std::size_t i = 0; i < kRowCount; ++i) {
        for (std::size_t j = 0; j < kColCount; ++j) {
            find_best_path(board, best_path, max_len, i, j, current_path, true, -1);
        }
    }

    if (best_path.empty()) {
        return;
    }

    std::istringstream ss(best_path);
    std::string token;
    int sum = 0;
    std::size_t row = 0;
    std::size_t col = 0;
    while (std::getline(ss, token, ' ')) {
        const int location = std::stoi(token);
        row = static_cast<std::size_t>(location / 10);
        col = static_cast<std::size_t>(location % 10);
        sum += board[row][col];
        board[row][col] = 0;
    }

    board[row][col] = get_last_value(sum);

    const int max_value = get_max_value(board);
    const int min_value = max_value / 128;
    replenish_board(board, min_value);
    shift_board(board);
    fill_board(board, max_value, min_value);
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
    for (std::size_t i = 0; i < kRowCount; ++i) {
        for (std::size_t j = 0; j < kColCount; ++j) {
            iss >> board[i][j];
        }
    }

    for (int k = 0; k < 3; ++k) {
        play_one_round(board);
    }

    return get_board_as_string(board);
}

int main() {
    const std::array<std::string, 10> inputs = {
        "4 128 4 128 32 16 16 4 256 16 32 4 16 64 4 8 64 64 256 8 16 2 2 256 4 32 128 2 64 8 256 32 128 16 2 8 32 32 4 32",
        "256 128 64 128 32 32 16 8 256 16 4 2 16 64 4 4 128 64 256 8 16 16 2 256 4 32 64 2 64 8 256 2 128 16 2 8 128 256 4 32",
        "256 16 256 2 32 2 16 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 2 4 8 32 128 16 16 32 64 256 4 16 128 4 8",
        "256 8 4 16 128 64 4 32 256 256 8 32 8 4 2 64 128 8 2 8 64 16 64 16 128 4 4 4 4 64 64 2 8 8 32 128 128 128 64 4",
        "4 16 8 2 32 2 2 8 32 4 2 16 16 4 128 128 8 4 2 128 128 64 8 128 128 4 2 16 32 16 8 8 128 16 32 32 8 128 2 128",
        "2 2 32 16 2 2 8 256 2 128 32 16 64 16 32 8 8 4 16 4 8 8 32 64 2 64 8 64 8 256 128 256 16 8 32 16 2 2 128 2",
        "2 4 256 128 4 256 32 8 64 64 64 128 16 256 64 64 4 4 64 64 64 4 8 64 2 32 4 2 128 256 16 64 64 2 8 256 32 32 32 2",
        "32 4 128 128 4 2 128 16 2 128 8 256 256 16 256 256 128 8 256 2 64 64 256 64 128 64 16 8 8 64 256 256 16 2 8 2 64 256 32 256",
        "2 2 32 32 8 2 32 128 256 32 64 128 64 32 32 64 128 16 8 64 8 4 256 64 64 64 256 64 64 4 8 128 64 32 256 256 256 128 64 8",
        "256 128 64 32 16 64 4 64 64 64 16 64 32 4 64 256 128 8 16 16 16 64 32 8 64 8 2 2 128 128 128 4 64 256 8 64 256 8 128 256",
    };

    const std::array<std::string, 10> expected_outputs = {
        "4096 2048 1024 512 256 4096 128 64 32 4096 32 2048 1024 512 256 512 128 64 32 4096 32 2048 1024 256 512 256 256 256 256 64 32 128 64 256 1024 1024 128 256 64 32",
        "4096 4096 2048 1024 256 4096 512 256 128 4096 32 64 32 4096 256 512 2048 1024 2048 4096 32 128 64 512 512 4096 2048 1024 32 64 32 128 64 512 1024 1024 2048 1024 32 32",
        "8192 4096 2048 1024 512 256 128 64 8192 4096 2048 1024 512 256 128 1024 2048 1024 512 64 256 128 64 128 256 2048 8192 256 1024 64 64 512 64 1024 512 256 128 128 1024 256",
        "2048 1024 512 256 128 64 32 16 2048 1024 512 512 256 128 64 32 256 32 16 2048 256 16 1024 512 256 64 2048 128 64 128 64 512 128 16 64 128 128 128 64 32",
        "1024 512 256 128 64 64 32 16 128 512 1024 8 1024 1024 32 32 512 256 64 1024 256 16 8 8 32 128 256 128 64 32 128 128 128 1024 256 32 64 16 32 128",
        "1024 1024 512 256 64 32 512 128 64 1024 512 16 256 32 128 1024 256 8 16 32 128 16 256 128 512 64 8 32 8 32 128 8 64 8 256 16 256 16 128 32",
        "4096 2048 1024 512 256 256 128 64 32 2048 4096 2048 1024 512 256 4096 2048 1024 512 64 128 64 32 4096 1024 1024 512 1024 512 128 256 32 128 64 4096 256 2048 32 128 1024",
        "32768 16384 8192 4096 2048 1024 512 256 32768 16384 8192 4096 2048 1024 512 256 32768 16384 8192 512 32768 4096 2048 1024 8192 512 256 4096 2048 1024 2048 256 256 2048 1024 256 256 256 8192 256",
        "16384 8192 4096 2048 1024 512 256 128 16384 8192 4096 2048 1024 512 256 128 16384 8192 4096 1024 2048 1024 512 256 256 1024 256 128 2048 2048 16384 2048 1024 512 1024 512 2048 2048 256 256",
        "8192 4096 2048 1024 512 256 128 64 8192 4096 2048 1024 512 256 128 128 64 8192 256 2048 2048 4096 2048 128 256 64 1024 1024 128 64 8192 512 512 256 64 256 256 512 128 2048",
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