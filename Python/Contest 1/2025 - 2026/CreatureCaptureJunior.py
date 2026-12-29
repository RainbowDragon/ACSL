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
    test_cases = [
        (45, 35, "10 98"),
        (56, 42, "14 98"),
        (46, 5, "41 96"),
        (47, 42, "5 89"),
        (85, 10, "75 95"),
        (64, 32, "32 96"),
        (34, 25, "19 86"),
        (45, 2, "25 65"),
        (5, 24, "21 47"),
        (57, 12, "36 78"),
        (46, 32, "14 78"),
        (63, 31, "32 94"),
    ]

    for i, (guess, deltas, expected) in enumerate(test_cases, start=1):
        actual = find_creature(guess, deltas)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")