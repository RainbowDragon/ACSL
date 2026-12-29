#
# ACSL 2019-2020 - Contest 1 - Number Transformation - Intermediate Division
#

def transform_number(num, pos):
    place = 10 ** (pos - 1)
    pivot = (num // place) % 10

    result = 0
    base = 1
    index = 1

    while num > 0:
        digit = num % 10
        if index > pos:
            digit = (digit + pivot) % 10
        elif index < pos:
            digit = abs(digit - pivot)

        result += digit * base
        base *= 10
        num //= 10
        index += 1

    return result


if __name__ == "__main__":
    inputs = [
        (296351, 5),
        (762184, 3),
        (45873216, 7),
        (19750418, 6),
        (386257914, 5),
        (4318672, 4),
        (35197545, 1),
        (975318642, 9),
        (9876543210, 5),
        (314159265358, 10),
    ]

    expected_outputs = [
        193648,
        873173,
        95322341,
        86727361,
        831752441,
        2198216,
        80642095,
        924681357,
        3210941234,
        754315221114,
    ]

    for i, ((num, pos), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = transform_number(num, pos)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")