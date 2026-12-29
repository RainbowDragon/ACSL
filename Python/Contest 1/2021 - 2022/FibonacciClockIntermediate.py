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
    test_cases = [
        ("R", "W", "G", "B", "G", "04:50"),
        ("W", "B", "B", "G", "R", "08:30"),
        ("W", "G", "B", "R", "B", "10:40"),
        ("G", "G", "B", "B", "B", "11:00"),
        ("W", "R", "G", "G", "G", "01:50"),
        ("G", "R", "W", "B", "B", "09:45"),
        ("G", "G", "B", "G", "B", "08:00"),
        ("R", "R", "R", "R", "R", "00:00"),
        ("G", "G", "G", "G", "G", "01:00"),
        ("W", "B", "B", "B", "B", "11:55"),
    ]

    for i, (c1, c2, c3, c4, c5, expected) in enumerate(test_cases, start=1):
        actual = find_time(c1, c2, c3, c4, c5)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")