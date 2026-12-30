/**
 * ACSL 2023-2024 - Contest 3 - ACSL Rack-O - Junior Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

bool is_rack_in_order(const std::vector<int>& rack) {
    for (std::size_t k = 1; k < rack.size(); ++k) {
        if (rack[k] < rack[k - 1]) {
            return false;
        }
    }
    return true;
}

int sum_rack(const std::vector<int>& rack) {
    int total = 0;
    for (int value : rack) {
        total += value;
    }
    return total;
}

bool update_with_rule1(std::vector<int>& rack, int card) {
    for (std::size_t k = 1; k < rack.size(); ++k) {
        if (card + 1 == rack[k]) {
            rack[k - 1] = card;
            return true;
        }
    }
    return false;
}

bool update_with_rule2(std::vector<int>& rack, int card) {
    for (std::size_t k = 0; k + 1 < rack.size(); ++k) {
        if (card - 1 == rack[k]) {
            rack[k + 1] = card;
            return true;
        }
    }
    return false;
}

bool update_with_rule3(std::vector<int>& rack, int card) {
    for (std::size_t k = 1; k + 1 < rack.size(); ++k) {
        if (rack[k - 1] < card && card < rack[k + 1]) {
            if (!(rack[k - 1] < rack[k] && rack[k] < rack[k + 1])) {
                rack[k] = card;
                return true;
            }
        }
    }
    return false;
}

bool update_with_rule4(std::vector<int>& rack, int card) {
    if (rack.size() >= 2 && card < rack[1] && rack[0] > rack[1]) {
        rack[0] = card;
        return true;
    }
    return false;
}

bool update_with_rule5(std::vector<int>& rack, int card) {
    const std::size_t n = rack.size();
    if (n >= 2 && card > rack[n - 2] && rack[n - 1] < rack[n - 2]) {
        rack[n - 1] = card;
        return true;
    }
    return false;
}

}  // namespace

/*
 * Complete the 'play_rack_o' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER slots
 *  2. INTEGER cards
 *  3. STRING rack
 *  4. STRING pile
 */
int play_rack_o(int slots, int cards, const std::string& rack, const std::string& pile) {
    (void)slots;
    (void)cards;
    std::vector<int> rack_list;
    {
        std::istringstream iss(rack);
        int value = 0;
        while (iss >> value) {
            rack_list.push_back(value);
        }
    }

    if (is_rack_in_order(rack_list)) {
        return sum_rack(rack_list);
    }

    std::istringstream pile_iss(pile);
    int card = 0;
    while (pile_iss >> card) {
        const bool updated =
            update_with_rule1(rack_list, card)
            || update_with_rule2(rack_list, card)
            || update_with_rule3(rack_list, card)
            || update_with_rule4(rack_list, card)
            || update_with_rule5(rack_list, card);
        if (updated && is_rack_in_order(rack_list)) {
            return sum_rack(rack_list);
        }
    }

    return 0;
}

int main() {
    const std::array<std::array<std::string, 4>, 10> inputs = {{
        {"10", "60", "40 35 20 56 32 58 42 17 45 34", "31 44 10 28 19 46 7 37 16 2"},
        {"15", "90", "15 56 38 9 28 17 46 51 7 53 65 70 74 84 47", "45 73 52 54 16 21 44 40 68 30 20 87"},
        {"8", "100", "6 13 47 62 32 70 76 12", "3 67 80 10 39 44 2 43 40 85 21 33 4 52"},
        {"12", "110", "44 35 22 25 79 100 85 69 87 3 56 28", "97 10 48 43 42 21 81 47 86 88 94 54 24 50"},
        {"10", "80", "29 22 11 40 55 58 48 4 45 44", "24 71 50 35 61 70 33 20 61 56 34 69"},
        {"9", "140", "74 135 61 45 92 122 14 98 138", "105 60 66 116 5 106 97 85 18 139 96"},
        {"15", "70", "27 43 24 9 70 64 3 33 30 63 11 1 25 12 35", "69 15 10 2 34 66 21 49 23 51 5 57 38 40 53"},
        {"11", "80", "68 52 8 25 22 18 29 16 74 48 34", "30 43 6 7 54 73 11 27 28 71 47 42 50"},
        {"15", "60", "2 10 13 19 20 26 30 34 39 41 47 48 52 58 60", "9 31 50 59 1"},
        {"10", "75", "70 65 60 55 50 45 40 35 30 10", "44 8 15 46 23 72 3 68 53 37 75 39"},
    }};

    const std::array<int, 10> expected_outputs = {
        326,
        772,
        421,
        775,
        0,
        713,
        0,
        285,
        499,
        411,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        const int actual = play_rack_o(
            std::stoi(inputs[i][0]),
            std::stoi(inputs[i][1]),
            inputs[i][2],
            inputs[i][3]
        );

        if (expected_outputs[i] == actual) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}