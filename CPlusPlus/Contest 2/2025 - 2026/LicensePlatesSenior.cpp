/**
 * ACSL 2025-2026 - Contest 2 - License Plates - Senior Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_set>

bool is_consecutive(const std::string& s, int step) {
    for (std::size_t i = 0; i + 1 < s.size(); ++i) {
        if (static_cast<int>(s[i + 1]) - static_cast<int>(s[i]) != step) {
            return false;
        }
    }
    return true;
}

bool is_palindrome(const std::string& s) {
    std::size_t left = 0;
    std::size_t right = s.size() - 1;
    while (left < right) {
        if (s[left] != s[right]) {
            return false;
        }
        ++left;
        --right;
    }
    return true;
}

bool has_repeats(const std::string& s) {
    std::unordered_set<char> seen;
    for (char ch : s) {
        if (!seen.insert(ch).second) {
            return true;
        }
    }
    return false;
}

bool all_in_range(const std::string& s, char low, char high) {
    for (char ch : s) {
        if (ch < low || ch > high) {
            return false;
        }
    }
    return true;
}

/*
 * Complete the 'classify_plate' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING plate as parameter.
 */
std::string classify_plate(const std::string& plate) {
    std::string letters = plate.substr(0, 3);
    std::string digits = plate.substr(3);

    std::string flags;

    // 1. Beginning or ending half of the alphabet
    if (all_in_range(letters, 'A', 'M')) {
        flags.push_back('B');
    } else if (all_in_range(letters, 'N', 'Z')) {
        flags.push_back('E');
    }

    // 2. Consecutive letters OR consecutive digits (not both)
    bool letters_inc = is_consecutive(letters, 1);
    bool letters_dec = is_consecutive(letters, -1);
    bool digits_inc = is_consecutive(digits, 1);
    bool digits_dec = is_consecutive(digits, -1);

    bool letters_consec = letters_inc || letters_dec;
    bool digits_consec = digits_inc || digits_dec;

    if (letters_consec != digits_consec) {
        flags.push_back((letters_inc || digits_inc) ? 'I' : 'D');
    }

    // 3. Hexadecimal letters
    if (all_in_range(letters, 'A', 'F')) {
        flags.push_back('H');
    }

    // 4. Octal digits with no leading zero
    if (digits[0] != '0' && all_in_range(digits, '0', '7')) {
        flags.push_back('O');
    }

    // 5. Palindrome
    if (is_palindrome(letters) || is_palindrome(digits)) {
        flags.push_back('P');
    }

    // 6. Repeated letters or digits
    if (has_repeats(letters) || has_repeats(digits)) {
        flags.push_back('R');
    }

    // 7. Sum of any 3 digits equals the remaining digit
    int total = 0;
    for (char ch : digits) {
        total += ch - '0';
    }
    for (char ch : digits) {
        int d = ch - '0';
        if (total - d == d) {
            flags.push_back('S');
            break;
        }
    }

    if (flags.empty()) {
        return "NONE";
    }

    std::sort(flags.begin(), flags.end());
    return flags;
}

int main() {
    const std::array<std::string, 12> inputs = {
        "FIB1123",
        "NPR9876",
        "DEF5470",
        "CAR2552",
        "BOB1236",
        "HAP0037",
        "FAB3278",
        "ALC4335",
        "FGH1263",
        "POP0615",
        "ABE4321",
        "VUT3456",
    };

    const std::array<std::string, 12> expected_outputs = {
        "BOR",
        "DE",
        "BHIO",
        "OPR",
        "OPRS",
        "R",
        "BH",
        "BOR",
        "BIOS",
        "EPRS",
        "BDHO",
        "EO",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = classify_plate(inputs[i]);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}