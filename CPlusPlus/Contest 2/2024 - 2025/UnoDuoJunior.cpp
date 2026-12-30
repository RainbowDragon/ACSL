/**
 * ACSL 2024-2025 - Contest 2 - Uno Duo - Junior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

bool is_matched(const std::string& card1, const std::string& card2) {
    int score = 0;
    for (std::size_t i = 0; i < 3; ++i) {
        if (card1[i] == card2[i]) {
            ++score;
        }
    }
    return score == 2;
}

/*
 * Complete the 'print_pile' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING pile
 *  2. STRING hand
 */
std::string print_pile(const std::string& pile, const std::string& hand) {
    std::vector<std::string> hand_list;
    std::istringstream iss(hand);
    std::string token;
    while (iss >> token) {
        hand_list.push_back(token);
    }

    std::vector<std::string> result_list;
    result_list.push_back(pile);

    while (true) {
        const std::string& top = result_list.back();
        bool found = false;

        for (std::size_t i = 0; i < hand_list.size(); ++i) {
            if (is_matched(top, hand_list[i])) {
                result_list.push_back(hand_list[i]);
                hand_list.erase(hand_list.begin() + static_cast<std::ptrdiff_t>(i));
                found = true;
                break;
            }
        }

        if (!found) {
            break;
        }
    }

    std::string result;
    for (std::size_t i = 0; i < result_list.size(); ++i) {
        if (i > 0) {
            result.push_back(' ');
        }
        result += result_list[i];
    }

    return result;
}

int main() {
    struct Input {
        std::string pile;
        std::string hand;
    };

    const std::array<Input, 12> inputs = {{
        {"B3O", "R3X B1T B2T R1X B3X B1X Y4O"},
        {"R4S", "R4X B4X B3X B3T G3T G1T R1O"},
        {"B1T", "G1O B1O R1T B4T G4O R4O R1X"},
        {"G3S", "R3S G1O B4X G2S Y4S G3T G3X"},
        {"Y4O", "Y1S G4S B4S G2S R1T G2X Y2T"},
        {"G2T", "Y1S G4S B4S G2S R1T G2X Y2T"},
        {"Y2S", "B2S Y1X G2S R4S G1O Y4T G2T"},
        {"R1S", "G4S B1T G1T B4S Y2X Y1S Y1T"},
        {"R2X", "Y2T Y1T G2T B4O G1X R4X B3S"},
        {"G1O", "R1O B3S G1X R3O R4O R4T B3X"},
        {"R1S", "G1S B1T G1T Y4S Y2S Y1S Y1T"},
        {"Y4O", "G1X Y1O Y1X R2X B4S B4O R1X"},
    }};

    const std::array<std::string, 12> expected_outputs = {
        "B3O B3X R3X R1X B1X B1T B2T",
        "R4S R4X B4X B3X B3T G3T G1T",
        "B1T B1O G1O G4O R4O",
        "G3S R3S",
        "Y4O",
        "G2T G2S G4S B4S",
        "Y2S B2S G2S G2T",
        "R1S Y1S Y1T B1T G1T",
        "R2X R4X",
        "G1O R1O R3O R4O R4T",
        "R1S G1S G1T B1T Y1T Y1S Y4S Y2S",
        "Y4O Y1O Y1X G1X R1X R2X",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = print_pile(inputs[i].pile, inputs[i].hand);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}