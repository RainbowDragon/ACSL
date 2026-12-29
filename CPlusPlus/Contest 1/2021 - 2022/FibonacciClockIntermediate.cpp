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
    struct TestCase {
        std::array<char, 5> colors;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {{'R', 'W', 'G', 'B', 'G'}, "04:50"},
        {{'W', 'B', 'B', 'G', 'R'}, "08:30"},
        {{'W', 'G', 'B', 'R', 'B'}, "10:40"},
        {{'G', 'G', 'B', 'B', 'B'}, "11:00"},
        {{'W', 'R', 'G', 'G', 'G'}, "01:50"},
        {{'G', 'R', 'W', 'B', 'B'}, "09:45"},
        {{'G', 'G', 'B', 'G', 'B'}, "08:00"},
        {{'R', 'R', 'R', 'R', 'R'}, "00:00"},
        {{'G', 'G', 'G', 'G', 'G'}, "01:00"},
        {{'W', 'B', 'B', 'B', 'B'}, "11:55"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = find_time(
            tc.colors[0], tc.colors[1], tc.colors[2], tc.colors[3], tc.colors[4]
        );

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}