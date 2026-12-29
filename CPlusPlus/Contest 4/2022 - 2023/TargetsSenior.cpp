/**
 * ACSL 2022-2023 - Contest 4 - Targets - Senior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr std::array<int, 8> kDr = {0, -1, 0, 1, -1, -1, 1, 1};
constexpr std::array<int, 8> kDc = {-1, 0, 1, 0, -1, 1, 1, -1};

void update_board(
    std::vector<std::vector<bool>>& grid,
    int size,
    int row,
    int col,
    int direction
) {
    int sr = row;
    int sc = col;
    while (sr >= 0 && sr < size && sc >= 0 && sc < size) {
        if (grid[static_cast<std::size_t>(sr)][static_cast<std::size_t>(sc)]) {
            grid[static_cast<std::size_t>(sr)][static_cast<std::size_t>(sc)] = false;
            break;
        }
        sr += kDr[static_cast<std::size_t>(direction)];
        sc += kDc[static_cast<std::size_t>(direction)];
    }
}

}  // namespace

/*
 * Complete the 'missingArrow' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER size
 *  2. STRING targets
 *  3. STRING numbers
 *  4. STRING arrows
 */
std::string missing_arrow(
    int size,
    const std::string& targets,
    const std::string& numbers,
    const std::string& arrows
) {
    std::vector<std::vector<bool>> grid(
        static_cast<std::size_t>(size),
        std::vector<bool>(static_cast<std::size_t>(size), false)
    );

    {
        std::istringstream iss(targets);
        std::string token;
        while (iss >> token) {
            const int number = std::stoi(token);
            const int row = number / 10;
            const int col = number % 10;
            if (row >= 0 && row < size && col >= 0 && col < size) {
                grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = true;
            }
        }
    }

    std::vector<int> row_count(static_cast<std::size_t>(size), 0);
    std::vector<int> col_count(static_cast<std::size_t>(size), 0);
    for (int j = 0; j < size; ++j) {
        row_count[static_cast<std::size_t>(j)] = numbers[static_cast<std::size_t>(j)] - '0';
        col_count[static_cast<std::size_t>(j)] =
            numbers[static_cast<std::size_t>(j + size + 1)] - '0';
    }

    std::vector<std::vector<int>> board(
        static_cast<std::size_t>(size),
        std::vector<int>(static_cast<std::size_t>(size), -1)
    );

    {
        std::istringstream iss(arrows);
        std::string token;
        while (iss >> token) {
            const int r = token[0] - '0';
            const int c = token[1] - '0';
            const int d = token[2] - 'A';
            if (r >= 0 && r < size && c >= 0 && c < size) {
                board[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] = d;
            }
        }
    }

    std::vector<int> row_sum(static_cast<std::size_t>(size), 0);
    std::vector<int> col_sum(static_cast<std::size_t>(size), 0);
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            if (board[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] >= 0) {
                ++row_sum[static_cast<std::size_t>(r)];
                ++col_sum[static_cast<std::size_t>(c)];
            }
        }
    }

    int row = -1;
    int col = -1;
    for (int k = 0; k < size; ++k) {
        if (row_sum[static_cast<std::size_t>(k)] < row_count[static_cast<std::size_t>(k)]) {
            row = k;
        }
        if (col_sum[static_cast<std::size_t>(k)] < col_count[static_cast<std::size_t>(k)]) {
            col = k;
        }
    }

    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            const int d = board[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)];
            if (d >= 0) {
                update_board(grid, size, r, c, d);
            }
        }
    }

    int direction = -1;
    for (int k = 0; k < 8; ++k) {
        int sr = row;
        int sc = col;
        while (sr >= 0 && sr < size && sc >= 0 && sc < size) {
            if (grid[static_cast<std::size_t>(sr)][static_cast<std::size_t>(sc)]) {
                direction = k;
                break;
            }
            sr += kDr[static_cast<std::size_t>(k)];
            sc += kDc[static_cast<std::size_t>(k)];
        }
        if (direction != -1) {
            break;
        }
    }

    if (row == -1 || col == -1 || direction == -1) {
        return "";
    }
    return std::to_string(row) + std::to_string(col)
         + static_cast<char>(direction + 'A');
}

int main() {
    struct TestCase {
        std::string size;
        std::string targets;
        std::string numbers;
        std::string arrows;
    };

    const std::array<TestCase, 10> test_input = {{
        {"4", "02 11 20 21", "0103 1012", "13E 30B 33E"},
        {"6", "15 23 24 32 33 34 42 43 51", "401211 401211", "00G 20G 40G 53B 02G 03D 04G 35A"},
        {"6", "00 10 13 20 21 24 30 31 43 50 53", "420113 022124", "01H 02H 03H 04H 15H 14H 45A 51B 55E 52E"},
        {"6", "02 05 13 23 12 35 24 00", "011114 410111", "14F 20F 50F 53F 51F 40F 30F"},
        {"6", "01 10 23 42 53 12 04 52 00", "200232 111024", "05H 34H 35H 54E 55E 40F 45A 41B"},
        {"6", "02 04 10 13 20 33 35 40 44 55", "202204 212122", "00C 05A 22F 25D 32E 50B 51F 53E 54C"},
        {"6", "01 10 20 21 22 23 24 31 45 51", "310123 100441", "03A 04D 05H 13A 34A 43E 44E 53A 54F"},
        {"6", "11 12 13 30 35 41 42 43 45 51 52", "323102 422102", "00G 01G 02G 10G 15D 20D 22D 23G 31D 50C"},
        {"6", "11 20 22 31 32 33 40 42 44 50 51 53", "411132 231114", "00D 01D 04H 05H 15H 21D 30D 43A 45A 52A 55A"},
        {"6", "05 11 20 21 22 23 33 42 43 52 53 54", "321312 401043", "00D 02H 04H 14H 15B 24H 34H 35H 40C 50C 55A"},
    }};

    const std::array<std::string, 10> test_output = {{
        "32E", "30C", "35H", "55E", "02D",
        "34D", "50B", "55A", "41H", "30F",
    }};

    for (std::size_t i = 0; i < test_input.size(); ++i) {
        const std::string actual = missing_arrow(
            std::stoi(test_input[i].size),
            test_input[i].targets,
            test_input[i].numbers,
            test_input[i].arrows
        );
        if (actual == test_output[i]) {
            std::cout << "Test Case " << i << ": Passed!\n";
        } else {
            std::cout << "Test Case " << i << ": Failed!\n";
            std::cout << "Expected output: " << test_output[i] << '\n';
            std::cout << "Your output: " << actual << '\n';
        }
    }

    return 0;
}