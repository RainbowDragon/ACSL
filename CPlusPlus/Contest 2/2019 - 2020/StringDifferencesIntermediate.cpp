/**
 * ACSL 2019-2020 - Contest 2 - String Differences - Intermediate Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>

/*
 * Complete the 'sameness_factor' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING s1
 *  2. STRING s2
 */
int sameness_factor(std::string s1, std::string s2) {
    bool done = false;

    while (!done) {
        done = true;

        std::string next_s1;
        std::string next_s2;
        std::size_t len = std::min(s1.size(), s2.size());
        next_s1.reserve(s1.size());
        next_s2.reserve(s2.size());

        for (std::size_t i = 0; i < len; ++i) {
            if (s1[i] != s2[i]) {
                next_s1.push_back(s1[i]);
                next_s2.push_back(s2[i]);
            } else {
                done = false;
            }
        }

        s1 = next_s1 + s1.substr(len);
        s2 = next_s2 + s2.substr(len);

        if (!done) {
            continue;
        }

        len = std::min(s1.size(), s2.size());
        for (std::size_t i = 0; i < len; ++i) {
            if (i + 1 < s2.size() && s1[i] == s2[i + 1]) {
                s2.erase(i, 1);
                done = false;
                break;
            }
            if (i + 1 < s1.size() && s1[i + 1] == s2[i]) {
                s1.erase(i, 1);
                done = false;
                break;
            }
        }
    }

    int result = 0;
    std::size_t len = std::min(s1.size(), s2.size());
    for (std::size_t i = 0; i < len; ++i) {
        result += static_cast<int>(s1[i]) - static_cast<int>(s2[i]);
    }
    result += static_cast<int>(std::abs(
        static_cast<long long>(s1.size()) - static_cast<long long>(s2.size())
    ));

    return result;
}

int main() {
    struct Input {
        std::string s1;
        std::string s2;
    };

    const std::array<Input, 10> inputs = {{
        {"BLAMEABLENESSES", "BLAMELESSNESSES"},
        {"MEZZAMINES", "RAZZMATAZZ"},
        {"ABBREVIATIONS", "ABBREVIATORS"},
        {"ABCDEFGHIJKLMNO", "ABKCLDZZHQJWWLX"},
        {"ABCDEFGHIJKL", "ABXEWFRRH"},
        {"MYARTLOLLIPOPS", "MYLARBALLOONS"},
        {"MASSACHUSETTSBAYCOLONY", "MINUTEMANNATIONALHISTORICALPARK"},
        {"LOWERMACTOWNSHIPPA", "CRANBERRYTOWNSHIPPA"},
        {"AMERICANCOMPUTERSCIENCELEAGUE", "NATIONALACADEMICGAMESLEAGUE"},
        {"ABCDEFGHIJK", "ABDCEFGKILKJMN"},
    }};

    constexpr std::array<int, 10> expected_outputs = {
        -35,
        -5,
        -4,
        -86,
        -52,
        23,
        27,
        11,
        68,
        -9,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        int actual = sameness_factor(inputs[i].s1, inputs[i].s2);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}