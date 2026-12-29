/**
 * ACSL 2022-2023 - Contest 3 - Create a Tree - Intermediate Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

/*
 * Complete the 'only_left_or_right' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING text as parameter.
 */
std::string only_left_or_right(const std::string& text) {
    if (text.empty()) {
        return "NONE NONE";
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

    std::string left_only;
    std::string right_only;
    left_only.reserve(text.size());
    right_only.reserve(text.size());

    for (std::size_t i = 0; i < letters.size(); ++i) {
        const int target = values[i];

        bool has_left = false;
        std::size_t j = i;
        while (j > 0 && values[j - 1] >= target) {
            if (values[j - 1] == target + 1) {
                has_left = true;
                break;
            }
            --j;
        }

        bool has_right = false;
        j = i + 1;
        while (j < values.size() && values[j] >= target) {
            if (values[j] == target + 1) {
                has_right = true;
                break;
            }
            ++j;
        }

        if (has_left && !has_right) {
            left_only.push_back(letters[i]);
        }
        if (has_right && !has_left) {
            right_only.push_back(letters[i]);
        }
    }

    const std::string left_str = left_only.empty() ? "NONE" : left_only;
    const std::string right_str = right_only.empty() ? "NONE" : right_only;
    return left_str + " " + right_str;
}

int main() {
    struct TestCase {
        std::string text;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {"PYTHONN", "NOY H"},
        {"BINARYSEARCHTREE", "AERY CNS"},
        {"CORONAVIRUS", "NOUV NONE"},
        {"FINALSFORACSL", "FLS IOR"},
        {"HACKERRANKPLATFORM", "AR CEL"},
        {"MOTHER", "HT O"},
        {"ACSLCONTEST", "T A"},
        {"SUPERCALIFRAGILISTIC", "CIILU FG"},
        {"JAVAPROGRAMMING", "AORV NONE"},
        {"ABDFHKMOQTVWYZ", "NONE ABDFHKMOQTVWY"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        const std::string result = only_left_or_right(tc.text);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}