#
# ACSL 2020-2021 - Contest 1 - Numeral Triangles - Junior Division
#

#
# Complete the 'sum_of_last_row' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER s
#  2. INTEGER d
#  3. INTEGER r
#
def sum_of_last_row(s, d, r):
    numbers_to_skip = r * (r - 1) // 2
    current = transform_to_single_digit(s + numbers_to_skip * d)
    step = transform_to_single_digit(d)

    total = 0
    for _ in range(r):
        total += current
        current = transform_to_single_digit(current + step)
    return total


def transform_to_single_digit(number):
    return (number - 1) % 9 + 1


if __name__ == "__main__":
    inputs = [
        (2, 3, 5),
        (221, 2, 4),
        (184, 231, 35),
        (71, 5, 27),
        (1, 24, 100),
        (599, 23, 43),
        (4326, 1234, 80),
        (704, 1776, 200),
        (6283, 185, 31),
        (3141, 59, 26),
    ]

    expected_outputs = [
        28,
        17,
        140,
        135,
        397,
        218,
        399,
        1003,
        154,
        126,
    ]

    for i, ((s, d, r), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = sum_of_last_row(s, d, r)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")