#
# ACSL 2022-2023 - Contest 1 - Next Base - Intermediate Division
#

#
# Complete the 'count_largest_digit' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER num
#  2. INTEGER base
#  3. INTEGER start
#
def count_largest_digit(num, base, start):
    start_value = int(str(start), base)
    largest_digit = base - 1
    result = 0

    for number in range(start_value, start_value + num):
        while number > 0:
            if number % base == largest_digit:
                result += 1
            number //= base

    return result


if __name__ == "__main__":
    test_cases = [
        (15, 8, 2, 2),
        (20, 3, 12, 21),
        (25, 5, 324, 24),
        (13, 9, 1652, 1),
        (45, 2, 1111011, 170),
        (1000, 8, 10, 357),
        (50, 4, 13, 34),
        (75, 9, 384, 13),
        (100, 6, 555, 31),
        (25, 2, 1100001110, 121),
    ]

    for i, (num, base, start, expected) in enumerate(test_cases, start=1):
        actual = count_largest_digit(num, base, start)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")