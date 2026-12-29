/**
 * ACSL 2021-2022 - Contest 4 - Fibonacci & Mandelbrot - Intermediate Division
 */

#include <array>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using ComplexPair = std::pair<double, double>;

ComplexPair add_complex(const ComplexPair& first, const ComplexPair& second) {
    return {first.first + second.first, first.second + second.second};
}

ComplexPair multiply_complex(const ComplexPair& first, const ComplexPair& second) {
    double real = first.first * second.first - first.second * second.second;
    double imag = first.first * second.second + first.second * second.first;
    return {real, imag};
}

double abs_squared(const ComplexPair& number) {
    return number.first * number.first + number.second * number.second;
}

double round_to_hundredth(double value) {
    return std::round(value * 100.0) / 100.0;
}

ComplexPair round_complex_to_hundredth(const ComplexPair& number) {
    return {round_to_hundredth(number.first), round_to_hundredth(number.second)};
}

ComplexPair step_function(const ComplexPair& number, const ComplexPair& c) {
    ComplexPair squared = round_complex_to_hundredth(multiply_complex(number, number));
    return round_complex_to_hundredth(add_complex(squared, c));
}

/*
 * Complete the 'cycle_length' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. FLOAT real_part_c
 *  2. FLOAT imag_part_c
 */
std::string cycle_length(double real_part_c, double imag_part_c) {
    const ComplexPair c{real_part_c, imag_part_c};
    ComplexPair current{0.0, 0.0};
    std::vector<ComplexPair> history;
    history.reserve(502);
    history.push_back(current);

    for (int iteration = 1; iteration <= 501; ++iteration) {
        current = step_function(current, c);

        if (abs_squared(current) > 16.0) {
            return "ESCAPES " + std::to_string(iteration);
        }

        for (std::size_t prev_idx = 0; prev_idx < history.size(); ++prev_idx) {
            const ComplexPair& prev = history[prev_idx];
            if (prev.first == current.first && prev.second == current.second) {
                return std::to_string(iteration - static_cast<int>(prev_idx));
            }
        }

        history.push_back(current);
    }

    return "";
}

int main() {
    struct TestCase {
        double real_part_c;
        double imag_part_c;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {-0.1, 0.75, "3"},
        {2.0, -0.3, "ESCAPES 2"},
        {-0.5, 0.56, "5"},
        {-1.21, -0.32, "8"},
        {0.01, -0.64, "13"},
        {-0.52, 0.57, "5"},
        {-1.07, -0.2, "8"},
        {-1.04, -0.28, "21"},
        {0.33, 0.77, "ESCAPES 6"},
        {0.26, -0.02, "1"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = cycle_length(tc.real_part_c, tc.imag_part_c);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}