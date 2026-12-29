#
# ACSL 2025-2026 - Contest 1 - Creature Capture - Intermediate Division
#

#
# Complete the 'find_creature' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. STRING guess
#  2. STRING distance
#
def find_creature(guess, distance):
    guess_row, guess_col = divmod(int(guess, 16), 16)
    dist = int(distance, 16)

    min_cell = 256
    max_cell = -1

    for dr in range(-dist, dist + 1):
        row = guess_row + dr
        if not (0 <= row < 16):
            continue
        dc = dist - abs(dr)
        for col in (guess_col - dc, guess_col + dc):
            if 0 <= col < 16:
                cell = row * 16 + col
                min_cell = min(min_cell, cell)
                max_cell = max(max_cell, cell)

    return f"{min_cell:02X} {max_cell:02X}"


if __name__ == "__main__":
    test_cases = [
        ("C6", "4", "86 F7"),
        ("3D", "5", "0B 8D"),
        ("0F", "3", "0C 3F"),
        ("88", "6", "28 E8"),
        ("61", "7", "00 D1"),
        ("45", "A", "0B E5"),
        ("65", "3", "35 95"),
        ("43", "5", "02 93"),
        ("D7", "8", "57 FD"),
        ("5B", "7", "09 CB"),
        ("CA", "9", "3A F4"),
        ("00", "6", "06 60"),
    ]

    for i, (guess, distance, expected) in enumerate(test_cases, start=1):
        actual = find_creature(guess, distance)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")