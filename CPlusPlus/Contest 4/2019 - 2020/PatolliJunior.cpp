/**
 * ACSL 2019-2020 - Contest 4 - Patolli - Junior Division
 */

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
    std::unordered_set<int> markers;
    for (int i = 0; i < 3; ++i) {
        int marker = 0;
        iss >> marker;
        markers.insert(marker);
    }

    int current = 0;
    int number_of_rolls = 0;
    iss >> current >> number_of_rolls;

    for (int i = 0; i < number_of_rolls; ++i) {
        int roll = 0;
        iss >> roll;
        current = move(current, roll, markers);
    }

    return current == 52 ? "GAME OVER" : std::to_string(current);
}

int main() {
    const std::array<std::string, 10> inputs = {
        "4 6 8 1 5 6 3 5 1 1",
        "10 24 32 8 4 4 4 3 5",
        "10 22 32 8 7 4 4 3 5 5 5 6",
        "17 20 27 16 7 3 5 4 6 5 1 4",
        "43 46 50 40 5 3 1 2 4 4",
        "25 27 49 22 7 2 2 6 6 5 3 6",
        "50 41 38 45 9 4 2 5 3 1 6 4 3 1",
        "21 26 30 19 6 6 4 6 1 2 3",
        "5 14 18 2 7 2 5 4 5 2 1 6",
        "10 17 20 9 12 4 5 3 1 6 2 3 3 5 4 1 6",
    };

    const std::array<std::string, 10> expected_outputs = {
        "17",
        "23",
        "33",
        "34",
        "GAME OVER",
        "42",
        "GAME OVER",
        "27",
        "15",
        "48",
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