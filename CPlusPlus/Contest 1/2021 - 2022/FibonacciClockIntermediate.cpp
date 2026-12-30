/**
 * ACSL 2021-2022 - Contest 1 - Fibonacci Clock - Intermediate Division
 */

#include <array>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

/*
 * Complete the 'find_time' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. CHARACTER c1
 *  2. CHARACTER c2
 *  3. CHARACTER c3
 *  4. CHARACTER c4
 *  5. CHARACTER c5
 */
std::string find_time(char c1, char c2, char c3, char c4, char c5) {
    constexpr std::array<int, 5> deltas = {1, 1, 2, 3, 5};
    const std::array<char, 5> colors = {c1, c2, c3, c4, c5};

    int hour = 0;
    int minute = 0;

    for (std::size_t i = 0; i < colors.size(); ++i) {
        if (colors[i] == 'R' || colors[i] == 'B') {
            hour += deltas[i];
        }
        if (colors[i] == 'G' || colors[i] == 'B') {
            minute += deltas[i];
        }
    }

    minute *= 5;
    hour = (hour + minute / 60) % 12;
    minute %= 60;

    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << hour << ':'
        << std::setw(2) << std::setfill('0') << minute;
    return oss.str();
}

int main() {
    constexpr std::array<std::array<char, 5>, 10> inputs = {{
        {'R', 'W', 'G', 'B', 'G'},
        {'W', 'B', 'B', 'G', 'R'},
        {'W', 'G', 'B', 'R', 'B'},
        {'G', 'G', 'B', 'B', 'B'},
        {'W', 'R', 'G', 'G', 'G'},
        {'G', 'R', 'W', 'B', 'B'},
        {'G', 'G', 'B', 'G', 'B'},
        {'R', 'R', 'R', 'R', 'R'},
        {'G', 'G', 'G', 'G', 'G'},
        {'W', 'B', 'B', 'B', 'B'},
    }};

    const std::array<std::string, 10> expected_outputs = {
        "04:50",
        "08:30",
        "10:40",
        "11:00",
        "01:50",
        "09:45",
        "08:00",
        "00:00",
        "01:00",
        "11:55",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = find_time(
            inputs[i][0], inputs[i][1], inputs[i][2], inputs[i][3], inputs[i][4]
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