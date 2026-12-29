#
# ACSL 2019-2020 - Contest 1 - Number Transformation - Junior Division
#

def transform_number(num, pos, delta):
    place = 10 ** (pos - 1)
    prefix = num // (place * 10)
    digit = (num // place) % 10

    if digit < 5:
        new_digit = (digit + delta) % 10
    else:
        diff = abs(digit - delta)
        while diff > 9:
            diff //= 10
        new_digit = diff

    return (prefix * 10 + new_digit) * place


if __name__ == "__main__":
    test_cases = [
        (124987, 2, 3, 124950),
        (540670, 3, 9, 540300),
        (7145042, 2, 8, 7145020),
        (124987, 2, 523, 124950),
        (4386709, 1, 2, 4386707),
        (4318762, 4, 3, 4315000),
        (72431685, 1, 7, 72431682),
        (123456789, 7, 8, 121000000),
        (9876543210, 10, 25, 1000000000),
        (314159265358, 8, 428, 314140000000),
    ]

    for i, (num, pos, delta, expected) in enumerate(test_cases, start=1):
        actual = transform_number(num, pos, delta)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")