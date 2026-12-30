/**
 * ACSL 2019-2020 - Contest 2 - String Differences - Junior Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

bool is_vowel(char ch) {
    return ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U';
}

std::string delete_double_consonants(const std::string& s) {
    std::string result;
    result.reserve(s.size());

    char last = '\0';
    for (char ch : s) {
        if (ch != last || is_vowel(ch)) {
            result.push_back(ch);
        }
        last = ch;
    }

    return result;
}

std::string delete_vowels(const std::string& s) {
    if (s.empty()) {
        return s;
    }

    std::string result;
    result.reserve(s.size());
    result.push_back(s[0]);

    for (std::size_t i = 1; i < s.size(); ++i) {
        if (!is_vowel(s[i])) {
            result.push_back(s[i]);
        }
    }

    return result;
}

std::pair<std::string, std::string> remove_matching_positions(
    const std::string& s1,
    const std::string& s2
) {
    std::size_t min_len = std::min(s1.size(), s2.size());
    std::string r1;
    std::string r2;
    r1.reserve(s1.size());
    r2.reserve(s2.size());

    for (std::size_t i = 0; i < min_len; ++i) {
        if (s1[i] != s2[i]) {
            r1.push_back(s1[i]);
            r2.push_back(s2[i]);
        }
    }

    r1 += s1.substr(min_len);
    r2 += s2.substr(min_len);
    return {r1, r2};
}

/*
 * Complete the 'string_differences' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING input1
 *  2. STRING input2
 */
std::string string_differences(const std::string& input1, const std::string& input2) {
    std::string s1 = delete_vowels(delete_double_consonants(input1));
    std::string s2 = delete_vowels(delete_double_consonants(input2));

    auto [l1, l2] = remove_matching_positions(s1, s2);
    std::reverse(l1.begin(), l1.end());
    std::reverse(l2.begin(), l2.end());

    auto [r1, r2] = remove_matching_positions(l1, l2);
    std::reverse(r1.begin(), r1.end());
    std::reverse(r2.begin(), r2.end());

    if (r1.size() != r2.size()) {
        return r1.size() < r2.size() ? r1 : r2;
    }
    return r1 < r2 ? r1 : r2;
}

int main() {
    struct Input {
        std::string s1;
        std::string s2;
    };

    const std::array<Input, 10> inputs = {{
        {"MISSISSIPPI", "MISSOURI"},
        {"CATHERINE", "KATHERYNE"},
        {"CONSTITUTIONAL", "CONVENTIONAL"},
        {"COMPARTMENTALIZATION", "SEMIAUTOBIOGRAPHICAL"},
        {"PHYSICIAN", "PHARMACY"},
        {"FEEFIFOFUM", "FIDDLEDEEDEE"},
        {"MYLOLLIPOPS", "MYLARBALLOONS"},
        {"CONNECTICUTCT", "CONSTITUTIONSTATE"},
        {"MASSACHUSETTSBAYCOLONY", "MINUTEMANNATIONALHISTORICALPARK"},
        {"AMERICANCOMPUTERSCIENCELEAGUE", "NATIONALACADEMICGAMESLEAGUE"},
    }};

    const std::array<std::string, 10> expected_outputs = {
        "R",
        "C",
        "VN",
        "SBGRPHCL",
        "RMY",
        "DLDD",
        "LPP",
        "CCC",
        "SCSBYCLNY",
        "NTNLCDGM",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        std::string actual = string_differences(inputs[i].s1, inputs[i].s2);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}