/**
 * ACSL 2019-2020 - Contest 4 - Patolli - Senior Division
 */

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>

static constexpr std::array<int, 9> kStartOfTurn = {
    6, 11, 16, 21, 26, 34, 39, 44, 49
};

bool will_move_horizontal_and_vertical(int current, int next) {
    for (int start : kStartOfTurn) {
        if (current <= start && next >= start + 2) {
            return true;
        }
    }
    return false;
}

bool is_perfect_square(int number) {
    if (number <= 4) {
        return false;
    }
    int root = static_cast<int>(std::sqrt(number));
    return root * root == number;
}

bool is_prime(int number) {
    if (number < 2) {
        return false;
    }
    for (int i = 2; i * i <= number; ++i) {
        if (number % i == 0) {
            return false;
        }
    }
    return true;
}

int move(int current, int roll, const std::unordered_set<int>& markers) {
    int next = current + roll;

    if (current == 52 || next > 52 || markers.count(next) > 0) {
        return current;
    }

    if (is_prime(next)) {
        for (int i = 0; i < 6; ++i) {
            if (next + 1 > 52 || markers.count(next + 1) > 0) {
                break;
            }
            ++next;
        }
        return next;
    }

    if (is_perfect_square(next)) {
        for (int i = 0; i < 6; ++i) {
            if (next - 1 < 1 || markers.count(next - 1) > 0) {
                break;
            }
            --next;
        }
        return next;
    }

    if (will_move_horizontal_and_vertical(current, next)) {
        for (int loc = next; loc > current; --loc) {
            if (loc % roll == 0 && markers.count(loc) == 0) {
                return loc;
            }
        }
        return current;
    }

    return next;
}

std::string get_final_location(const std::string& str) {
    std::istringstream iss(str);

    std::array<int, 3> player1{};
    for (int& loc : player1) {
        iss >> loc;
    }

    std::array<int, 3> player2{};
    for (int& loc : player2) {
        iss >> loc;
    }

    int number_of_rolls = 0;
    iss >> number_of_rolls;

    for (int i = 0; i < number_of_rolls; ++i) {
        int roll = 0;
        iss >> roll;

        std::sort(player1.begin(), player1.end());
        std::sort(player2.begin(), player2.end());

        std::unordered_set<int> markers;
        for (int j = 0; j < 3; ++j) {
            if (player1[j] != 52) {
                markers.insert(player1[j]);
            }
            if (player2[j] != 52) {
                markers.insert(player2[j]);
            }
        }

        if (i % 2 == 0) {
            markers.erase(player1[0]);
            player1[0] = move(player1[0], roll, markers);
        } else {
            markers.erase(player2[0]);
            player2[0] = move(player2[0], roll, markers);
        }
    }

    int sum1 = 0;
    int sum2 = 0;
    for (int i = 0; i < 3; ++i) {
        if (player1[i] != 52) {
            sum1 += player1[i];
        }
        if (player2[i] != 52) {
            sum2 += player2[i];
        }
    }

    return std::to_string(sum1) + " " + std::to_string(sum2);
}

int main() {
    const std::array<std::string, 10> inputs = {
        "3 15 18 5 13 21 4 4 5 4 4",
        "1 11 20 3 7 16 8 3 5 6 4 6 6 6 1",
        "18 22 15 6 10 5 6 3 2 6 5 1 4",
        "12 20 15 40 35 30 5 1 2 3 4 5",
        "25 20 15 12 9 6 7 6 5 4 5 3 1 6",
        "1 9 18 3 10 17 8 3 1 6 4 6 6 5 5",
        "40 44 48 50 30 45 12 5 3 1 2 4 6 5 4 3 2 1 6",
        "38 41 48 34 42 46 10 6 6 5 1 6 3 5 1 5 2",
        "4 20 38 12 23 44 10 5 6 4 6 3 6 3 4 4 3",
        "17 34 41 15 29 39 16 6 1 5 1 4 6 2 3 5 1 5 5 5 3 3 6",
    };

    const std::array<std::string, 10> expected_outputs = {
        "49 46",
        "51 34",
        "55 37",
        "54 111",
        "71 33",
        "31 44",
        "144 138",
        "145 135",
        "85 113",
        "138 124",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        const std::string actual = get_final_location(inputs[i]);

        if (expected_outputs[i] == actual) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}