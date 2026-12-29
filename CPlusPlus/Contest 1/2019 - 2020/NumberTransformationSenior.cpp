/**
 * ACSL 2019-2020 - Contest 1 - Number Transformation - Senior Division
 */

#include <array>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>

int count_prime_factors(long long num) {
    int count = 0;

    if (num % 2 == 0) {
        ++count;
        while (num % 2 == 0) {
            num /= 2;
        }
    }

    for (long long i = 3; i * i <= num; i += 2) {
        if (num % i == 0) {
            ++count;
            while (num % i == 0) {
                num /= i;
            }
        }
    }

    if (num > 1) {
        ++count;
    }

    return count;
}

std::string transform_number(long long num, int pos) {
    std::string s = std::to_string(num);
    std::size_t pivot_idx = s.size() - static_cast<std::size_t>(pos);
    int pivot = s[pivot_idx] - '0';
    int prime_factor_count = count_prime_factors(num);

    std::string result;
    for (std::size_t i = 0; i < s.size(); ++i) {
        int digit = s[i] - '0';
        if (i < pivot_idx) {
            result += std::to_string(digit + pivot);
        } else if (i == pivot_idx) {
            result += std::to_string(prime_factor_count);
        } else {
            result += std::to_string(std::abs(digit - pivot));
        }
    }

    return result;
}

int main() {
    struct TestCase {
        long long num;
        int pos;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {102438LL, 3, "546414"},
        {4329LL, 1, "1312113"},
        {6710LL, 2, "7841"},
        {16807LL, 1, "8131571"},
        {60098065452LL, 7, "1488173823436"},
        {43287LL, 3, "65365"},
        {72431685LL, 1, "12798611133"},
        {246897531573LL, 12, "424675311351"},
        {96783LL, 5, "23216"},
        {16058314729LL, 3, "8137121510811152"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = transform_number(tc.num, tc.pos);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}