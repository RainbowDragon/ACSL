#
# ACSL 2021-2022 - Contest 1 - Fibonacci Clock - Junior Division
#

#
# Complete the 'find_time' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. CHARACTER c1
#  2. CHARACTER c2
#  3. CHARACTER c3
#  4. CHARACTER c4
#  5. CHARACTER c5
#
def find_time(c1, c2, c3, c4, c5):
    hour = 0
    minute = 0
    colors = (c1, c2, c3, c4, c5)
    deltas = (1, 1, 2, 3, 5)

    for color, delta in zip(colors, deltas):
        if color in ("R", "B"):
            hour += delta
        if color in ("G", "B"):
            minute += delta

    return f"{hour:02d}:{minute * 5:02d}"


if __name__ == "__main__":
    inputs = [
        ("R", "W", "G", "B", "G"),
        ("W", "B", "B", "G", "R"),
        ("B", "G", "B", "B", "R"),
        ("W", "W", "W", "B", "B"),
        ("W", "R", "G", "G", "G"),
        ("G", "R", "W", "B", "B"),
        ("R", "B", "B", "W", "G"),
        ("W", "W", "W", "W", "W"),
        ("B", "W", "W", "G", "R"),
        ("W", "B", "B", "B", "B"),
    ]

    expected_outputs = [
        "04:50",
        "08:30",
        "11:35",
        "08:40",
        "01:50",
        "09:45",
        "04:40",
        "00:00",
        "06:20",
        "11:55",
    ]

    for i, ((c1, c2, c3, c4, c5), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = find_time(c1, c2, c3, c4, c5)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")