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
    test_cases = [
        ("MBAMMDXXMMMGGMMZ", 3, "MMMGGMMMXXABDMZ"),
        ("MHHHHJLDDHHDDD", 3, "HHHDDDHHJLM"),
        ("THETENNESSEEVOLUNTEERS", 2, "EENNSSEEHLNORSTTUV"),
        ("MISSISSIPPI", 3, "PPSSSIIIM"),
        ("BOOOKEEEPEEERR", 4, "EEEEOOORRBKP"),
        ("BOOOKEEEPEERBBBBUZZZOOKEEEEPEER", 2, "BBEEOOZZEEOOBKKPPRRU"),
        ("MASSACHUSETTSVSMISSISSIPPI", 2, "PPSSTTAACEHIIMMSSUV"),
        ("OOOOZESSPPOOOOOYYYSSSUPY", 4, "OOOOSSSYYYPPSSEPUYZ"),
        ("SHESELLSSEASHELLSANDBALLOONS", 3, "LLLOOSSAAABDEEEHHNNSSS"),
        ("HHHGGRDDCFFFGGGTTTYUIKJHHH", 1, "FGHTDGCIJKRUY"),
    ]

    for i, (s, n, expected) in enumerate(test_cases, start=1):
        actual = rearranged_string(s, n)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")