#
# ACSL 2020-2021 - Contest 3 - Multiple Arrays - Senior Division
#


def parse_arrays(arrays, rows, cols):
    matrices = []
    for s in arrays:
        values = [int(x) for x in s.split()]
        matrices.append([values[r * cols:(r + 1) * cols] for r in range(rows)])
    return matrices


#
# Complete the 'sum_of_min_along_path' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. STRING dim
#  2. STRING_ARRAY arrays
#
def sum_of_min_along_path(dim, arrays):
    rows, cols = (int(x) for x in dim.split())
    matrices = parse_arrays(arrays, rows, cols)

    visited = [[False] * cols for _ in range(rows)]
    r, c = 0, 0
    result = 0

    while not visited[r][c]:
        visited[r][c] = True
        result += min(m[r][c] for m in matrices)

        counts = {}
        first_pos = {}
        for dr in (-1, 0, 1):
            nr = r + dr
            if not (0 <= nr < rows):
                continue
            for dc in (-1, 0, 1):
                if dr == 0 and dc == 0:
                    continue
                nc = c + dc
                if not (0 <= nc < cols):
                    continue
                for m in matrices:
                    val = m[nr][nc]
                    if val in counts:
                        counts[val] += 1
                    else:
                        counts[val] = 1
                        first_pos[val] = (nr, nc)

        cur_max = max(val for val, cnt in counts.items() if cnt == 1)
        r, c = first_pos[cur_max]

    return result


if __name__ == "__main__":
    inputs = [
        (
            "3 4",
            [
                "6 2 7 4 6 1 5 7 5 6 7 8",
                "4 8 6 4 4 5 7 2 7 6 5 4",
                "3 6 9 2 4 8 2 6 3 2 1 4",
                "4 3 5 7 6 8 9 1 2 9 3 5",
            ],
        ),
        (
            "4 4",
            [
                "5 2 8 3 1 8 5 3 0 7 1 7 9 5 8 6",
                "5 4 0 9 5 4 6 2 8 1 8 2 8 1 7 2",
                "2 7 1 8 2 8 5 8 2 8 4 5 9 0 4 5",
            ],
        ),
        (
            "5 3",
            [
                "9 9 9 8 8 8 7 7 7 6 6 6 5 5 5",
                "5 6 7 8 5 5 6 7 8 9 5 6 7 8 9",
                "5 6 3 2 1 9 4 3 2 1 5 4 3 2 1",
                "5 5 5 6 6 6 7 7 7 8 8 8 9 9 9",
                "1 2 3 4 5 6 7 8 9 8 7 6 5 4 3",
            ],
        ),
        (
            "3 5",
            [
                "5 3 4 5 6 7 8 9 8 7 6 5 4 3 2",
                "1 3 5 7 9 7 5 9 1 2 4 3 8 6 4",
                "3 2 4 5 1 6 5 8 9 2 3 8 1 4 6",
            ],
        ),
        (
            "5 3",
            [
                "8 6 4 2 5 2 4 6 8 7 8 6 4 2 0",
                "7 9 7 5 3 8 3 6 7 9 1 9 7 5 3",
                "5 2 3 4 8 6 7 8 9 5 2 3 4 5 6",
                "9 4 9 2 3 9 1 8 7 6 5 4 3 2 8",
                "1 5 4 7 8 9 3 2 1 4 5 6 9 8 7",
            ],
        ),
        (
            "5 6",
            [
                "3 1 4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 3 8 3 2 7",
                "7 2 3 8 3 3 4 6 2 6 4 8 3 2 3 9 7 9 8 5 3 5 6 2 9 5 1 4 1 3",
                "6 2 8 3 1 8 5 3 6 7 1 8 6 2 5 3 1 8 5 3 4 7 6 8 6 2 8 3 1 8",
                "2 7 1 8 2 8 1 8 2 8 4 6 2 7 1 8 2 8 1 8 2 8 4 6 2 7 1 8 2 8",
                "1 4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 3 8 3 2 7 3",
                "4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 3 8 3 2 7 3 1",
            ],
        ),
        (
            "5 4",
            [
                "11 12 13 14 15 16 17 18 19 20 11 12 13 14 15 16 17 18 19 20",
                "21 22 23 24 24 14 16 18 20 18 28 38 10 12 14 12 12 12 14 14",
                "12 11 23 13 15 25 17 27 19 29 11 11 13 13 15 15 17 17 19 19",
                "21 31 15 27 11 23 27 19 23 29 31 19 18 17 16 15 14 13 12 11",
            ],
        ),
        (
            "4 5",
            [
                "-2 -1 -4 -1 -5 -9 -2 -6 -5 -3 -5 -4 -9 -7 -9 -3 -2 -3 -8 -4",
                "-6 -2 -6 -4 -3 -3 -8 -3 -2 -7 -1 -2 -4 -8 -4 -2 -1 -1 -3 -9",
                "-2 -4 -6 -8 -6 -5 -2 -3 -3 -5 -7 -9 -7 -5 -3 -5 -2 -3 -5 -7",
                "-4 -5 -2 -6 -9 -1 -3 -6 -8 -9 -1 -2 -5 -6 -2 -9 -6 -5 -3 -2",
                "-3 -1 -4 -1 -5 -9 -2 -6 -5 -3 -5 -8 -9 -7 -9 -3 -2 -3 -8 -4",
                "-6 -2 -6 -4 -3 -3 -8 -3 -2 -7 -3 -1 -8 -1 -5 -9 -2 -6 -5 -3",
                "-5 -8 -9 -7 -9 -3 -2 -3 -8 -4 -6 -2 -6 -4 -3 -3 -8 -3 -2 -7",
            ],
        ),
    ]

    expected_outputs = [
        6,
        12,
        6,
        17,
        9,
        14,
        60,
        -48,
    ]

    for i, ((dim, arrays), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = sum_of_min_along_path(dim, arrays)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")