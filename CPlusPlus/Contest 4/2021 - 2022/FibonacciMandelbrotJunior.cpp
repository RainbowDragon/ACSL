/**
 * ACSL 2021-2022 - Contest 4 - Fibonacci & Mandelbrot - Junior Division
 */

#include <array>
#include <cmath>
#include <complex>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

/*
 * Complete the 'abs_result' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. DOUBLE real_part_c
 *  2. DOUBLE imag_part_c
 */
std::string abs_result(double real_part_c, double imag_part_c) {
    const std::complex<double> c(real_part_c, imag_part_c);
    std::complex<double> z(0.0, 0.0);

    for (int iteration = 1; iteration <= 5; ++iteration) {
        z = z * z + c;
        double magnitude = std::abs(z);
        if (magnitude > 4.0) {
            return "ESCAPES " + std::to_string(iteration);
        }
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(3) << std::abs(z);
    return oss.str();
}

int main() {
    struct TestCase {
        double real_part_c;
        double imag_part_c;
        std::string expected;
    };

    const std::array<TestCase, 10> test_cases = {{
        {0.3, -0.67, "0.817"},
        {2.0, -0.3, "ESCAPES 2"},
        {-0.5, 0.56, "0.018"},
        {-0.62, 0.43, "0.508"},
        {0.0, 0.543, "0.574"},
        {0.45, -0.56, "2.153"},
        {-0.325, 0.765, "1.057"},
        {0.561, -0.456, "ESCAPES 5"},
        {-0.213, 0.729, "0.834"},
        {-0.053, 0.0, "0.050"},
    }};

    for (std::size_t i = 0; i < test_cases.size(); ++i) {
        const auto& tc = test_cases[i];
        std::string result = abs_result(tc.real_part_c, tc.imag_part_c);

        if (result == tc.expected) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << tc.expected << ", got " << result << '\n';
        }
    }

    return 0;
}