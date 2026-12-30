/**
 * ACSL 2020-2021 - Contest 2 - Lex Strings - Intermediate Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

bool compare_pair(const std::pair<char, int>& a, const std::pair<char, int>& b) {
    if (a.second == b.second) {
        return a.first < b.first;
    }
    return a.second > b.second;
}

/*
 * Complete the 'rearrange_string' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING s
 *  2. INTEGER n
 */
std::string rearrange_string(const std::string& s, int n) {
    std::vector<std::pair<char, int>> blocks;
    char last_char = '\0';
    int count = 0;

    for (std::size_t i = 0; i < s.size(); ++i) {
        count = (s[i] == last_char) ? count + 1 : 1;

        if (i + 1 == s.size() || s[i] != s[i + 1]) {
            blocks.emplace_back(s[i], count);
        }
        last_char = s[i];
    }

    std::sort(blocks.begin(), blocks.end(), compare_pair);

    std::string result;
    result.reserve(s.size());
    last_char = '\0';
    int remaining = n;

    for (const auto& [ch, block_count] : blocks) {
        if (ch != last_char) {
            remaining = n;
        }
        int append_count = std::min(remaining, block_count);
        result.append(static_cast<std::size_t>(append_count), ch);
        last_char = ch;
        remaining -= append_count;
    }

    return result;
}

int main() {
    struct Input {
        std::string s;
        int n;
    };

    const std::array<Input, 10> inputs = {{
        {"MBAMMDXXMMMGGMMZ", 3},
        {"MHHHHJLDDHHDDD", 3},
        {"THETENNESSEEVOLUNTEERS", 2},
        {"MISSISSIPPI", 3},
        {"BOOOKEEEPEEERR", 4},
        {"BOOOKEEEPEERBBBBUZZZOOKEEEEPEER", 2},
        {"MASSACHUSETTSVSMISSISSIPPI", 2},
        {"OOOOZESSPPOOOOOYYYSSSUPY", 4},
        {"SHESELLSSEASHELLSANDBALLOONS", 3},
        {"HHHGGRDDCFFFGGGTTTYUIKJHHH", 1},
    }};

    const std::array<std::string, 10> expected_outputs = {
        "MMMGGMMMXXABDMZ",
        "HHHDDDHHJLM",
        "EENNSSEEHLNORSTTUV",
        "PPSSSIIIM",
        "EEEEOOORRBKP",
        "BBEEOOZZEEOOBKKPPRRU",
        "PPSSTTAACEHIIMMSSUV",
        "OOOOSSSYYYPPSSEPUYZ",
        "LLLOOSSAAABDEEEHHNNSSS",
        "FGHTDGCIJKRUY",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = rearrange_string(inputs[i].s, inputs[i].n);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}