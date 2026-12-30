#
# ACSL 2019-2020 - Contest 2 - String Differences - Junior Division
#

VOWELS = set("AEIOU")


def delete_double_consonants(s):
    result = []
    last = ""
    for ch in s:
        if ch != last or ch in VOWELS:
            result.append(ch)
        last = ch
    return "".join(result)


def delete_vowels(s):
    if not s:
        return s
    return s[0] + "".join(ch for ch in s[1:] if ch not in VOWELS)


def remove_matching_positions(s1, s2):
    min_len = min(len(s1), len(s2))
    r1 = [c1 for c1, c2 in zip(s1, s2) if c1 != c2]
    r2 = [c2 for c1, c2 in zip(s1, s2) if c1 != c2]
    return "".join(r1) + s1[min_len:], "".join(r2) + s2[min_len:]


def string_differences(s1, s2):
    s1 = delete_vowels(delete_double_consonants(s1))
    s2 = delete_vowels(delete_double_consonants(s2))

    s1, s2 = remove_matching_positions(s1, s2)
    s1, s2 = remove_matching_positions(s1[::-1], s2[::-1])
    s1, s2 = s1[::-1], s2[::-1]

    return min(s1, s2, key=lambda s: (len(s), s))


if __name__ == "__main__":
    inputs = [
        ("MISSISSIPPI", "MISSOURI"),
        ("CATHERINE", "KATHERYNE"),
        ("CONSTITUTIONAL", "CONVENTIONAL"),
        ("COMPARTMENTALIZATION", "SEMIAUTOBIOGRAPHICAL"),
        ("PHYSICIAN", "PHARMACY"),
        ("FEEFIFOFUM", "FIDDLEDEEDEE"),
        ("MYLOLLIPOPS", "MYLARBALLOONS"),
        ("CONNECTICUTCT", "CONSTITUTIONSTATE"),
        ("MASSACHUSETTSBAYCOLONY", "MINUTEMANNATIONALHISTORICALPARK"),
        ("AMERICANCOMPUTERSCIENCELEAGUE", "NATIONALACADEMICGAMESLEAGUE"),
    ]

    expected_outputs = [
        "R",
        "C",
        "VN",
        "SBGRPHCL",
        "RMY",
        "DLDD",
        "LPP",
        "CCC",
        "SCSBYCLNY",
        "NTNLCDGM",
    ]

    for i, ((s1, s2), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = string_differences(s1, s2)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")