/**
 * ACSL 2020-2021 - Contest 3 - Multiple Arrays - Intermediate Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

std::vector<int> parse_array(const std::string& s) {
    std::vector<int> values;
    std::istringstream iss(s);
    int value = 0;
    while (iss >> value) {
        values.push_back(value);
    }
    return values;
}

int find_smallest(
    const std::array<std::vector<int>, 3>& arrays,
    std::size_t idx
) {
    return std::min({arrays[0][idx], arrays[1][idx], arrays[2][idx]});
}

/*
 * Complete the 'sum_smallest_in_visited_cells' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING rows_cols
 *  2. STRING array1
 *  3. STRING array2
 *  4. STRING array3
 */
int sum_smallest_in_visited_cells(
    const std::string& rows_cols,
    const std::string& array1,
    const std::string& array2,
    const std::string& array3
) {
    std::istringstream dims(rows_cols);
    std::size_t rows = 0;
    std::size_t cols = 0;
    dims >> rows >> cols;

    std::array<std::vector<int>, 3> arrays = {{
        parse_array(array1),
        parse_array(array2),
        parse_array(array3),
    }};

    std::size_t r = 0;
    std::size_t c = 0;
    int result = find_smallest(arrays, r * cols + c);

    while (r + 1 < rows && c + 1 < cols) {
        int cur_max = std::numeric_limits<int>::min();
        int max_count = 0;
        std::size_t next_r = r;
        std::size_t next_c = c;

        for (std::size_t k = 0; k < 3; ++k) {
            int right_val = arrays[k][r * cols + (c + 1)];
            if (right_val > cur_max) {
                cur_max = right_val;
                max_count = 1;
                next_r = r;
                next_c = c + 1;
            } else if (right_val == cur_max) {
                ++max_count;
            }

            int down_val = arrays[k][(r + 1) * cols + c];
            if (down_val > cur_max) {
                cur_max = down_val;
                max_count = 1;
                next_r = r + 1;
                next_c = c;
            } else if (down_val == cur_max) {
                ++max_count;
            }
        }

        if (max_count == 1) {
            r = next_r;
            c = next_c;
        } else {
            ++r;
            ++c;
        }

        result += find_smallest(arrays, r * cols + c);
    }

    return result;
}

int main() {
    const std::array<std::array<std::string, 4>, 8> inputs = {{
        {
            "3 4",
            "1 2 3 4 7 7 8 9 5 6 7 8",
            "6 8 6 4 4 5 3 2 8 3 1 9",
            "3 6 7 3 4 6 2 1 3 2 5 5",
        },
        {
            "4 2",
            "31 17 24 19 15 29 22 26",
            "25 13 25 18 19 27 19 13",
            "12 15 17 18 29 16 25 20",
        },
        {
            "4 5",
            "3 1 4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4",
            "6 2 6 4 3 3 8 3 2 7 7 2 3 8 3 3 4 6 2 6",
            "5 8 3 2 3 9 7 9 8 5 3 5 6 2 9 5 1 4 1 3",
        },
        {
            "4 3",
            "3 1 4 1 5 2 2 6 5 3 5 8",
            "9 7 1 3 2 6 8 4 6 2 6 4",
            "3 2 1 3 2 1 1 2 3 1 2 3",
        },
        {
            "4 6",
            "4 8 3 7 1 6 7 6 2 4 3 3 7 5 1 0 5 8 2 0 9 5 3 2",
            "4 4 5 9 2 3 0 2 1 9 6 4 0 6 2 8 4 2 0 8 9 3 5 2",
            "6 9 5 0 3 4 8 7 5 3 4 2 1 1 7 10 6 7 9 3 1 2 3 2",
        },
        {
            "5 3",
            "31 41 59 26 53 58 97 93 23 84 62 64 33 83 27",
            "95 28 84 19 71 69 39 93 75 10 85 20 97 49 44",
            "59 23 78 61 40 62 97 20 49 98 62 80 34 83 53",
        },
        {
            "4 5",
            "-3 -1 -4 -1 -5 -9 -2 -6 -5 -3 -5 -8 -9 -7 -4 -3 -5 -3 -8 -4",
            "-6 -2 -6 -4 -3 -3 -8 -3 -2 -7 -9 -5 -2 -8 -8 -4 -4 -9 -7 -1",
            "-6 -9 -3 -9 -9 -3 -7 -5 -1 -5 -8 -2 -9 -7 -4 -9 -4 -4 -5 -9",
        },
        {
            "5 5",
            "1 2 3 4 5 6 7 8 9 10 11 12 13 12 11 10 9 8 7 8 5 4 3 2 1",
            "2 4 6 8 10 12 14 16 18 20 22 20 18 16 14 12 10 8 26 4 2 4 6 8 10",
            "1 3 5 7 9 11 13 15 17 19 21 23 25 23 21 19 17 15 13 1 9 7 5 3 1",
        },
    }};

    const std::array<int, 8> expected_outputs = {
        6,
        60,
        16,
        9,
        11,
        159,
        -49,
        63,
    };

    std::size_t passed = 0;
    for (std::size_t i = 0; i < inputs.size(); ++i) {
        int actual = sum_smallest_in_visited_cells(
            inputs[i][0], inputs[i][1], inputs[i][2], inputs[i][3]
        );

        if (expected_outputs[i] == actual) {
            ++passed;
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    std::cout << "Summary: " << passed << "/" << inputs.size() << " passed.\n";

    return 0;
}