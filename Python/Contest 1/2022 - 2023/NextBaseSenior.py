#
# ACSL 2022-2023 - Contest 1 - Next Base - Senior Division
#

#
# Complete the 'find_mode_count' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER num
#  2. INTEGER base
#  3. STRING start
#
def find_mode_count(num, base, start):
    counts = [0] * base
    start_value = int(start, base)

    for number in range(start_value, start_value + num):
        while number > 0:
            counts[number % base] += 1
            number //= base

    return max(counts)


if __name__ == "__main__":
    test_cases = [
        (15, 8, "2", 9),
        (25, 2, "1111011", 105),
        (20, 12, "9AB", 14),
        (10, 16, "ABCDEF", 10),
        (1000, 2, "1", 4938),
        (50, 4, "12", 42),
        (75, 9, "384", 88),
        (500, 14, "9CBA", 336),
        (700, 11, "AAA0", 940),
        (25, 2, "110000111010", 165),
    ]

    for i, (num, base, start, expected) in enumerate(test_cases, start=1):
        actual = find_mode_count(num, base, start)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")