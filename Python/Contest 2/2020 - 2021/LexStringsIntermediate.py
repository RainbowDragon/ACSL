#
# ACSL 2020-2021 - Contest 2 - Lex Strings - Intermediate Division
#

from itertools import groupby


#
# Complete the 'rearranged_string' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. STRING s
#  2. INTEGER n
#
def rearranged_string(s, n):
    blocks = ["".join(group) for _, group in groupby(s)]
    blocks.sort(key=lambda block: (-len(block), block))

    rearranged = "".join(blocks)
    return "".join("".join(group)[:n] for _, group in groupby(rearranged))


if __name__ == "__main__":
    inputs = [
        ("MBAMMDXXMMMGGMMZ", 3),
        ("MHHHHJLDDHHDDD", 3),
        ("THETENNESSEEVOLUNTEERS", 2),
        ("MISSISSIPPI", 3),
        ("BOOOKEEEPEEERR", 4),
        ("BOOOKEEEPEERBBBBUZZZOOKEEEEPEER", 2),
        ("MASSACHUSETTSVSMISSISSIPPI", 2),
        ("OOOOZESSPPOOOOOYYYSSSUPY", 4),
        ("SHESELLSSEASHELLSANDBALLOONS", 3),
        ("HHHGGRDDCFFFGGGTTTYUIKJHHH", 1),
    ]

    expected_outputs = [
        "MMMGGMMMXXABDMZ",
        "HHHDDDHHJLM",
        "EENNSSEEHLNORSTTUV",
        "PPSSSIIIM",
        "EEEEOOORRBKP",
        "BBEEOOZZEEOOBKKPPRRU",
        "PPSSTTAACEHIIMMSSUV",
        "OOOOSSSYYYPPSSEPUYZ",
        "LLLOOSSAAABDEEEHHNNSSS",
        "FGHTDGCIJKRUY",
    ]

    for i, ((s, n), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = rearranged_string(s, n)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")