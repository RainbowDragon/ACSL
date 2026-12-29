#
# ACSL 2019-2020 - Contest 1 - Number Transformation - Senior Division
#

def count_prime_factors(num):
    count = 0
    if num % 2 == 0:
        count += 1
        while num % 2 == 0:
            num //= 2

    factor = 3
    while factor * factor <= num:
        if num % factor == 0:
            count += 1
            while num % factor == 0:
                num //= factor
        factor += 2

    if num > 1:
        count += 1
    return count


def transform_number(num, pos):
    s = str(num)
    pivot_idx = len(s) - pos
    pivot = int(s[pivot_idx])
    prime_factor_count = count_prime_factors(num)

    parts = []
    for i, ch in enumerate(s):
        digit = int(ch)
        if i < pivot_idx:
            parts.append(str(digit + pivot))
        elif i == pivot_idx:
            parts.append(str(prime_factor_count))
        else:
            parts.append(str(abs(digit - pivot)))

    return "".join(parts)


if __name__ == "__main__":
    test_cases = [
        (102438, 3, "546414"),
        (4329, 1, "1312113"),
        (6710, 2, "7841"),
        (16807, 1, "8131571"),
        (60098065452, 7, "1488173823436"),
        (43287, 3, "65365"),
        (72431685, 1, "12798611133"),
        (246897531573, 12, "424675311351"),
        (96783, 5, "23216"),
        (16058314729, 3, "8137121510811152"),
    ]

    for i, (num, pos, expected) in enumerate(test_cases, start=1):
        actual = transform_number(num, pos)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")