/**
 * ACSL 2020-2021 - Contest 3 - Multiple Arrays - Junior Division
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

std::vector<int> parse_array(const std::string& list) {
    std::vector<int> values;
    std::istringstream iss(list);
    int value = 0;
    while (iss >> value) {
        values.push_back(value);
    }
    return values;
}

/*
 * Complete the 'sum_of_largest' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING list1
 *  2. STRING list2
 *  3. STRING list3
 */
int sum_of_largest(
    const std::string& list1,
    const std::string& list2,
    const std::string& list3
) {
    std::array<std::vector<int>, 3> lists = {{
        parse_array(list1),
        parse_array(list2),
        parse_array(list3),
    }};

    std::size_t max_length = 0;
    for (const auto& list : lists) {
        max_length = std::max(max_length, list.size());
    }

    int result = 0;
    for (std::size_t i = 0; i < max_length; ++i) {
        int cur_max = std::numeric_limits<int>::min();
        for (const auto& list : lists) {
            if (i < list.size()) {
                cur_max = std::max(cur_max, list[i]);
            }
        }
        result += cur_max;
    }

    return result;
}

int main() {
    struct TestCase {
        std::string list1;
        std::string list2;
        std::string list3;
        int expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {
            "6 8 1 5 2 3 5 3 7 9",
            "7 6 2 9",
            "9 3 4 6 1 8 6 4 2 8 4",
            70,
        },
        {
            "1 3 5 7 9 2 4 6 8 10",
            "5 2 6 4 8 7 9 11 14 12",
            "4 2 6 4 7 1 9 22 21 9",
            101,
        },
        {
            "5 6 7 8 9 1 2",
            "9 8 7 6 5 0 1 2 3 4",
            "8 6 4 2 1 3 5 7",
            63,
        },
        {"1", "1 2", "1 2 3", 6},
        {
            "31 41 59 26 53 58 97 93 23 84 62 64 33 83 27",
            "56 89 23 14 26 37 48 59 61 72 83 94",
            "42 35 68 79 82 91 20 51 64 97 86",
            1139,
        },
        {
            "3 1 4 1 5 9 2 6 5 3 5 8 9 7",
            "9 3 2 3 8 4 6 2 7 9 8 5 3 5 6 2 9 5 1 4 1 3",
            "6 2 8 3 1 8 5 3 0 6",
            131,
        },
        {
            "31 41 59 26 53 58 97 93 23 84 62 64 33 83 27",
            "21 32 43 54 65 76 87 98 90 70 50 30 10",
            "20 40 60 80 12 23 34 45 56 67 78 89",
            1032,
        },
        {
            "8765 4321 9012 3456 7890 321 654 987",
            "9123 5326 8975 345 789",
            "7654 6235 5798 6543 4567 32 54 1024 2048 4096",
            46946,
        },
        {
            "-5 -6 -7 -8 -9 -10 -11",
            "-1 -2 -3 -4 -12 -8 -10 -16 -14 -12 -10 -5",
            "-6 -9 -1 -2 -10 -7 -9 -21 -15 -10",
            -86,
        },
        {"1", "1", "1", 1},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        int result = sum_of_largest(tc.list1, tc.list2, tc.list3);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}