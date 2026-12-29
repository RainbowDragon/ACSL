/**
 * ACSL 2020-2021 - Contest 2 - Lex Strings - Senior Division
 */

#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

/*
 * Complete the 'rearrange_string' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING s as parameter.
 */
std::string rearrange_string(const std::string& s) {
    std::array<int, 128> char_count{};
    int max_count = 0;

    for (unsigned char ch : s) {
        if (ch < 128 && std::isalnum(ch)) {
            ++char_count[ch];
            max_count = std::max(max_count, char_count[ch]);
        }
    }

    std::vector<std::string> blocks(static_cast<std::size_t>(max_count) + 1);
    for (std::size_t i = 0; i < 128; ++i) {
        if (char_count[i] > 0) {
            blocks[static_cast<std::size_t>(char_count[i])].push_back(static_cast<char>(i));
        }
    }

    std::string result;
    bool ascending = true;

    for (int i = max_count; i > 0; --i) {
        std::string& block = blocks[static_cast<std::size_t>(i)];
        if (!block.empty()) {
            if (!result.empty()) {
                result.push_back(',');
            }
            result += std::to_string(i);
            if (!ascending) {
                std::reverse(block.begin(), block.end());
            }
            result += block;
            ascending = !ascending;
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
            "This is an Example of Sorting an interesting string",
            "6in,4ts,3aegr,2o,1ESTfhlmpx",
        },
        {
            "HackerRank.com was used for the ACSL Finals this year.",
            "5a,4se,3r,2tonkihc,1ACFHLRSdflmuwy",
        },
        {
            "The digits of PI are 3.141592653.",
            "2135ei,1tsrohgfdaTPI9642",
        },
        {
            "She sells seashells by the seashore.",
            "7es,4lh,2a,1ytrobS",
        },
        {
            "Programming languages include Java, Python, C++, Visual BASIC, Ruby, and Scratch.",
            "8a,5n,4gu,3rlic,2CPSdehmosty,1vbVRJIBA",
        },
        {
            "COVID-19 is a global pandemic and a virus that changed everything in the entire world.",
            "7ae,6ni,5t,4rhd,3gl,2vsoc,119CDIOVbmpuwy",
        },
        {
            "The Computer Science Teacher Association had a virtual Conference in 2020.",
            "9e,5nica,4or,3th,202CTsu,1vpmlfdSA",
        },
        {
            "The digits of PI are 3.14159265358979323846264778327, not rounded.",
            "53,472,345689deo,2trni1,1IPTafghsu",
        },
        {
            "Peter Piper picked a peck of pickled peppers. How many pickled peppers did Peter Piper pick?",
            "14e,13p,7i,6r,5cdk,4P,2alost,1ywnmfH",
        },
        {
            "There are 10 kinds of people: those who know binary and those who don't.",
            "8o,7e,5hn,3wtsrda,2ikp,1ylfbT10",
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