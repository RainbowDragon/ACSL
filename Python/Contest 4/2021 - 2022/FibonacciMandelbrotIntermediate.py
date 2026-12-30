#
# ACSL 2021-2022 - Contest 4 - Fibonacci & Mandelbrot - Intermediate Division
#


def add_complex(first, second):
    return [first[0] + second[0], first[1] + second[1]]


def multiply_complex(first, second):
    real = first[0] * second[0] - first[1] * second[1]
    imag = first[0] * second[1] + first[1] * second[0]
    return [real, imag]


def abs_squared(number):
    return number[0] * number[0] + number[1] * number[1]


def round_to_hundredth(number):
    return [round(number[0], 2), round(number[1], 2)]


def step_function(number, c):
    squared = round_to_hundredth(multiply_complex(number, number))
    return round_to_hundredth(add_complex(squared, c))


#
# Complete the 'cycle_length' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. FLOAT real_part_c
#  2. FLOAT imag_part_c
#
def cycle_length(real_part_c, imag_part_c):
    c = [real_part_c, imag_part_c]
    current = [0.0, 0.0]
    history = [current]

    for iteration in range(1, 502):
        current = step_function(current, c)

        if abs_squared(current) > 16.0:
            return f"ESCAPES {iteration}"

        for prev_idx, prev in enumerate(history):
            if prev[0] == current[0] and prev[1] == current[1]:
                return str(iteration - prev_idx)

        history.append(current)

    return ""


if __name__ == "__main__":
    inputs = [
        (-0.1, 0.75),
        (2.0, -0.3),
        (-0.5, 0.56),
        (-1.21, -0.32),
        (0.01, -0.64),
        (-0.52, 0.57),
        (-1.07, -0.2),
        (-1.04, -0.28),
        (0.33, 0.77),
        (0.26, -0.02),
    ]

    expected_outputs = [
        "3",
        "ESCAPES 2",
        "5",
        "8",
        "13",
        "5",
        "8",
        "21",
        "ESCAPES 6",
        "1",
    ]

    for i, ((real_c, imag_c), expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = cycle_length(real_c, imag_c)
        if expected == actual:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")