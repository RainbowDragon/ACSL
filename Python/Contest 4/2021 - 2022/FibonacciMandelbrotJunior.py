#
# ACSL 2021-2022 - Contest 4 - Fibonacci & Mandelbrot - Junior Division
#

#
# Complete the 'abs_result' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. FLOAT real_part_c
#  2. FLOAT imag_part_c
#
def abs_result(real_part_c, imag_part_c):
    c = complex(real_part_c, imag_part_c)
    z = 0j

    for iteration in range(1, 6):
        z = z * z + c
        magnitude = abs(z)
        if magnitude > 4.0:
            return f"ESCAPES {iteration}"

    return f"{abs(z):.3f}"


if __name__ == "__main__":
    inputs = [
        (0.3, -0.67),
        (2.0, -0.3),
        (-0.5, 0.56),
        (-0.62, 0.43),
        (0.0, 0.543),
        (0.45, -0.56),
        (-0.325, 0.765),
        (0.561, -0.456),
        (-0.213, 0.729),
        (-0.053, 0.0),
    ]

    expected_outputs = [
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
    ]

    for i, ((real_c, imag_c), expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = abs_result(real_c, imag_c)
        if expected == actual:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")