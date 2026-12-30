/**
 * ACSL 2025-2026 - Contest 1 - Creature Capture - Senior Division
 */

#include <array>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>

std::unordered_set<int> get_possible_cells(const std::string& guess) {
    std::istringstream iss(guess);
    std::string loc_hex;
    std::string dist_hex;
    iss >> loc_hex >> dist_hex;

    int loc_val = std::stoi(loc_hex, nullptr, 16);
    int dist_val = std::stoi(dist_hex, nullptr, 16);

    int guess_row = loc_val / 256;
    int guess_col = loc_val % 256;
    int d1 = dist_val / 256;
    int d2 = dist_val % 256;

    const std::array<std::array<int, 2>, 8> offsets = {{
        {d1, d2}, {d1, -d2}, {-d1, d2}, {-d1, -d2},
        {d2, d1}, {d2, -d1}, {-d2, d1}, {-d2, -d1},
    }};

    std::unordered_set<int> cells;
    for (const auto& [dr, dc] : offsets) {
        int row = guess_row + dr;
        int col = guess_col + dc;
        if (row >= 0 && row < 256 && col >= 0 && col < 256) {
            cells.insert(row * 256 + col);
        }
    }
    return cells;
}

/*
 * Complete the 'find_creature' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING input1
 *  2. STRING input2
 *  3. STRING input3
 */
std::string find_creature(
    const std::string& input1,
    const std::string& input2,
    const std::string& input3
) {
    auto cells1 = get_possible_cells(input1);
    auto cells2 = get_possible_cells(input2);
    auto cells3 = get_possible_cells(input3);

    int result_cell = 0;
    for (int cell : cells1) {
        if (cells2.count(cell) > 0 && cells3.count(cell) > 0) {
            result_cell = cell;
            break;
        }
    }

    std::ostringstream oss;
    oss << '('
        << std::uppercase << std::hex
        << std::setw(2) << std::setfill('0') << (result_cell / 256)
        << ','
        << std::setw(2) << std::setfill('0') << (result_cell % 256)
        << ')';
    return oss.str();
}

int main() {
    struct Input {
        std::string input1;
        std::string input2;
        std::string input3;
    };

    const std::array<Input, 12> inputs = {{
        {"4D93 414D", "A566 997A", "F633 EAAD"},
        {"093C A396", "D675 2A5D", "397E 7354"},
        {"4C0D 3334", "33BB 4C7A", "EC8E 6D4D"},
        {"16FA AC24", "57FD 6B27", "63B4 5F22"},
        {"B531 7760", "C8FA 8A69", "F543 B74E"},
        {"EF65 207B", "6F4A 6096", "43C8 8C18"},
        {"FB2B 055A", "348E C209", "C50D 3178"},
        {"C293 4C25", "F3F5 7D87", "DA02 646C"},
        {"809D 6813", "2A9A 1210", "EED9 D64F"},
        {"DEA5 A601", "37F3 014D", "5935 2171"},
        {"BCD5 3A4F", "3E0B B87B", "3975 BD11"},
        {"DB8B 0D26", "BDDE 112D", "22FF AC4E"},
    }};

    const std::array<std::string, 12> expected_outputs = {
        "(0C,E0)",
        "(AC,D2)",
        "(7F,41)",
        "(C2,D6)",
        "(3E,91)",
        "(CF,E0)",
        "(F6,85)",
        "(76,6E)",
        "(18,8A)",
        "(38,A6)",
        "(F6,86)",
        "(CE,B1)",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = find_creature(
            inputs[i].input1, inputs[i].input2, inputs[i].input3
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