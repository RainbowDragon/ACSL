/**
 * ACSL 2019-2020 - Contest 4 - Patolli - Intermediate Division
 */

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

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

    std::array<int, 3> starts{};
    for (int& loc : starts) {
        iss >> loc;
    }

    int number_of_rolls = 0;
    iss >> number_of_rolls;

    for (int i = 0; i < number_of_rolls; ++i) {
        int roll = 0;
        iss >> roll;
        std::sort(starts.begin(), starts.end());
        markers.erase(starts[0]);
        markers.insert(starts[1]);
        markers.insert(starts[2]);
        starts[0] = move(starts[0], roll, markers);
        markers.erase(starts[1]);
        markers.erase(starts[2]);
    }

    std::vector<int> ends;
    for (int loc : starts) {
        if (loc != 52) {
            ends.push_back(loc);
        }
    }
    std::sort(ends.begin(), ends.end());

    if (ends.empty()) {
        return "GAME OVER";
    }

    std::string result;
    for (std::size_t i = 0; i < ends.size(); ++i) {
        if (i > 0) {
            result.push_back(' ');
        }
        result += std::to_string(ends[i]);
    }
    return result;
}

int main() {
    const std::array<std::string, 10> inputs = {
        "4 14 24 1 8 12 6 6 3 5 1 5 6",
        "14 28 31 10 20 24 7 6 6 5 5 6 2 4",
        "5 30 33 3 20 24 8 6 6 6 5 6 3 4 6",
        "4 11 15 2 8 20 5 5 2 5 1 6",
        "45 50 48 42 46 40 6 3 2 6 5 4 1",
        "37 41 47 35 43 48 6 5 5 6 5 4 2",
        "13 29 39 15 21 31 10 4 5 2 4 6 6 5 5 6 5",
        "43 47 40 28 30 32 10 5 3 2 6 1 5 2 6 3 2",
        "1 5 10 2 12 8 12 5 5 4 4 3 3 2 2 1 1 6 6",
        "20 25 15 30 18 24 16 6 6 4 5 2 1 6 4 2 3 6 5 4 5 3 1",
    };

    const std::array<std::string, 10> expected_outputs = {
        "13 15 18",
        "26 29 30",
        "20 23 24",
        "14 16 20",
        "44 46 47",
        "49 50",
        "34 35 36",
        "37 38 39",
        "9 11 12",
        "32 33 35",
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