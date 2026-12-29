/**
 * ACSL 2021-2022 - Contest 1 - Fibonacci Clock - Senior Division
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
 * The function accepts STRING cstr as parameter.
 */
std::string find_time(const std::string& cstr) {
    constexpr std::array<int, 5> deltas = {1, 1, 2, 3, 5};

    int hour = 0;
    int minute = 0;
    int second = 0;

    for (std::size_t i = 0; i < deltas.size(); ++i) {
        char color = cstr[i];
        if (color == 'R' || color == 'Y' || color == 'M') {
            hour += deltas[i];
        }
        if (color == 'G' || color == 'Y' || color == 'C') {
            minute += deltas[i];
        }
        if (color == 'B' || color == 'M' || color == 'C') {
            second += deltas[i];
        }
    }

    minute *= 5;
    second *= 5;

    minute += second / 60;
    second %= 60;
    hour = (hour + minute / 60) % 12;
    minute %= 60;

    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << hour << ':'
        << std::setw(2) << std::setfill('0') << minute << ':'
        << std::setw(2) << std::setfill('0') << second;
    return oss.str();
}

int main() {
    struct TestCase {
        std::string cstr;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {"RWGBG", "01:35:15"},
        {"RCMGB", "03:20:40"},
        {"BYYGR", "08:30:05"},
        {"MRGBW", "02:10:20"},
        {"YYYYY", "01:00:00"},
        {"WGBGR", "05:20:10"},
        {"CGRMY", "10:35:20"},
        {"MMMMC", "07:26:00"},
        {"CCCYY", "09:00:20"},
        {"WWWWW", "00:00:00"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = find_time(tc.cstr);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}