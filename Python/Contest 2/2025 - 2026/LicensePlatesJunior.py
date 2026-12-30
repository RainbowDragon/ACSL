#
# ACSL 2025-2026 - Contest 2 - License Plates - Junior Division
#

RESTRICTED_DAYS = {"Sunday", "Tuesday", "Thursday", "Saturday"}


def is_upper_alpha(ch):
    return "A" <= ch <= "Z"


def is_ascii_digit(ch):
    return "0" <= ch <= "9"


def is_fortunate(body):
    for i in range(len(body) - 1):
        if is_upper_alpha(body[i]) and is_upper_alpha(body[i + 1]):
            if abs(ord(body[i + 1]) - ord(body[i])) == 1:
                return True

    for i in range(len(body) - 2):
        if (
            is_ascii_digit(body[i])
            and is_ascii_digit(body[i + 1])
            and is_ascii_digit(body[i + 2])
        ):
            d1 = ord(body[i + 1]) - ord(body[i])
            d2 = ord(body[i + 2]) - ord(body[i + 1])
            if (d1 == 1 and d2 == 1) or (d1 == -1 and d2 == -1):
                return True

    return False


def is_lucky(body):
    return "66" in body or "88" in body or "99" in body


#
# Complete the 'verify_plate' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. STRING plate
#  2. STRING day
#
def verify_plate(plate, day):
    if len(plate) < 2 or not is_upper_alpha(plate[0]) or plate[1] != ".":
        return "invalid"

    body = plate[2:]
    if not all(is_upper_alpha(ch) or is_ascii_digit(ch) for ch in body):
        return "invalid"

    if len(body) == 6:
        color = "green"
    elif len(body) == 5 and is_ascii_digit(body[-1]):
        color = "blue"
    else:
        return "invalid"

    if is_fortunate(body):
        return "fortunate"
    if is_lucky(body):
        return "lucky"
    if color == "blue" and int(body[-1]) % 2 == 1 and day in RESTRICTED_DAYS:
        return "restricted"

    return color


if __name__ == "__main__":
    inputs = [
        ("F.112358", "Thursday"),
        ("C.ARLEN", "Friday"),
        ("A.M1437", "Saturday"),
        ("D.RRC888", "Sunday"),
        ("P.062825", "Monday"),
        ("Z.47786", "Tuesday"),
        ("X.44997", "Saturday"),
        ("P.31415", "Thursday"),
        ("E.F2171", "Friday"),
        ("KELVINO", "Saturday"),
        ("P.543210", "Sunday"),
        ("J.CABNYC", "Monday"),
    ]

    expected_outputs = [
        "fortunate",
        "invalid",
        "restricted",
        "lucky",
        "green",
        "blue",
        "lucky",
        "restricted",
        "blue",
        "invalid",
        "fortunate",
        "fortunate",
    ]

    for i, ((plate, day), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = verify_plate(plate, day)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")