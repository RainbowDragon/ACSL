/**
 * ACSL 2023-2024 - Contest 3 - ACSL Rack-O - Senior Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct Candidate {
    int score;
    std::vector<int> rack;
};

int step_downs(const std::vector<int>& rack) {
    int count = 0;
    for (std::size_t i = 1; i < rack.size(); ++i) {
        if (rack[i] < rack[i - 1]) {
            ++count;
        }
    }
    return count;
}

bool strategy_a(const std::vector<int>& rack, int cards, int card, Candidate& out) {
    const int slots = static_cast<int>(rack.size());
    const int interval = (cards % slots == 0) ? (cards / slots) : (cards / slots + 1);
    const int slot_idx = std::min(slots - 1, (card - 1) / interval);
    const int low = slot_idx * interval + 1;
    const int high = std::min(cards, (slot_idx + 1) * interval);

    const int current_val = rack[static_cast<std::size_t>(slot_idx)];
    if (low <= current_val && current_val <= high) {
        return false;
    }

    std::vector<int> candidate = rack;
    candidate[static_cast<std::size_t>(slot_idx)] = card;
    out.score = step_downs(candidate);
    out.rack = std::move(candidate);
    return true;
}

bool strategy_b(const std::vector<int>& rack, int card, Candidate& out) {
    const std::size_t slots = rack.size();
    for (std::size_t i = 0; i + 2 < slots; ++i) {
        if (rack[i] < rack[i + 1] && rack[i + 1] < rack[i + 2]) {
            continue;
        }

        bool found = false;
        int best_score = 0;
        std::vector<int> best_rack;

        for (std::size_t pos = i; pos <= i + 2; ++pos) {
            std::vector<int> candidate = rack;
            candidate[pos] = card;
            if (candidate[i] < candidate[i + 1] && candidate[i + 1] < candidate[i + 2]) {
                const int score = step_downs(candidate);
                if (!found || score < best_score) {
                    found = true;
                    best_score = score;
                    best_rack = std::move(candidate);
                }
            }
        }

        if (found) {
            out.score = best_score;
            out.rack = std::move(best_rack);
            return true;
        }
    }
    return false;
}

}  // namespace

/*
 * Complete the 'play_rack_o' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING info
 *  2. STRING rack
 *  3. STRING pile
 */
std::string play_rack_o(const std::string& info, const std::string& rack, const std::string& pile) {
    int slots = 0;
    int cards = 0;
    {
        std::istringstream iss(info);
        iss >> slots >> cards;
    }

    std::vector<int> rack_list;
    rack_list.reserve(static_cast<std::size_t>(slots));
    {
        std::istringstream iss(rack);
        int value = 0;
        while (static_cast<int>(rack_list.size()) < slots && (iss >> value)) {
            rack_list.push_back(value);
        }
    }

    int current_score = step_downs(rack_list);
    if (current_score != 0) {
        std::istringstream pile_iss(pile);
        int card = 0;
        while (pile_iss >> card) {
            Candidate cand_a;
            Candidate cand_b;
            const bool has_a = strategy_a(rack_list, cards, card, cand_a) && cand_a.score <= current_score;
            const bool has_b = strategy_b(rack_list, card, cand_b) && cand_b.score <= current_score;

            if (has_a && has_b) {
                if (cand_b.score < cand_a.score) {
                    rack_list = std::move(cand_b.rack);
                    current_score = cand_b.score;
                } else {
                    rack_list = std::move(cand_a.rack);
                    current_score = cand_a.score;
                }
            } else if (has_a) {
                rack_list = std::move(cand_a.rack);
                current_score = cand_a.score;
            } else if (has_b) {
                rack_list = std::move(cand_b.rack);
                current_score = cand_b.score;
            }

            if (current_score == 0) {
                break;
            }
        }
    }

    std::string output;
    for (std::size_t i = 0; i < rack_list.size(); ++i) {
        if (i > 0) {
            output += ' ';
        }
        output += std::to_string(rack_list[i]);
    }
    return output;
}

int main() {
    const std::array<std::array<std::string, 3>, 10> inputs = {{
        {"9 70", "40 35 30 56 32 58 44 17 45", "31 37 10 28 21 62 7 64 16 12"},
        {"15 90", "15 12 18 9 28 17 46 51 7 53 65 70 74 84 47", "45 73 3 52 54 16 21 44 87 40 68 30 37"},
        {"12 130", "20 110 30 16 84 40 91 69 75 7 81 15", "33 47 114 55 35 71 25 123 51 23 34 10 100 77 36 115"},
        {"8 100", "6 13 47 62 32 70 76 12", "3 67 80 10 39 44 2 43 90 85 21 63 4 52"},
        {"12 110", "44 35 22 25 79 100 85 69 87 3 56 28", "97 10 48 43 42 21 81 47 86 88 80 54 24 50"},
        {"9 140", "74 135 61 45 92 122 14 98 138", "105 60 66 116 5 106 97 85 18 139 96"},
        {"15 75", "27 43 24 9 70 64 3 33 30 63 11 1 25 12 35", "69 15 10 2 34 66 21 49 23 51 5 57 38 40 53"},
        {"11 85", "68 52 8 25 22 18 29 16 74 48 34", "30 43 6 77 7 28 73 9 27 54 71 79 42 49"},
        {"15 60", "2 10 13 19 20 26 30 34 39 41 47 48 52 58 60", "9 31 50 59 1"},
        {"10 75", "70 65 60 55 50 45 40 35 30 20", "44 10 15 46 23 72 3 68 53 37 52 75 39 51 18 71 73 62"},
    }};

    const std::array<std::string, 10> expected_outputs = {
        "7 10 21 31 32 37 44 62 64",
        "3 12 18 21 30 37 40 51 52 53 65 70 74 84 87",
        "10 25 30 34 35 40 47 69 75 100 114 123",
        "6 21 39 43 63 70 80 85",
        "10 35 81 86 88 24 42 80 87 97 56 28",
        "5 18 61 66 92 97 106 116 138",
        "2 43 53 9 23 64 66 10 30 49 51 57 25 34 35",
        "6 7 8 25 30 43 54 71 74 77 79",
        "2 10 13 19 20 26 30 34 39 41 47 48 52 58 60",
        "3 10 23 46 50 51 52 53 72 75",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        const std::string actual = play_rack_o(inputs[i][0], inputs[i][1], inputs[i][2]);

        if (expected_outputs[i] == actual) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected '" << expected_outputs[i] << "', got '" << actual << "'\n";
        }
    }

    return 0;
}