/**
 * ACSL 2024-2025 - Contest 1 - Rings - Intermediate Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <iostream>
#include <sstream>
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
    std::istringstream iss(tosses);
    std::string toss;

    while (iss >> toss) {
        score += get_score(toss[0]);
        if (toss.size() == 2) {
            score += get_score(toss[1]) + 1;
        }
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
 *  3. STRING tosses3
 */
std::string score_tosses(const std::string& tosses1,
                         const std::string& tosses2,
                         const std::string& tosses3) {
    std::array<int, 3> scores = {get_score(tosses1), get_score(tosses2), get_score(tosses3)};
    std::sort(scores.begin(), scores.end(), std::greater<int>());
    return std::to_string(scores[0]) + " " +
           std::to_string(scores[1]) + " " +
           std::to_string(scores[2]);
}

int main() {
    struct Input {
        std::string tosses1;
        std::string tosses2;
        std::string tosses3;
    };

    const std::array<Input, 12> inputs = {{
        {"GR A B", "OB BG AO O", "R G"},
        {"A R O G B", "A A B B", "R O B"},
        {"AO OB B G A B BG GR", "R R G G AO AO BG BG B", "AO GR A B R G O BG OB"},
        {"A A A B B R O O O O", "BG BG GR GR O O O A B", "BG BG GR GR O O O B B G"},
        {"A B B O O G AO OB GR BG", "GR GR BG BG OB AO AO", "B B B G G G A A A GR AO"},
        {"GR BG OB AO A G B", "A O B AO GR GR BG O GR AO", "O O B G A A GR OB AO BG"},
        {"A R R B B B G G O", "G R A B B R A G O O", "A R B G O B G A"},
        {"AO AO BG GR BG OB OB OB AO", "BG BG BG BG AO AO AO GR OB OB", "BG GR AO AO GR BG OB OB"},
        {"B G O R A B G O O R A B G O R A B G O R A", "AO BG GR OB AO BG GR B A O BG GR OB", "B R A G B OB R A G B O G AO BG BG AO GR"},
        {"AO GR GR OB O B OB BG B G BG BG AO G R GR OB BG BG", "AO OB G R BG AO O B GR BG AO OB GR BG A GR BG AO OB GR BG", "AO OB GR BG AO OB G R BG R A G OB B AO"},
        {"AO OB GR BG A B R G O", "OB GR BG AO B R G O A", "GR BG AO OB R G O A B"},
        {"O BG GR OB OB B A GR BG BG BG OB", "O G A GR OB AO BG BG B G AO OB OB OB BG", "B B B B B B B B B B B B B B B"},
    }};

    const std::array<std::string, 12> expected_outputs = {
        "28 12 4",
        "14 14 10",
        "46 44 44",
        "54 46 28",
        "52 50 40",
        "48 47 40",
        "30 28 24",
        "80 70 60",
        "85 79 59",
        "134 127 85",
        "44 44 44",
        "101 90 90",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = score_tosses(
            inputs[i].tosses1, inputs[i].tosses2, inputs[i].tosses3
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