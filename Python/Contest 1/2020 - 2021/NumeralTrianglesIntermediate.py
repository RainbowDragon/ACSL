#
# ACSL 2020-2021 - Contest 1 - Numeral Triangles - Intermediate Division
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
    start_number = oct_to_decimal(s)
    delta = oct_to_decimal(d)
    current = start_number + delta * numbers_to_skip

    result = 0
    for _ in range(r):
        result += sum_of_oct_digit(current)
        current += delta
    return result


def oct_to_decimal(oct_number):
    number = 0
    base = 1
    while oct_number > 0:
        digit = oct_number % 10
        number += digit * base
        base *= 8
        oct_number //= 10
    return number


def sum_of_oct_digit(number):
    digit_sum = 0
    while number > 0:
        digit_sum += number % 8
        number //= 8
    return digit_sum


if __name__ == "__main__":
    inputs = [
        (2, 3, 5),
        (221, 2, 4),
        (1, 4, 20),
        (10, 10, 10),
        (3245, 5, 11),
        (4567, 7, 65),
        (3141, 5, 26),
        (765, 43, 21),
        (704, 1776, 20),
        (77, 7, 100),
    ]

    expected_outputs = [
        36,
        38,
        230,
        99,
        178,
        1038,
        429,
        329,
        374,
        1547,
    ]

    for i, ((s, d, r), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = sum_of_last_row(s, d, r)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")