/**
 * ACSL 2019-2020 - Contest 2 - String Differences - Senior Division
 */

#include <array>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

std::string get_upper_case_string(const std::string& s) {
    std::string result;
    result.reserve(s.size());

    for (unsigned char ch : s) {
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')) {
            result.push_back(static_cast<char>(std::toupper(ch)));
        }
    }

    return result;
}

std::string get_longest_common_substring(const std::string& s1, const std::string& s2) {
    std::size_t m = s1.size();
    std::size_t n = s2.size();
    std::vector<int> dp(n + 1, 0);
    int best_len = 0;
    std::string best_sub;

    for (std::size_t i = 1; i <= m; ++i) {
        int prev = 0;
        for (std::size_t j = 1; j <= n; ++j) {
            int temp = dp[j];
            if (s1[i - 1] == s2[j - 1]) {
                dp[j] = prev + 1;
                if (dp[j] > best_len) {
                    best_len = dp[j];
                    best_sub = s1.substr(i - static_cast<std::size_t>(best_len),
                                         static_cast<std::size_t>(best_len));
                } else if (dp[j] == best_len) {
                    std::string candidate = s1.substr(i - static_cast<std::size_t>(best_len),
                                                      static_cast<std::size_t>(best_len));
                    if (candidate < best_sub) {
                        best_sub = candidate;
                    }
                }
            } else {
                dp[j] = 0;
            }
            prev = temp;
        }
    }

    return best_sub;
}

int get_difference_factor(const std::string& s1, const std::string& s2) {
    std::string common = get_longest_common_substring(s1, s2);
    std::size_t len = common.size();

    if (len == 0) {
        return 0;
    }

    std::size_t i1 = s1.find(common);
    std::size_t i2 = s2.find(common);

    int left_count = get_difference_factor(s1.substr(0, i1), s2.substr(0, i2));
    int right_count = get_difference_factor(s1.substr(i1 + len), s2.substr(i2 + len));

    return left_count + static_cast<int>(len) + right_count;
}

/*
 * Complete the 'difference_factor' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING s1
 *  2. STRING s2
 */
int difference_factor(const std::string& s1, const std::string& s2) {
    return get_difference_factor(get_upper_case_string(s1), get_upper_case_string(s2));
}

int main() {
    struct Input {
        std::string s1;
        std::string s2;
    };

    const std::array<Input, 10> inputs = {{
        {
            "I am going home now",
            "I will go home now",
        },
        {
            "The big black bear bit a big black bug",
            "The big black bug bled black blood",
        },
        {
            "Complementary angle measures sum to 90 degrees.",
            "The measures of supplementary angles add to 180 degrees.",
        },
        {
            "A Tale of Two Cities was published by Dickens in 1859.",
            "In 1839, Charles Dickens published Nicholas Nickleby.",
        },
        {
            "Connecticut is The Constitution State.",
            "Hartford is the capital of Connecticut.",
        },
        {
            "To be or not to be, that is the question.",
            "To err is human; to really foul things up requires a computer.",
        },
        {
            "The Pythagorean Theorem says that the sum of the squares of the two legs equals the square of the hypotenuse.",
            "To find a leg using the Pythagorean Theorem, take the square root of the hypotenuse squared minus the other leg squared.",
        },
        {
            "Uncle Tom's Cabin was published by Harriet Beecher Stowe in 1852.",
            "In 1876, Mark Twain published The Adventures of Tom Sawyer.",
        },
        {
            "Once upon a midnight dreary while I pondered weak and weary,",
            "Over many a quaint and curious volume of forgotten lore.",
        },
        {
            "A tutor who tooted the flute tried to tutor two tooters to toot!",
            "Is it harder to toot or to tutor two tooters to toot?",
        },
    }};

    constexpr std::array<int, 10> expected_outputs = {
        10,
        19,
        26,
        18,
        11,
        14,
        50,
        20,
        9,
        31,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        int actual = difference_factor(inputs[i].s1, inputs[i].s2);

        if (actual == expected_outputs[i]) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}