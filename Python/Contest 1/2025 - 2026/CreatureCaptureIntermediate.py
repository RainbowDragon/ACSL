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
    inputs = [
        ("C6", "4"),
        ("3D", "5"),
        ("0F", "3"),
        ("88", "6"),
        ("61", "7"),
        ("45", "A"),
        ("65", "3"),
        ("43", "5"),
        ("D7", "8"),
        ("5B", "7"),
        ("CA", "9"),
        ("00", "6"),
    ]

    expected_outputs = [
        "86 F7",
        "0B 8D",
        "0C 3F",
        "28 E8",
        "00 D1",
        "0B E5",
        "35 95",
        "02 93",
        "57 FD",
        "09 CB",
        "3A F4",
        "06 60",
    ]

    for i, ((guess, distance), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = find_creature(guess, distance)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")