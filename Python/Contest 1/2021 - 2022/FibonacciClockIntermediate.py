#
# ACSL 2021-2022 - Contest 1 - Fibonacci Clock - Intermediate Division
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

    minute *= 5
    hour = (hour + minute // 60) % 12
    minute %= 60

    return f"{hour:02d}:{minute:02d}"


if __name__ == "__main__":
    inputs = [
        ("R", "W", "G", "B", "G"),
        ("W", "B", "B", "G", "R"),
        ("W", "G", "B", "R", "B"),
        ("G", "G", "B", "B", "B"),
        ("W", "R", "G", "G", "G"),
        ("G", "R", "W", "B", "B"),
        ("G", "G", "B", "G", "B"),
        ("R", "R", "R", "R", "R"),
        ("G", "G", "G", "G", "G"),
        ("W", "B", "B", "B", "B"),
    ]

    expected_outputs = [
        "04:50",
        "08:30",
        "10:40",
        "11:00",
        "01:50",
        "09:45",
        "08:00",
        "00:00",
        "01:00",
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