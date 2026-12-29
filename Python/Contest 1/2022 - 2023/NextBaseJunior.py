#
# ACSL 2022-2023 - Contest 1 - Next Base - Junior Division
#

#
# Complete the 'find_digit_sum' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER num
#  2. INTEGER base
#  3. INTEGER start
#
def find_digit_sum(num, base, start):
    start_value = int(str(start), base)
    result = 0

    for number in range(start_value, start_value + num):
        while number > 0:
            result += number % base
            number //= base

    return result


if __name__ == "__main__":
    test_cases = [
        (15, 8, 2, 65),
        (20, 3, 12, 64),
        (25, 5, 324, 189),
        (13, 9, 1652, 212),
        (45, 2, 1111011, 170),
        (1000, 8, 10, 10948),
        (50, 4, 13, 225),
        (75, 9, 384, 876),
        (100, 6, 555, 675),
        (25, 2, 1100001110, 121),
    ]

    for i, (num, base, start, expected) in enumerate(test_cases, start=1):
        actual = find_digit_sum(num, base, start)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")