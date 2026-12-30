#
# ACSL 2021-2022 - Contest 4 - Fibonacci & Mandelbrot - Senior Division
#


def build_fibonacci_set(limit):
    fibs = {1, 2}
    first, second = 1, 2
    while True:
        first, second = second, first + second
        if second > limit:
            break
        fibs.add(second)
    return fibs


def add_complex(first, second):
    return [first[0] + second[0], first[1] + second[1]]


def multiply_complex(first, second):
    real = first[0] * second[0] - first[1] * second[1]
    imag = first[0] * second[1] + first[1] * second[0]
    return [real, imag]


def abs_squared(number):
    return number[0] * number[0] + number[1] * number[1]


def round_to_thousandth(number):
    return [round(number[0], 3), round(number[1], 3)]


def step_function(number, c):
    return round_to_thousandth(add_complex(multiply_complex(number, number), c))


def get_cycle_length(real_part, imag_part):
    c = round_to_thousandth([real_part, imag_part])
    current = [0.0, 0.0]
    history = [current]

    for iteration in range(1, 502):
        current = step_function(current, c)

        if abs_squared(current) > 16.0:
            return 0

        for prev_idx, prev in enumerate(history):
            if prev[0] == current[0] and prev[1] == current[1]:
                return iteration - prev_idx

        history.append(current)

    return 0


#
# Complete the 'num_fibonacci_cycles' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. FLOAT real_part_ll
#  2. FLOAT imag_part_ll
#  3. FLOAT real_part_ur
#  4. FLOAT imag_part_ur
#  5. FLOAT incr
#
def num_fibonacci_cycles(real_part_ll, imag_part_ll, real_part_ur, imag_part_ur, incr):
    nx = round((real_part_ur - real_part_ll) / incr) + 1
    ny = round((imag_part_ur - imag_part_ll) / incr) + 1
    fibonacci_set = build_fibonacci_set(500)

    total = 0
    for x in range(nx):
        real_part = real_part_ll + incr * x
        for y in range(ny):
            imag_part = imag_part_ll + incr * y
            cycle_length = get_cycle_length(real_part, imag_part)
            if cycle_length in fibonacci_set:
                total += 1

    return total


if __name__ == "__main__":
    inputs = [
        (0.1, 0.2, 0.4, 0.35, 0.075),
        (-0.1, -0.1, 0.0, 0.1, 0.05),
        (-2.5, -1.0, -2.0, 0.0, 0.05),
        (-0.1, -0.3, -0.05, -0.2, 0.005),
        (-0.3, -0.3, 0.2, 0.2, 0.1),
        (-1.5, -1.5, 1.5, 1.5, 0.2),
        (-0.4, -0.3, 0.4, 0.3, 0.06),
        (0.175, -0.1, 0.235, 0.4, 0.006),
        (-0.2, -0.2, 0.0, 0.5, 0.02),
        (-0.375, -0.1, 0.075, 0.5, 0.025),
    ]

    expected_outputs = [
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
    ]

    for i, ((r_ll, i_ll, r_ur, i_ur, incr), expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = num_fibonacci_cycles(r_ll, i_ll, r_ur, i_ur, incr)
        if expected == actual:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")