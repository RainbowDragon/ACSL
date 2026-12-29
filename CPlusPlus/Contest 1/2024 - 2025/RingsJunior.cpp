/**
 * ACSL 2024-2025 - Contest 1 - Rings - Junior Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>

int get_score(char toss) {
    switch (toss) {
        case 'A':
        case 'R':
            return 1;
        case 'O':
        case 'G':
            return 3;
        case 'B':
            return 6;
        default:
            return 0;
    }
}

int get_score(const std::string& tosses) {
    int score = 0;
    for (char toss : tosses) {
        score += get_score(toss);
    }
    return score;
}

/*
 * Complete the 'score_tosses' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING tosses1
 *  2. STRING tosses2
 */
std::string score_tosses(const std::string& tosses1, const std::string& tosses2) {
    int score1 = get_score(tosses1);
    int score2 = get_score(tosses2);
    return std::to_string(std::max(score1, score2)) + " " +
           std::to_string(std::min(score1, score2));
}

int main() {
    struct TestCase {
        std::string tosses1;
        std::string tosses2;
        std::string expected;
    };

    const std::array<TestCase, 12> test_cases = {{
        {"BRAG", "BOB", "15 11"},
        {"AABBOOGG", "BAROBA", "26 18"},
        {"GBORABORBA", "BAAAAOORGGGB", "32 31"},
        {"OORRRGRBBRRAAABB", "AAAAGRRRRGRRRBBOO", "42 35"},
        {"BARROGGBBGO", "BBAAAARRRGGGOOOO", "40 36"},
        {"AAAABBBOOGGGRRR", "RRBBOOOGGGAAAA", "40 36"},
        {"AROBG", "BRAGGROG", "21 14"},
        {"BOBBRAGROB", "BARBAGGRAB", "36 29"},
        {"BBBAAAOOOGGGRRR", "BBBBBAAAAGGGOOR", "50 42"},
        {"RRRRRRBBBBGGGGGGAAAO", "AAAAAAOOOOOORRRBBBBB", "57 54"},
        {"BABAGORBABAGORBABAGORBABAGOR", "GORBAGORBAGORBAGORBAGORBAGORBA", "84 84"},
        {"RRRGGGGBBBBAAOOOBBBAAARRBB", "BBBBAAAAOOOOBBBGGGRRRGOAGOAGO", "90 85"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = score_tosses(tc.tosses1, tc.tosses2);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}