/**
 * ACSL 2019-2020 - Contest 1 - Number Transformation - Junior Division
 */

#include <array>
#include <cstddef>
#include <cstdlib>
#include <iostream>

long long transform_number(long long num, int pos, int delta) {
    long long place = 1;
    for (int i = 1; i < pos; ++i) {
        place *= 10;
    }

    long long prefix = num / (place * 10);
    int digit = static_cast<int>((num / place) % 10);
    int new_digit = 0;

    if (digit < 5) {
        new_digit = (digit + delta) % 10;
    } else {
        int diff = std::abs(digit - delta);
        while (diff > 9) {
            diff /= 10;
        }
        new_digit = diff;
    }

    return (prefix * 10 + new_digit) * place;
}

int main() {
    struct TestCase {
        long long num;
        int pos;
        int delta;
        long long expected;
    };

    constexpr std::array<TestCase, 10> test_cases = {{
        {124987LL, 2, 3, 124950LL},
        {540670LL, 3, 9, 540300LL},
        {7145042LL, 2, 8, 7145020LL},
        {124987LL, 2, 523, 124950LL},
        {4386709LL, 1, 2, 4386707LL},
        {4318762LL, 4, 3, 4315000LL},
        {72431685LL, 1, 7, 72431682LL},
        {123456789LL, 7, 8, 121000000LL},
        {9876543210LL, 10, 25, 1000000000LL},
        {314159265358LL, 8, 428, 314140000000LL},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        long long result = transform_number(tc.num, tc.pos, tc.delta);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}