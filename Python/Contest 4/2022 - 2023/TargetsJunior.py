#
# ACSL 2022-2023 - Contest 4 - Targets - Junior Division
#

DR = [0, -1, 0, 1, -1, -1, 1, 1]
DC = [-1, 0, 1, 0, -1, 1, 1, -1]


def _update_most_targets(grid, size, row, col, best):
    for k in range(8):
        count = 0
        in_target = False
        sr, sc = row, col

        while 0 <= sr < size and 0 <= sc < size:
            has_target = grid[sr][sc]
            if not in_target:
                if has_target:
                    in_target = True
                    count += 1
            elif has_target:
                count += 1
            else:
                break

            sr += DR[k]
            sc += DC[k]

        if count > best[0]:
            best[0] = count
            best[1] = f"{row}{col}{chr(ord('A') + k)}"


#
# Complete the 'arrow_for_most_targets' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. INTEGER size
#  2. STRING targets
#
def arrow_for_most_targets(size, targets):
    grid = [[False] * size for _ in range(size)]

    for token in targets.split():
        number = int(token)
        row = number // 10
        col = number % 10
        if 0 <= row < size and 0 <= col < size:
            grid[row][col] = True

    best = [-1, ""]

    for j in range(size):
        _update_most_targets(grid, size, 0, j, best)

    for j in range(1, size - 1):
        _update_most_targets(grid, size, j, 0, best)
        _update_most_targets(grid, size, j, size - 1, best)

    for j in range(size):
        _update_most_targets(grid, size, size - 1, j, best)

    return best[1]


if __name__ == "__main__":
    inputs = [
        (6, "13 21 41 42 44"),
        (5, "31 21 13 32 11 12"),
        (10, "81 84 86 87 88 71 73 75 77 32 33 45 47 48 11 13 15 16"),
        (8, "65 45 55 32 42 54 13 14 41 61 24"),
        (4, "12 22 21"),
        (9, "11 14 17 33 44 24 31 35 37 45 41 53 57 62 64 66 71 77"),
        (7, "15 23 24 32 35 31 45 55 44"),
        (6, "43 33 44 14 23 41"),
        (10, "25 71 82 63 54 45 56 75 77 88 21 24 26 27 28 12 13 15 34 35 33 37"),
        (8, "12 13 16 21 22 31 34 35 36 45 43 41 52 54 56 66 65 64 63 61"),
    ]

    expected_outputs = [
        "40C",
        "01D",
        "89A",
        "05D",
        "02D",
        "80F",
        "65B",
        "03D",
        "29A",
        "27H",
    ]

    for i, ((size, targets), expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = arrow_for_most_targets(size, targets)
        if expected == actual:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")