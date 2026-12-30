#
# ACSL 2025-2026 - Contest 2 - License Plates - Senior Division
#

def is_consecutive(s, step):
    return all(ord(s[i + 1]) - ord(s[i]) == step for i in range(len(s) - 1))


#
# Complete the 'classify_plate' function below.
#
# The function is expected to return a STRING.
# The function accepts STRING plate as parameter.
#
def classify_plate(plate):
    letters = plate[:3]
    digits = plate[3:]
    digit_vals = [int(ch) for ch in digits]

    flags = []

    # 1. Beginning or ending half of the alphabet
    if all("A" <= ch <= "M" for ch in letters):
        flags.append("B")
    elif all("N" <= ch <= "Z" for ch in letters):
        flags.append("E")

    # 2. Consecutive letters OR consecutive digits (not both)
    letters_inc = is_consecutive(letters, 1)
    letters_dec = is_consecutive(letters, -1)
    digits_inc = is_consecutive(digits, 1)
    digits_dec = is_consecutive(digits, -1)

    letters_consec = letters_inc or letters_dec
    digits_consec = digits_inc or digits_dec

    if letters_consec != digits_consec:
        if letters_inc or digits_inc:
            flags.append("I")
        else:
            flags.append("D")

    # 3. Hexadecimal letters
    if all("A" <= ch <= "F" for ch in letters):
        flags.append("H")

    # 4. Octal digits with no leading zero
    if digits[0] != "0" and all("0" <= ch <= "7" for ch in digits):
        flags.append("O")

    # 5. Palindrome
    if letters == letters[::-1] or digits == digits[::-1]:
        flags.append("P")

    # 6. Repeated letters or digits
    if len(set(letters)) < 3 or len(set(digits)) < 4:
        flags.append("R")

    # 7. Sum of any 3 digits equals the remaining digit
    total = sum(digit_vals)
    if any(total - d == d for d in digit_vals):
        flags.append("S")

    if not flags:
        return "NONE"

    return "".join(sorted(flags))


if __name__ == "__main__":
    inputs = [
        "FIB1123",
        "NPR9876",
        "DEF5470",
        "CAR2552",
        "BOB1236",
        "HAP0037",
        "FAB3278",
        "ALC4335",
        "FGH1263",
        "POP0615",
        "ABE4321",
        "VUT3456",
    ]

    expected_outputs = [
        "BOR",
        "DE",
        "BHIO",
        "OPR",
        "OPRS",
        "R",
        "BH",
        "BOR",
        "BIOS",
        "EPRS",
        "BDHO",
        "EO",
    ]

    for i, (plate, expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = classify_plate(plate)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")