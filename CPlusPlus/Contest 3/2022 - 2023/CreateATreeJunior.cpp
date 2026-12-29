/**
 * ACSL 2022-2023 - Contest 3 - Create a Tree - Junior Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

/*
 * Complete the 'create_tree' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING text as parameter.
 */
std::string create_tree(const std::string& text) {
    if (text.empty()) {
        return "";
    }

    std::vector<char> letters{text[0]};
    std::vector<int> values{0};

    for (std::size_t i = 1; i < text.size(); ++i) {
        const char ch = text[i];
        const auto it = std::lower_bound(letters.begin(), letters.end(), ch);
        const std::size_t idx = static_cast<std::size_t>(it - letters.begin());

        int depth = 0;
        if (idx == 0) {
            depth = values.front() + 1;
        } else if (idx == letters.size()) {
            depth = values.back() + 1;
        } else {
            depth = std::max(values[idx - 1], values[idx]) + 1;
        }

        letters.insert(letters.begin() + static_cast<std::ptrdiff_t>(idx), ch);
        values.insert(values.begin() + static_cast<std::ptrdiff_t>(idx), depth);
    }

    const int max_depth = *std::max_element(values.begin(), values.end());
    std::string result;
    result.reserve(text.size());

    for (int target_depth = 0; target_depth <= max_depth; ++target_depth) {
        for (std::size_t i = 0; i < letters.size(); ++i) {
            if (values[i] == target_depth) {
                result.push_back(letters[i]);
            }
        }
    }

    return result;
}

int main() {
    struct TestCase {
        std::string text;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {"PYTHONN", "PHYOTNN"},
        {"BINARYSEARCHTREE", "BAIAENCHRERYERST"},
        {"CORONAVIRUS", "CAOORNRVIUS"},
        {"FINALSFORACSL", "FAIAFNCLSLORS"},
        {"HACKERRANKPLATFORM", "HAKACKRAERTFNLPMOR"},
        {"MOTHER", "MHOETR"},
        {"ACSLCONTEST", "ACCSLTEOTNS"},
        {"SUPERCALIFRAGILISTIC", "SPUERTCLRSAIACFLGIII"},
        {"JAVAPROGRAMMING", "JAVAGPAGIORMRMN"},
        {"ABDFHKMOQTVWYZ", "ABDFHKMOQTVWYZ"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        const std::string result = create_tree(tc.text);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}