/**
 * ACSL 2025-2026 - Contest 2 - License Plates - Junior Division
 */

#include <array>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <string>

bool is_upper_alpha(char ch) {
    return ch >= 'A' && ch <= 'Z';
}

bool is_ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_restricted_day(const std::string& day) {
    return day == "Sunday" || day == "Tuesday"
        || day == "Thursday" || day == "Saturday";
}

bool is_fortunate(const std::string& body) {
    for (std::size_t i = 0; i + 1 < body.size(); ++i) {
        if (is_upper_alpha(body[i]) && is_upper_alpha(body[i + 1])
            && std::abs(body[i + 1] - body[i]) == 1) {
            return true;
        }
    }

    for (std::size_t i = 0; i + 2 < body.size(); ++i) {
        if (is_ascii_digit(body[i])
            && is_ascii_digit(body[i + 1])
            && is_ascii_digit(body[i + 2])) {
            int d1 = body[i + 1] - body[i];
            int d2 = body[i + 2] - body[i + 1];
            if ((d1 == 1 && d2 == 1) || (d1 == -1 && d2 == -1)) {
                return true;
            }
        }
    }

    return false;
}

bool is_lucky(const std::string& body) {
    return body.find("66") != std::string::npos
        || body.find("88") != std::string::npos
        || body.find("99") != std::string::npos;
}

/*
 * Complete the 'verify_plate' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING plate
 *  2. STRING day
 */
std::string verify_plate(const std::string& plate, const std::string& day) {
    if (plate.size() < 2 || !is_upper_alpha(plate[0]) || plate[1] != '.') {
        return "invalid";
    }

    std::string body = plate.substr(2);
    for (char ch : body) {
        if (!is_upper_alpha(ch) && !is_ascii_digit(ch)) {
            return "invalid";
        }
    }

    std::string color;
    if (body.size() == 6) {
        color = "green";
    } else if (body.size() == 5 && is_ascii_digit(body.back())) {
        color = "blue";
    } else {
        return "invalid";
    }

    if (is_fortunate(body)) {
        return "fortunate";
    }
    if (is_lucky(body)) {
        return "lucky";
    }
    if (color == "blue"
        && (body.back() - '0') % 2 == 1
        && is_restricted_day(day)) {
        return "restricted";
    }

    return color;
}

int main() {
    struct Input {
        std::string plate;
        std::string day;
    };

    const std::array<Input, 12> inputs = {{
        {"F.112358", "Thursday"},
        {"C.ARLEN", "Friday"},
        {"A.M1437", "Saturday"},
        {"D.RRC888", "Sunday"},
        {"P.062825", "Monday"},
        {"Z.47786", "Tuesday"},
        {"X.44997", "Saturday"},
        {"P.31415", "Thursday"},
        {"E.F2171", "Friday"},
        {"KELVINO", "Saturday"},
        {"P.543210", "Sunday"},
        {"J.CABNYC", "Monday"},
    }};

    const std::array<std::string, 12> expected_outputs = {
        "fortunate",
        "invalid",
        "restricted",
        "lucky",
        "green",
        "blue",
        "lucky",
        "restricted",
        "blue",
        "invalid",
        "fortunate",
        "fortunate",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = verify_plate(inputs[i].plate, inputs[i].day);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}