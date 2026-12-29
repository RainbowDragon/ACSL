/**
 * ACSL 2019-2020 - Contest 1 - Number Transformation - Intermediate Division
 */

#include <array>
#include <cstddef>
#include <cstdlib>
#include <iostream>

long long transform_number(long long num, int pos) {
    long long place = 1;
    for (int i = 1; i < pos; ++i) {
        place *= 10;
    }
    int pivot = static_cast<int>((num / place) % 10);

    long long result = 0;
    long long base = 1;
    int index = 1;

    while (num > 0) {
        int digit = static_cast<int>(num % 10);
        if (index > pos) {
            digit = (digit + pivot) % 10;
        } else if (index < pos) {
            digit = std::abs(digit - pivot);
        }

        result += digit * base;
        base *= 10;
        num /= 10;
        ++index;
    }

    return result;
}

int main() {
    struct TestCase {
        long long num;
        int pos;
        long long expected;
    };

    constexpr std::array<TestCase, 10> test_cases = {{
        {296351LL, 5, 193648LL},
        {762184LL, 3, 873173LL},
        {45873216LL, 7, 95322341LL},
        {19750418LL, 6, 86727361LL},
        {386257914LL, 5, 831752441LL},
        {4318672LL, 4, 2198216LL},
        {35197545LL, 1, 80642095LL},
        {975318642LL, 9, 924681357LL},
        {9876543210LL, 5, 3210941234LL},
        {314159265358LL, 10, 754315221114LL},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        long long result = transform_number(tc.num, tc.pos);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}