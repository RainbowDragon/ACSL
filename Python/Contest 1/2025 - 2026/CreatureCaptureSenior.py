#
# ACSL 2025-2026 - Contest 1 - Creature Capture - Senior Division
#

def get_possible_cells(guess_str):
    loc_hex, dist_hex = guess_str.split()
    loc_val = int(loc_hex, 16)
    dist_val = int(dist_hex, 16)

    guess_row, guess_col = divmod(loc_val, 256)
    d1, d2 = divmod(dist_val, 256)

    offsets = (
        (d1, d2), (d1, -d2), (-d1, d2), (-d1, -d2),
        (d2, d1), (d2, -d1), (-d2, d1), (-d2, -d1),
    )

    return {
        (guess_row + dr, guess_col + dc)
        for dr, dc in offsets
        if 0 <= guess_row + dr < 256 and 0 <= guess_col + dc < 256
    }


#
# Complete the 'find_creature' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. STRING input1
#  2. STRING input2
#  3. STRING input3
#
def find_creature(input1, input2, input3):
    common = (
        get_possible_cells(input1)
        & get_possible_cells(input2)
        & get_possible_cells(input3)
    )
    row, col = next(iter(common))
    return f"({row:02X},{col:02X})"


if __name__ == "__main__":
    test_cases = [
        ("4D93 414D", "A566 997A", "F633 EAAD", "(0C,E0)"),
        ("093C A396", "D675 2A5D", "397E 7354", "(AC,D2)"),
        ("4C0D 3334", "33BB 4C7A", "EC8E 6D4D", "(7F,41)"),
        ("16FA AC24", "57FD 6B27", "63B4 5F22", "(C2,D6)"),
        ("B531 7760", "C8FA 8A69", "F543 B74E", "(3E,91)"),
        ("EF65 207B", "6F4A 6096", "43C8 8C18", "(CF,E0)"),
        ("FB2B 055A", "348E C209", "C50D 3178", "(F6,85)"),
        ("C293 4C25", "F3F5 7D87", "DA02 646C", "(76,6E)"),
        ("809D 6813", "2A9A 1210", "EED9 D64F", "(18,8A)"),
        ("DEA5 A601", "37F3 014D", "5935 2171", "(38,A6)"),
        ("BCD5 3A4F", "3E0B B87B", "3975 BD11", "(F6,86)"),
        ("DB8B 0D26", "BDDE 112D", "22FF AC4E", "(CE,B1)"),
    ]

    for i, (input1, input2, input3, expected) in enumerate(test_cases, start=1):
        actual = find_creature(input1, input2, input3)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")