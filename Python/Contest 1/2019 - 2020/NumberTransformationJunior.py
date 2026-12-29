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
    inputs = [
        (124987, 2, 3),
        (540670, 3, 9),
        (7145042, 2, 8),
        (124987, 2, 523),
        (4386709, 1, 2),
        (4318762, 4, 3),
        (72431685, 1, 7),
        (123456789, 7, 8),
        (9876543210, 10, 25),
        (314159265358, 8, 428),
    ]

    expected_outputs = [
        124950,
        540300,
        7145020,
        124950,
        4386707,
        4315000,
        72431682,
        121000000,
        1000000000,
        314140000000,
    ]

    for i, ((num, pos, delta), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = transform_number(num, pos, delta)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")