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
    inputs = [
        (102438, 3),
        (4329, 1),
        (6710, 2),
        (16807, 1),
        (60098065452, 7),
        (43287, 3),
        (72431685, 1),
        (246897531573, 12),
        (96783, 5),
        (16058314729, 3),
    ]

    expected_outputs = [
        "546414",
        "1312113",
        "7841",
        "8131571",
        "1488173823436",
        "65365",
        "12798611133",
        "424675311351",
        "23216",
        "8137121510811152",
    ]

    for i, ((num, pos), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = transform_number(num, pos)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")