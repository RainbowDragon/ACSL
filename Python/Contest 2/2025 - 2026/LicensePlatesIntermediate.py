#
# ACSL 2025-2026 - Contest 2 - License Plates - Intermediate Division
#

import re


#
# Complete the 'verify_plate' function below.
#
# The function is expected to return a STRING.
# The function accepts STRING plate as parameter.
#
def verify_plate(plate):
    # Generic-6
    if re.fullmatch(r"\d{6}", plate):
        return "G6A"
    if re.fullmatch(r"[A-Z]{3}-(?=[A-Z0-9]{3}$)(?=.*[A-Z])(?=(?:.*\d){2}).*", plate):
        return "G6B"
    if re.fullmatch(r"[A-Z]{3}-\d{3}", plate):
        return "G6C"
    if re.fullmatch(r"\d{3}-[A-Z]{3}", plate):
        return "G6D"

    # Generic-7
    if re.fullmatch(r"\d{7}", plate):
        return "G7A"
    if re.fullmatch(r"[A-Z]{3}-(?=[A-Z0-9]{4}$)(?=.*[A-Z])(?=(?:.*\d){3}).*", plate):
        return "G7B"
    if re.fullmatch(r"\d{4}[A-Z]{3}", plate):
        return "G7C"
    if re.fullmatch(r"[A-Z]{3}\d{4}", plate):
        return "G7D"
    if re.fullmatch(r"[A-Z]{2}-\d{5}", plate):
        return "G7E"
    if (
        len(plate) == 7
        and re.fullmatch(r"[A-Z0-9]{7}", plate)
        and sum(ch.isalpha() for ch in plate) == 3
        and sum(ch.isdigit() for ch in plate) == 4
    ):
        return "G7F"

    # Vanity (V)
    if re.fullmatch(r"[A-Z0-9 -]+", plate):
        separators = plate.count("-") + plate.count(" ")
        alnum = plate.replace("-", "").replace(" ", "")
        if separators <= 1 and len(alnum) <= 7 and re.match(r"[A-Z]{2}", alnum):
            return "V"

    return "IV"


if __name__ == "__main__":
    inputs = [
        "FIB-2358",
        "ABC-3D4",
        "401-PRO",
        "7211948",
        "JFK1963",
        "CLB-EHS",
        "4256139",
        "FB-61529",
        "PAL-5W5",
        "1C9L2B9",
        "JMJC-ACSL",
        "IN-VALID",
    ]

    expected_outputs = [
        "V",
        "G6B",
        "G6D",
        "G7A",
        "G7D",
        "V",
        "G7A",
        "G7E",
        "G6B",
        "G7F",
        "IV",
        "V",
    ]

    for i, (plate, expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = verify_plate(plate)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")