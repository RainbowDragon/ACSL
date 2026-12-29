/**
 * ACSL 2022-2023 - Contest 2 - Binary Counting - Senior Division
 */

#include <algorithm>
#include <array>
#include <bitset>
#include <cstddef>
#include <iostream>
#include <string>

std::string to_base_string(int number, int base) {
    if (number == 0) {
        return "0";
    }

    std::string result;
    while (number > 0) {
        result.push_back(static_cast<char>('0' + (number % base)));
        number /= base;
    }
    std::reverse(result.begin(), result.end());
    return result;
}

int remove_sequence(std::string& text, int base) {
    int number = 0;
    while (true) {
        std::string target = to_base_string(number, base);
        std::size_t first = text.find(target);
        if (first == std::string::npos) {
            return number - 1;
        }
        text.erase(first, target.size());

        std::size_t last = text.rfind(target);
        if (last != std::string::npos) {
            text.erase(last, target.size());
        }

        ++number;
    }
}

std::string binary_to_octal(const std::string& binary) {
    if (binary.empty()) {
        return "";
    }

    std::size_t pad = (3 - (binary.size() % 3)) % 3;
    std::string padded(pad, '0');
    padded += binary;

    std::string octal;
    octal.reserve(padded.size() / 3);
    for (std::size_t i = 0; i < padded.size(); i += 3) {
        int digit = (padded[i] - '0') * 4
                  + (padded[i + 1] - '0') * 2
                  + (padded[i + 2] - '0');
        if (digit != 0 || !octal.empty()) {
            octal.push_back(static_cast<char>('0' + digit));
        }
    }

    return octal.empty() ? "0" : octal;
}

/*
 * Complete the 'find_last_octal' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING s as parameter.
 */
int find_last_octal(const std::string& s) {
    std::string binary;
    binary.reserve(s.size() * 8);

    for (unsigned char ch : s) {
        binary += std::bitset<8>(ch).to_string();
    }

    remove_sequence(binary, 2);
    std::string octal = binary_to_octal(binary);
    if (octal.empty()) {
        return -1;
    }

    return remove_sequence(octal, 8);
}

int main() {
    struct TestCase {
        std::string input;
        int expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {"Roses are red.", 4},
        {"A is for Alpha; B is for Bravo; C is for Charlie.", 9},
        {"A stitch in time saves nine.", 8},
        {"1, 2: Buckle my shoe! 3, 4: Shut the door!", 6},
        {"The quick brown fox jumped over the lazy dogs.", 5},
        {"ACSL is 45 years old and going strong.", 6},
        {"What was the first computer programming language you learned?", 9},
        {"Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz.", 9},
        {"zyxwvutsrqponmlkjihgfedcba", 2},
        {"~{w|x|y|z}", -1},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        int result = find_last_octal(tc.input);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}