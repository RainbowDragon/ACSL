/**
 * ACSL 2022-2023 - Contest 2 - Binary Counting - Intermediate Division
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
    while (true) {
        std::string target = get_binary_string_for_int(number);
        std::size_t first = binary_string.find(target);
        if (first == std::string::npos) {
            return number - 1;
        }
        binary_string.erase(first, target.size());

        std::size_t last = binary_string.rfind(target);
        if (last != std::string::npos) {
            binary_string.erase(last, target.size());
        }

        ++number;
    }
}

int main() {
    const std::array<std::string, 10> inputs = {
        "Roses are red.",
        "A is Alpha; B is Bravo; C is Charlie.",
        "A stitch in time saves nine.",
        "1, 2: Buckle my shoe! 3, 4: Shut the door!",
        "Is HackerRank the platform used by ACSL?",
        "The quick brown fox jumped over the lazy dogs.",
        "ACSL is 45 years old and going strong.",
        "What was the first computer programming language you learned?",
        "Supercalifragilisticexpialidocious!",
        "Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz.",
    };

    constexpr std::array<int, 10> expected_outputs = {
        12,
        20,
        14,
        22,
        27,
        29,
        27,
        30,
        20,
        26,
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