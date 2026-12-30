/**
 * ACSL 2024-2025 - Contest 2 - Uno Duo - Senior Division
 */

#include <array>
#include <cstddef>
#include <deque>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

bool is_matched(const std::string& card1, const std::string& card2) {
    if (card1.size() == 1) {
        return card2.find(card1[0]) != std::string::npos;
    }
    if (card2.size() == 1) {
        return card1.find(card2[0]) != std::string::npos;
    }
    int score = 0;
    for (std::size_t i = 0; i < 3; ++i) {
        if (card1[i] == card2[i]) {
            ++score;
        }
    }
    return score == 2;
}

/*
 * Complete the 'print_result' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING piles
 *  2. STRING hand
 *  3. STRING draw_pile
 */
std::string print_result(
    const std::string& piles,
    const std::string& hand,
    const std::string& draw_pile
) {
    std::array<std::string, 2> pile_tops{};
    std::istringstream pss(piles);
    pss >> pile_tops[0] >> pile_tops[1];

    std::vector<std::string> hand_cards;
    std::istringstream hss(hand);
    std::string token;
    while (hss >> token) {
        hand_cards.push_back(token);
    }

    std::deque<std::string> deck;
    std::istringstream dss(draw_pile);
    while (dss >> token) {
        deck.push_back(token);
    }

    while (!hand_cards.empty()) {
        int chosen_pile = -1;
        for (std::size_t i = 0; i < hand_cards.size(); ++i) {
            if (is_matched(pile_tops[0], hand_cards[i])) {
                chosen_pile = 0;
                pile_tops[0] = hand_cards[i];
                hand_cards.erase(hand_cards.begin() + static_cast<std::ptrdiff_t>(i));
                break;
            }
            if (is_matched(pile_tops[1], hand_cards[i])) {
                chosen_pile = 1;
                pile_tops[1] = hand_cards[i];
                hand_cards.erase(hand_cards.begin() + static_cast<std::ptrdiff_t>(i));
                break;
            }
        }

        if (chosen_pile == -1) {
            break;
        }

        while (!hand_cards.empty()) {
            const std::string& top = pile_tops[static_cast<std::size_t>(chosen_pile)];
            bool found = false;
            for (std::size_t i = 0; i < hand_cards.size(); ++i) {
                if (is_matched(top, hand_cards[i])) {
                    pile_tops[static_cast<std::size_t>(chosen_pile)] = hand_cards[i];
                    hand_cards.erase(hand_cards.begin() + static_cast<std::ptrdiff_t>(i));
                    found = true;
                    break;
                }
            }
            if (!found) {
                break;
            }
        }

        while (hand_cards.size() < 7 && !deck.empty()) {
            hand_cards.push_back(deck.front());
            deck.pop_front();
        }
    }

    return std::to_string(hand_cards.size()) + " " + pile_tops[0] + " " + pile_tops[1];
}

int main() {
    struct Input {
        std::string piles;
        std::string hand;
        std::string draw_pile;
    };

    const std::array<Input, 12> inputs = {{
        {"R4S B3O", "R3X T B1T R1X B3X B1X Y4O", "B4X Y3O B4T G2X B B3T"},
        {"G4T Y2S", "B4O G4X B1O G4O R4O R1O 1", "Y2T G3T Y4O G2T Y2O"},
        {"R4T R3T", "G2S R4X B3O Y3X G3S Y3S Y4X", "B3T Y1T Y2T Y2O G2O B1T Y2S B2X B4X B2S Y1S R1O B1X B4S Y4S"},
        {"G2X Y1X", "Y2O Y4T G2T B2O B2T Y3O B3X", "B1T B3O B1X G2S B1O G1X Y3S R3S Y1S B3S"},
        {"G4O B1T", "4 B1O R4T B4T B3T B4X G1O", "G2S Y3T S R4S Y4S R Y"},
        {"G2S B1T", "Y1X Y3O G4T 1 G4O B4T Y2X", "R4T S B1S B1O R2T B3T O G1O G3O R1O R1X"},
        {"G1T B2S", "Y1T Y3T B3O B3S R3O G3S G3T", "Y1O B4T B1T Y4X B3T Y1X B1S B1X R1O"},
        {"Y4T R2S", "B2S G2T R2X R1S Y2T B1S B2T", "G4T R3S B2X Y2S B1X G3T B1T Y3T"},
        {"Y1S G3X", "R3X S B2X R2S B3X B B4O", "G4O 3 R1S R1T R3S G2X G B1T G3S B3T Y3S Y3O R1O R3O G1X R G4T Y1O"},
        {"B1X Y3T", "R4X R1X B1O R3T R3X G1X R3S", "3 R4T Y4T G2S G4T Y3O Y3X G2O G G4S R1T B4T G1O S B1T R1S B2X"},
        {"T R4X", "B Y1T B2X B1X Y2O R4O R2X", "R4T B4T R3T G1T G1X 1 R3O B3X Y Y1X Y3O Y4O G1O G4X"},
        {"B4O Y", "B3X B2X B2O Y3O G3O Y1X Y1O", "Y3T G Y4T R1T 1 Y3X R3S G3S Y1T R4O Y2T 3 R R2T B1X R2X 2 R1O B3S B1S R1X R1S Y1S G1O G4S Y2O G1S B4X Y2S R4S G4O X T B4S R2O Y4S B3O R3O S R3X 4 B2S O Y4O B B4T G2T G3T"},
    }};

    const std::array<std::string, 12> expected_outputs = {
        "3 R4S B3T",
        "1 Y2O G3T",
        "1 Y4S B3O",
        "6 B1O G1X",
        "3 G2S G1O",
        "7 B1O Y2X",
        "1 Y4X B3T",
        "6 R2X R3S",
        "2 R G1X",
        "3 Y3X G2O",
        "4 R3T B3X",
        "0 R2O G3T",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = print_result(
            inputs[i].piles, inputs[i].hand, inputs[i].draw_pile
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