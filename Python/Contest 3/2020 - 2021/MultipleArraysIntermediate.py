#
# ACSL 2020-2021 - Contest 3 - Multiple Arrays - Intermediate Division
#


def parse_array(s, rows, cols):
    values = [int(x) for x in s.split()]
    return [values[r * cols:(r + 1) * cols] for r in range(rows)]


#
# Complete the 'sum_smallest_in_visited_cells' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. STRING rows_cols
#  2. STRING array1
#  3. STRING array2
#  4. STRING array3
#
def sum_smallest_in_visited_cells(rows_cols, array1, array2, array3):
    rows, cols = (int(x) for x in rows_cols.split())
    matrices = [
        parse_array(array1, rows, cols),
        parse_array(array2, rows, cols),
        parse_array(array3, rows, cols),
    ]

    r, c = 0, 0
    result = min(m[r][c] for m in matrices)

    while r + 1 < rows and c + 1 < cols:
        candidates = []
        for m in matrices:
            candidates.append((m[r][c + 1], r, c + 1))
            candidates.append((m[r + 1][c], r + 1, c))

        cur_max = max(val for val, _, _ in candidates)
        best = [(nr, nc) for val, nr, nc in candidates if val == cur_max]

        if len(best) == 1:
            r, c = best[0]
        else:
            r += 1
            c += 1

        result += min(m[r][c] for m in matrices)

    return result


if __name__ == "__main__":
    inputs = [
        (
            "3 4",
            "1 2 3 4 7 7 8 9 5 6 7 8",
            "6 8 6 4 4 5 3 2 8 3 1 9",
            "3 6 7 3 4 6 2 1 3 2 5 5",
        ),
        (
            "4 2",
            "31 17 24 19 15 29 22 26",
            "25 13 25 18 19 27 19 13",
            "12 15 17 18 29 16 25 20",
        ),
        (
            "4 5",
            "3 1 4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4",
            "6 2 6 4 3 3 8 3 2 7 7 2 3 8 3 3 4 6 2 6",
            "5 8 3 2 3 9 7 9 8 5 3 5 6 2 9 5 1 4 1 3",
        ),
        (
            "4 3",
            "3 1 4 1 5 2 2 6 5 3 5 8",
            "9 7 1 3 2 6 8 4 6 2 6 4",
            "3 2 1 3 2 1 1 2 3 1 2 3",
        ),
        (
            "4 6",
            "4 8 3 7 1 6 7 6 2 4 3 3 7 5 1 0 5 8 2 0 9 5 3 2",
            "4 4 5 9 2 3 0 2 1 9 6 4 0 6 2 8 4 2 0 8 9 3 5 2",
            "6 9 5 0 3 4 8 7 5 3 4 2 1 1 7 10 6 7 9 3 1 2 3 2",
        ),
        (
            "5 3",
            "31 41 59 26 53 58 97 93 23 84 62 64 33 83 27",
            "95 28 84 19 71 69 39 93 75 10 85 20 97 49 44",
            "59 23 78 61 40 62 97 20 49 98 62 80 34 83 53",
        ),
        (
            "4 5",
            "-3 -1 -4 -1 -5 -9 -2 -6 -5 -3 -5 -8 -9 -7 -4 -3 -5 -3 -8 -4",
            "-6 -2 -6 -4 -3 -3 -8 -3 -2 -7 -9 -5 -2 -8 -8 -4 -4 -9 -7 -1",
            "-6 -9 -3 -9 -9 -3 -7 -5 -1 -5 -8 -2 -9 -7 -4 -9 -4 -4 -5 -9",
        ),
        (
            "5 5",
            "1 2 3 4 5 6 7 8 9 10 11 12 13 12 11 10 9 8 7 8 5 4 3 2 1",
            "2 4 6 8 10 12 14 16 18 20 22 20 18 16 14 12 10 8 26 4 2 4 6 8 10",
            "1 3 5 7 9 11 13 15 17 19 21 23 25 23 21 19 17 15 13 1 9 7 5 3 1",
        ),
    ]

    expected_outputs = [
        6,
        60,
        16,
        9,
        11,
        159,
        -49,
        63,
    ]

    for i, ((rows_cols, a1, a2, a3), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = sum_smallest_in_visited_cells(rows_cols, a1, a2, a3)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")