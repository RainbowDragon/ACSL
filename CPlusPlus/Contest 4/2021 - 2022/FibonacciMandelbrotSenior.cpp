/**
 * ACSL 2021-2022 - Contest 4 - Fibonacci & Mandelbrot - Senior Division
 */

#include <array>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <unordered_set>
#include <utility>
#include <vector>

using ComplexPair = std::pair<double, double>;

std::unordered_set<int> build_fibonacci_set(int limit) {
    std::unordered_set<int> fibs{1, 2};
    int first = 1;
    int second = 2;
    while (true) {
        int next = first + second;
        first = second;
        second = next;
        if (second > limit) {
            break;
        }
        fibs.insert(second);
    }
    return fibs;
}

double round_to_thousandth(double value) {
    return std::round(value * 1000.0) / 1000.0;
}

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

ComplexPair step_function(const ComplexPair& number, const ComplexPair& c) {
    ComplexPair sum = add_complex(multiply_complex(number, number), c);
    return {round_to_thousandth(sum.first), round_to_thousandth(sum.second)};
}

int cycle_length_for_point(double real_c, double imag_c) {
    const ComplexPair c{round_to_thousandth(real_c), round_to_thousandth(imag_c)};
    ComplexPair current{0.0, 0.0};
    std::vector<ComplexPair> history;
    history.reserve(502);
    history.push_back(current);

    for (int iteration = 1; iteration <= 501; ++iteration) {
        current = step_function(current, c);

        if (abs_squared(current) > 16.0) {
            return 0;
        }

        for (std::size_t prev_idx = 0; prev_idx < history.size(); ++prev_idx) {
            const ComplexPair& prev = history[prev_idx];
            if (prev.first == current.first && prev.second == current.second) {
                return iteration - static_cast<int>(prev_idx);
            }
        }

        history.push_back(current);
    }

    return 0;
}

/*
 * Complete the 'num_fibonacci_cycles' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. FLOAT real_part_ll
 *  2. FLOAT imag_part_ll
 *  3. FLOAT real_part_ur
 *  4. FLOAT imag_part_ur
 *  5. FLOAT incr
 */
int num_fibonacci_cycles(
    double real_part_ll,
    double imag_part_ll,
    double real_part_ur,
    double imag_part_ur,
    double incr
) {
    const int nx = static_cast<int>(std::llround((real_part_ur - real_part_ll) / incr)) + 1;
    const int ny = static_cast<int>(std::llround((imag_part_ur - imag_part_ll) / incr)) + 1;
    const std::unordered_set<int> fib_set = build_fibonacci_set(500);

    int total = 0;
    for (int x = 0; x < nx; ++x) {
        const double real_c = real_part_ll + incr * x;
        for (int y = 0; y < ny; ++y) {
            const double imag_c = imag_part_ll + incr * y;
            const int length = cycle_length_for_point(real_c, imag_c);
            if (fib_set.find(length) != fib_set.end()) {
                ++total;
            }
        }
    }

    return total;
}

int main() {
    struct TestInput {
        double real_part_ll;
        double imag_part_ll;
        double real_part_ur;
        double imag_part_ur;
        double incr;
    };

    const std::array<TestInput, 10> inputs = {{
        {0.1, 0.2, 0.4, 0.35, 0.075},
        {-0.1, -0.1, 0.0, 0.1, 0.05},
        {-2.5, -1.0, -2.0, 0.0, 0.05},
        {-0.1, -0.3, -0.05, -0.2, 0.005},
        {-0.3, -0.3, 0.2, 0.2, 0.1},
        {-1.5, -1.5, 1.5, 1.5, 0.2},
        {-0.4, -0.3, 0.4, 0.3, 0.06},
        {0.175, -0.1, 0.235, 0.4, 0.006},
        {-0.2, -0.2, 0.0, 0.5, 0.02},
        {-0.375, -0.1, 0.075, 0.5, 0.025},
    }};

    const std::array<int, 10> expected_outputs = {
        9,
        15,
        1,
        222,
        34,
        30,
        127,
        764,
        388,
        456,
    };

    for (std::size_t i = 0; i < inputs.size(); ++i) {
        const auto& in = inputs[i];
        const int actual = num_fibonacci_cycles(
            in.real_part_ll, in.imag_part_ll, in.real_part_ur, in.imag_part_ur, in.incr
        );

        if (expected_outputs[i] == actual) {
            std::cout << "Test Case " << (i + 1) << ": Passed!\n";
        } else {
            std::cout << "Test Case " << (i + 1) << ": Failed! "
                      << "Expected " << expected_outputs[i] << ", got " << actual << '\n';
        }
    }

    return 0;
}