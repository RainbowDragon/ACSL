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
#include <utility>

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
    const std::array<std::pair<double, double>, 10> inputs = {{
        {0.3, -0.67},
        {2.0, -0.3},
        {-0.5, 0.56},
        {-0.62, 0.43},
        {0.0, 0.543},
        {0.45, -0.56},
        {-0.325, 0.765},
        {0.561, -0.456},
        {-0.213, 0.729},
        {-0.053, 0.0},
    }};

    const std::array<std::string, 10> expected_outputs = {
        "0.817",
        "ESCAPES 2",
        "0.018",
        "0.508",
        "0.574",
        "2.153",
        "1.057",
        "ESCAPES 5",
        "0.834",
        "0.050",
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        const std::string actual = abs_result(inputs[i].first, inputs[i].second);

        if (expected_outputs[i] == actual) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}