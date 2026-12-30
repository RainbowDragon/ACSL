/**
 * ACSL 2024-2025 - Contest 2 - Uno Duo - Intermediate Division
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

std::vector<std::string> play_pile(
    const std::string& start_card,
    const std::vector<std::string>& hand_cards
) {
    std::vector<std::string> remaining = hand_cards;
    std::vector<std::string> pile;
    pile.push_back(start_card);

    while (true) {
        const std::string& top = pile.back();
        bool found = false;

        for (std::size_t i = 0; i < remaining.size(); ++i) {
            if (is_matched(top, remaining[i])) {
                pile.push_back(remaining[i]);
                remaining.erase(remaining.begin() + static_cast<std::ptrdiff_t>(i));
                found = true;
                break;
            }
        }

        if (!found) {
            break;
        }
    }

    return pile;
}

/*
 * Complete the 'print_pile' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING piles
 *  2. STRING hand
 */
std::string print_pile(const std::string& piles, const std::string& hand) {
    std::istringstream pss(piles);
    std::string pile1_start;
    std::string pile2_start;
    pss >> pile1_start >> pile2_start;

    std::vector<std::string> hand_cards;
    std::istringstream hss(hand);
    std::string token;
    while (hss >> token) {
        hand_cards.push_back(token);
    }

    std::vector<std::string> result1 = play_pile(pile1_start, hand_cards);
    std::vector<std::string> result2 = play_pile(pile2_start, hand_cards);

    const auto& chosen = (result1.size() >= result2.size()) ? result1 : result2;

    std::string result;
    for (std::size_t i = 0; i < chosen.size(); ++i) {
        if (i > 0) {
            result.push_back(' ');
        }
        result += chosen[i];
    }

    return result;
}

int main() {
    struct Input {
        std::string piles;
        std::string hand;
    };

    const std::array<Input, 12> inputs = {{
        {"R4S B3O", "R3X B1T B2T R1X B3X B1X Y4O"},
        {"R4S B3O", "R4X B4X B3X B3T G3T G1T R1O"},
        {"B1T B2T", "G1O B1O R1T B4T G4O R4O R1X"},
        {"G3S Y4T", "R3S G1O B4X G2S Y4S G3T G3X"},
        {"B1S Y4O", "B4O Y3O R4X B2X G2X Y3T R3S"},
        {"G2T G3X", "Y1S G4S B4S G2S R1T G2X Y2T"},
        {"R2T Y2S", "B2S B4S G2S R4S G1O Y4T G2T"},
        {"B3O R1S", "G4S B1T G1T B4S Y2X Y1S Y1T"},
        {"R2X R4T", "Y2T Y1T G2T B4O G1X R4X B3S"},
        {"G1O R1T", "R1O B3S G1X R3O R4O R4T B3X"},
        {"B3O R1S", "G4S B1T G1T B4S Y2X Y1S Y1T"},
        {"G2S Y4O", "G1X Y1O Y1X R2X B4S B4O R1X"},
    }};

    const std::array<std::string, 12> expected_outputs = {
        "B3O B3X R3X R1X B1X B1T B2T",
        "R4S R4X B4X B3X B3T G3T G1T",
        "B1T B1O G1O G4O R4O",
        "G3S R3S",
        "Y4O B4O",
        "G3X G2X G2S G4S B4S",
        "R2T G2T G2S B2S B4S R4S",
        "R1S Y1S Y1T B1T G1T",
        "R2X R4X",
        "G1O R1O R3O R4O R4T",
        "R1S Y1S Y1T B1T G1T",
        "Y4O Y1O Y1X G1X R1X R2X",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = print_pile(inputs[i].piles, inputs[i].hand);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}