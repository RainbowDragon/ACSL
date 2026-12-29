/**
 * ACSL 2025-2026 - Contest 2 - License Plates - Intermediate Division
 */

#include <array>
#include <cstddef>
#include <iostream>
#include <string>

bool is_upper_alpha(char ch) {
    return ch >= 'A' && ch <= 'Z';
}

bool is_ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool all_upper_alpha(const std::string& s) {
    for (char ch : s) {
        if (!is_upper_alpha(ch)) {
            return false;
        }
    }
    return true;
}

bool all_digits(const std::string& s) {
    for (char ch : s) {
        if (!is_ascii_digit(ch)) {
            return false;
        }
    }
    return true;
}

bool all_alnum_upper(const std::string& s) {
    for (char ch : s) {
        if (!is_upper_alpha(ch) && !is_ascii_digit(ch)) {
            return false;
        }
    }
    return true;
}

int count_letters(const std::string& s) {
    int count = 0;
    for (char ch : s) {
        if (is_upper_alpha(ch)) {
            ++count;
        }
    }
    return count;
}

int count_digits(const std::string& s) {
    int count = 0;
    for (char ch : s) {
        if (is_ascii_digit(ch)) {
            ++count;
        }
    }
    return count;
}

/*
 * Complete the 'verify_plate' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING plate as parameter.
 */
std::string verify_plate(const std::string& plate) {
    // Generic-6
    if (plate.size() == 6 && all_digits(plate)) {
        return "G6A";
    }
    if (plate.size() == 7 && plate[3] == '-' && all_upper_alpha(plate.substr(0, 3))) {
        std::string suffix = plate.substr(4);
        if (all_alnum_upper(suffix)) {
            if (count_letters(suffix) == 1 && count_digits(suffix) == 2) {
                return "G6B";
            }
            if (all_digits(suffix)) {
                return "G6C";
            }
        }
    }
    if (plate.size() == 7 && plate[3] == '-'
        && all_digits(plate.substr(0, 3)) && all_upper_alpha(plate.substr(4))) {
        return "G6D";
    }

    // Generic-7
    if (plate.size() == 7 && all_digits(plate)) {
        return "G7A";
    }
    if (plate.size() == 8 && plate[3] == '-' && all_upper_alpha(plate.substr(0, 3))) {
        std::string suffix = plate.substr(4);
        if (all_alnum_upper(suffix) && count_letters(suffix) == 1 && count_digits(suffix) == 3) {
            return "G7B";
        }
    }
    if (plate.size() == 7
        && all_digits(plate.substr(0, 4)) && all_upper_alpha(plate.substr(4))) {
        return "G7C";
    }
    if (plate.size() == 7
        && all_upper_alpha(plate.substr(0, 3)) && all_digits(plate.substr(3))) {
        return "G7D";
    }
    if (plate.size() == 8 && plate[2] == '-'
        && all_upper_alpha(plate.substr(0, 2)) && all_digits(plate.substr(3))) {
        return "G7E";
    }
    if (plate.size() == 7 && all_alnum_upper(plate)
        && count_letters(plate) == 3 && count_digits(plate) == 4) {
        return "G7F";
    }

    // Vanity (V)
    int separators = 0;
    std::string alnum;
    for (char ch : plate) {
        if (ch == '-' || ch == ' ') {
            ++separators;
        } else if (is_upper_alpha(ch) || is_ascii_digit(ch)) {
            alnum.push_back(ch);
        } else {
            return "IV";
        }
    }
    if (separators <= 1 && alnum.size() <= 7 && alnum.size() >= 2
        && is_upper_alpha(alnum[0]) && is_upper_alpha(alnum[1])) {
        return "V";
    }

    return "IV";
}

int main() {
    struct TestCase {
        std::string plate;
        std::string expected;
    };

    const std::array<TestCase, 12> test_cases = {{
        {"FIB-2358", "V"},
        {"ABC-3D4", "G6B"},
        {"401-PRO", "G6D"},
        {"7211948", "G7A"},
        {"JFK1963", "G7D"},
        {"CLB-EHS", "V"},
        {"4256139", "G7A"},
        {"FB-61529", "G7E"},
        {"PAL-5W5", "G6B"},
        {"1C9L2B9", "G7F"},
        {"JMJC-ACSL", "IV"},
        {"IN-VALID", "V"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = verify_plate(tc.plate);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}