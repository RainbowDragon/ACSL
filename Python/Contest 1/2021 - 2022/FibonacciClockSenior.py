#
# ACSL 2021-2022 - Contest 1 - Fibonacci Clock - Senior Division
#

#
# Complete the 'find_time' function below.
#
# The function is expected to return a STRING.
# The function accepts STRING cstr as parameter.
#
def find_time(cstr):
    hour = 0
    minute = 0
    second = 0
    deltas = (1, 1, 2, 3, 5)

    for color, delta in zip(cstr, deltas):
        if color in ("R", "Y", "M"):
            hour += delta
        if color in ("G", "Y", "C"):
            minute += delta
        if color in ("B", "M", "C"):
            second += delta

    minute = minute * 5 + (second * 5) // 60
    second = (second * 5) % 60
    hour = (hour + minute // 60) % 12
    minute %= 60

    return f"{hour:02d}:{minute:02d}:{second:02d}"


if __name__ == "__main__":
    inputs = [
        "RWGBG",
        "RCMGB",
        "BYYGR",
        "MRGBW",
        "YYYYY",
        "WGBGR",
        "CGRMY",
        "MMMMC",
        "CCCYY",
        "WWWWW",
    ]

    expected_outputs = [
        "01:35:15",
        "03:20:40",
        "08:30:05",
        "02:10:20",
        "01:00:00",
        "05:20:10",
        "10:35:20",
        "07:26:00",
        "09:00:20",
        "00:00:00",
    ]

    for i, (cstr, expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = find_time(cstr)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")