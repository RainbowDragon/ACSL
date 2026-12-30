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
    struct Input {
        std::string tosses1;
        std::string tosses2;
    };

    const std::array<Input, 12> inputs = {{
        {"BRAG", "BOB"},
        {"AABBOOGG", "BAROBA"},
        {"GBORABORBA", "BAAAAOORGGGB"},
        {"OORRRGRBBRRAAABB", "AAAAGRRRRGRRRBBOO"},
        {"BARROGGBBGO", "BBAAAARRRGGGOOOO"},
        {"AAAABBBOOGGGRRR", "RRBBOOOGGGAAAA"},
        {"AROBG", "BRAGGROG"},
        {"BOBBRAGROB", "BARBAGGRAB"},
        {"BBBAAAOOOGGGRRR", "BBBBBAAAAGGGOOR"},
        {"RRRRRRBBBBGGGGGGAAAO", "AAAAAAOOOOOORRRBBBBB"},
        {"BABAGORBABAGORBABAGORBABAGOR", "GORBAGORBAGORBAGORBAGORBAGORBA"},
        {"RRRGGGGBBBBAAOOOBBBAAARRBB", "BBBBAAAAOOOOBBBGGGRRRGOAGOAGO"},
    }};

    const std::array<std::string, 12> expected_outputs = {
        "15 11",
        "26 18",
        "32 31",
        "42 35",
        "40 36",
        "40 36",
        "21 14",
        "36 29",
        "50 42",
        "57 54",
        "84 84",
        "90 85",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = score_tosses(inputs[i].tosses1, inputs[i].tosses2);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}