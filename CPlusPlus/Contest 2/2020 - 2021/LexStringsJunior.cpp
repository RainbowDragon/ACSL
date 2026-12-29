/**
 * ACSL 2020-2021 - Contest 2 - Lex Strings - Junior Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>

int get_index_of_char(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    }
    if (c >= 'a' && c <= 'z') {
        return c - 'a';
    }
    return -1;
}

/*
 * Complete the 'rearrange_string' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING s as parameter.
 */
std::string rearrange_string(const std::string& s) {
    std::array<int, 26> char_count{};
    int max_count = 0;

    for (char c : s) {
        int index = get_index_of_char(c);
        if (index != -1) {
            ++char_count[static_cast<std::size_t>(index)];
            max_count = std::max(max_count, char_count[static_cast<std::size_t>(index)]);
        }
    }

    std::string result;
    char last_char = '\0';

    for (int j = 0; j < max_count; ++j) {
        for (std::size_t i = 0; i < 26; ++i) {
            if (char_count[i] > j) {
                char cur_char = static_cast<char>('a' + i);
                if (last_char != cur_char) {
                    result.push_back(cur_char);
                    last_char = cur_char;
                }
            }
        }
    }

    return result;
}

int main() {
    struct TestCase {
        std::string input;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {
            "A good sorting algorithm.",
            "adghilmnorstagiortgo",
        },
        {
            "Tennessee is the volunteer state.",
            "aehilnorstuvenstenstestete",
        },
        {
            "Einstein was a genius.",
            "aeginstuwaeinseins",
        },
        {
            "Tom Sawyer & the Mississippi River",
            "aehimoprstvwyeimprsteirsisis",
        },
        {
            "She sells seashells by the seashore.",
            "abehlorstyaehlsehlsehlseseses",
        },
        {
            "Peter Piper picked a peck of pickled peppers.",
            "acdefikloprstcdeikprceikprepepepepep",
        },
        {
            "Computer Science Teachers Association had a virtual Conference in 2020.",
            "acdefhilmnoprstuvacehinorstuaceinorstaceinorstaceinacece",
        },
        {
            "HackerRank.com was used for the ACSL Finals this past year.",
            "acdefhiklmnoprstuwyacefhiklnorstacehrstaersasasa",
        },
        {
            "Programming languages include Java, Python, C++, BASIC, and Scratch.",
            "abcdeghijlmnoprstuvyacdeghilmnoprstuacginrsacgnacna",
        },
        {
            "COVID-19 is a global pandemic and a virus that changed everything.",
            "abcdeghilmnoprstuvyacdeghilnorstvacdeghintvadeinaia",
        },
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = rearrange_string(tc.input);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}