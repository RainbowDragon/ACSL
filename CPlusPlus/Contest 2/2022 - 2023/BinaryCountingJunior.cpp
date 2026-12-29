/**
 * ACSL 2022-2023 - Contest 2 - Binary Counting - Junior Division
 */

#include <algorithm>
#include <array>
#include <bitset>
#include <cstddef>
#include <iostream>
#include <string>

std::string get_binary_string_for_int(int number) {
    if (number == 0) {
        return "0";
    }

    std::string result;
    while (number > 0) {
        result.push_back((number % 2 == 0) ? '0' : '1');
        number /= 2;
    }
    std::reverse(result.begin(), result.end());
    return result;
}

/*
 * Complete the 'find_last_binary' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING s as parameter.
 */
int find_last_binary(const std::string& s) {
    std::string binary_string;
    binary_string.reserve(s.size() * 8);

    for (unsigned char ch : s) {
        binary_string += std::bitset<8>(ch).to_string();
    }

    int number = 0;
    while (binary_string.find(get_binary_string_for_int(number)) != std::string::npos) {
        ++number;
    }

    return number - 1;
}

int main() {
    struct TestCase {
        std::string input;
        int expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {"Roses are red.", 16},
        {"A is Alpha; B is Bravo; C is Charlie.", 20},
        {"A stitch in time saves nine.", 14},
        {"1, 2: Buckle my shoe! 3, 4: Shut the door!", 30},
        {"Is HackerRank the platform used by ACSL?", 61},
        {"What was the first computer programming language you learned?", 61},
        {"Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz.", 30},
        {"Knock, knock. Who is there? Hawaii. Hawaii who? I am good, Hawaii you?", 64},
        {"How do you use HackerRank to do each ACSL competition?", 33},
        {"~{w|x|y|z}", 20},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        int result = find_last_binary(tc.input);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}