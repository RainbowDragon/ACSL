#
# ACSL 2025-2026 - Contest 1 - Creature Capture - Junior Division
#

#
# Complete the 'find_creature' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. INTEGER guess
#  2. INTEGER deltas
#
def find_creature(guess, deltas):
    guess_row, guess_col = divmod(guess, 10)
    d1, d2 = divmod(deltas, 10)

    offsets = (
        (d1, d2), (d1, -d2), (-d1, d2), (-d1, -d2),
        (d2, d1), (d2, -d1), (-d2, d1), (-d2, -d1),
    )

    valid_cells = [
        (guess_row + dr) * 10 + (guess_col + dc)
        for dr, dc in offsets
        if 0 <= guess_row + dr < 10 and 0 <= guess_col + dc < 10
    ]

    return f"{min(valid_cells)} {max(valid_cells)}"


if __name__ == "__main__":
    inputs = [
        (45, 35),
        (56, 42),
        (46, 5),
        (47, 42),
        (85, 10),
        (64, 32),
        (34, 25),
        (45, 2),
        (5, 24),
        (57, 12),
        (46, 32),
        (63, 31),
    ]

    expected_outputs = [
        "10 98",
        "14 98",
        "41 96",
        "5 89",
        "75 95",
        "32 96",
        "19 86",
        "25 65",
        "21 47",
        "36 78",
        "14 78",
        "32 94",
    ]

    for i, ((guess, deltas), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = find_creature(guess, deltas)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")