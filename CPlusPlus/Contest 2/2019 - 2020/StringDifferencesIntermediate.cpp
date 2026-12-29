/**
 * ACSL 2019-2020 - Contest 2 - String Differences - Intermediate Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>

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
    struct TestCase {
        std::string s1;
        std::string s2;
        int expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {"BLAMEABLENESSES", "BLAMELESSNESSES", -35},
        {"MEZZAMINES", "RAZZMATAZZ", -5},
        {"ABBREVIATIONS", "ABBREVIATORS", -4},
        {"ABCDEFGHIJKLMNO", "ABKCLDZZHQJWWLX", -86},
        {"ABCDEFGHIJKL", "ABXEWFRRH", -52},
        {"MYARTLOLLIPOPS", "MYLARBALLOONS", 23},
        {"MASSACHUSETTSBAYCOLONY", "MINUTEMANNATIONALHISTORICALPARK", 27},
        {"LOWERMACTOWNSHIPPA", "CRANBERRYTOWNSHIPPA", 11},
        {"AMERICANCOMPUTERSCIENCELEAGUE", "NATIONALACADEMICGAMESLEAGUE", 68},
        {"ABCDEFGHIJK", "ABDCEFGKILKJMN", -9},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        int result = sameness_factor(tc.s1, tc.s2);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}