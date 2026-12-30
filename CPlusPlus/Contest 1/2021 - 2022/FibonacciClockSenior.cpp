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
    const std::array<std::string, 10> inputs = {
        "RWGBG",
        "RCMGB",
        "BYYGR",
        "MRGBW",
        "YYYYY",
        "WGBGR",
        "CGRMY",
        "MMMMC",
        "CCCYY",
        "WWWWW",
    };

    const std::array<std::string, 10> expected_outputs = {
        "01:35:15",
        "03:20:40",
        "08:30:05",
        "02:10:20",
        "01:00:00",
        "05:20:10",
        "10:35:20",
        "07:26:00",
        "09:00:20",
        "00:00:00",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = find_time(inputs[i]);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}