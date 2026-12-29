#
# ACSL 2022-2023 - Contest 4 - Targets - Intermediate Division
#

DR = [0, -1, 0, 1, -1, -1, 1, 1]
DC = [-1, 0, 1, 0, -1, 1, 1, -1]


def _record_first_hit(grid, hits, size, row, col):
    for k in range(8):
        sr, sc = row + DR[k], col + DC[k]
        while 0 <= sr < size and 0 <= sc < size:
            if grid[sr][sc]:
                hits[sr][sc] += 1
                break
            sr += DR[k]
            sc += DC[k]


#
# Complete the 'targets_with_most_arrows' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. INTEGER size
#  2. STRING targets
#
def targets_with_most_arrows(size, targets):
    grid = [[False] * size for _ in range(size)]
    target_coords = set()

    for token in targets.split():
        number = int(token)
        row = number // 10
        col = number % 10
        if 0 <= row < size and 0 <= col < size:
            grid[row][col] = True
            target_coords.add((row, col))

    hits = [[0] * size for _ in range(size)]

    for j in range(size):
        _record_first_hit(grid, hits, size, 0, j)

    for j in range(1, size - 1):
        _record_first_hit(grid, hits, size, j, 0)
        _record_first_hit(grid, hits, size, j, size - 1)

    for j in range(size):
        _record_first_hit(grid, hits, size, size - 1, j)

    if not target_coords:
        return ""

    max_hits = max(hits[r][c] for r, c in target_coords)
    best = [f"{r}{c}" for r, c in sorted(target_coords) if hits[r][c] == max_hits]
    return " ".join(best)


if __name__ == "__main__":
    test_input = [
        (6, "13 21 41 42 44"),
        (5, "31 21 13 32 11 12"),
        (10, "81 84 86 87 88 71 73 75 77 32 33 45 47 48 11 13 15 16"),
        (8, "65 45 55 32 42 54 13 14 41 61 24"),
        (4, "12 22 21"),
        (9, "11 14 17 22 24 26 31 33 35 37 45 41 53 57 62 64 66 71 77"),
        (7, "15 23 24 32 35 31"),
        (6, "11 22 33 44 14 23 41"),
        (10, "45 55 44 71 82 63 54 45 56 75 77 88 21 24 26 27 28 12 13 15 34 35 33 37"),
        (5, "11 12 13 21 22 23 31 32 33"),
    ]

    test_output = [
        "13",
        "11 13",
        "16 32",
        "13 61",
        "12 21 22",
        "45",
        "31",
        "11 14 22 33 41 44",
        "63",
        "11 13 31 33",
    ]

    for i, ((size, targets), expected) in enumerate(zip(test_input, test_output)):
        actual = targets_with_most_arrows(size, targets)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed!")
            print(f"Expected output: {expected}")
            print(f"Your output: {actual}")