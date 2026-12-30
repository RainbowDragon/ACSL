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
    const std::array<std::string, 10> inputs = {
        "Roses are red.",
        "A is Alpha; B is Bravo; C is Charlie.",
        "A stitch in time saves nine.",
        "1, 2: Buckle my shoe! 3, 4: Shut the door!",
        "Is HackerRank the platform used by ACSL?",
        "What was the first computer programming language you learned?",
        "Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz.",
        "Knock, knock. Who is there? Hawaii. Hawaii who? I am good, Hawaii you?",
        "How do you use HackerRank to do each ACSL competition?",
        "~{w|x|y|z}",
    };

    constexpr std::array<int, 10> expected_outputs = {
        16,
        20,
        14,
        30,
        61,
        61,
        30,
        64,
        33,
        20,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        int actual = find_last_binary(inputs[i]);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}