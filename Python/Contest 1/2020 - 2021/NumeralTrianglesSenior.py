#
# ACSL 2020-2021 - Contest 1 - Numeral Triangles - Senior Division
#

#
# Complete the 'sum_of_last_row' function below.
#
# The function is expected to return a CHARACTER.
# The function accepts following parameters:
#  1. STRING s
#  2. STRING d
#  3. INTEGER r
#
def sum_of_last_row(s, d, r):
    start = int(s, 16) % 15
    delta = int(d, 16) % 15
    skipped = (r * (r - 1) // 2) % 15

    first_in_row = (start + delta * skipped) % 15
    total = (r % 15 * first_in_row + delta * skipped) % 15
    return f"{total or 15:X}"


if __name__ == "__main__":
    inputs = [
        ("A", "9", 5),
        ("ABC", "F", 4),
        ("BAD", "50", 10),
        ("FED", "ABC", 25),
        ("184", "231", 35),
        ("ABE", "CAB", 40),
        ("31415", "92653", 60),
        ("DEAF", "BED", 72),
        ("BAD", "DAD", 100),
        ("704", "1776", 244),
    ]

    expected_outputs = [
        "5",
        "C",
        "A",
        "F",
        "5",
        "5",
        "F",
        "3",
        "A",
        "E",
    ]

    for i, ((s, d, r), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = sum_of_last_row(s, d, r)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")