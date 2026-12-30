#
# ACSL 2023-2024 - Contest 1 - ACSL Tiles - Junior Division
#

#
# Complete the 'find_discard_sum' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER original_rows
#  2. STRING tiles
#
def find_discard_sum(original_rows, tiles):
    rows = [int(ch) for ch in f"{original_rows:04d}"]
    result = 0

    for tile in tiles.split():
        front, back = divmod(int(tile), 10)
        for k, row_val in enumerate(rows):
            if row_val == front:
                rows[k] = back
                break
            if row_val == back:
                rows[k] = front
                break
        else:
            result += front + back

    return result


if __name__ == "__main__":
    inputs = [
        (5923, "56 85 27 73 14 34 62"),
        (8423, "74 92 57 93 26 87 14 63 82 54 12"),
        (1253, "51 81 35 84 95 26 59 13 71 35 46 28"),
        (2694, "69 76 41 89 16 78 64 36 12 95 52"),
        (6479, "58 73 92 54 75 35 78 25 81 24 16 95 36 82 14 27 43 13 51"),
        (3972, "18 17 65 61 37 51 57 38 72 92 54 59 43 41 31 28"),
        (9146, "95 74 51 19 75 26 32 39 35 31 25 73"),
        (7918, "63 18 56 98 48 52 26 92 83 13 17 58 91 67 58"),
        (9758, "52 14 51 27 77 62 76 82 96 56 46 49 87"),
        (7169, "71 56 15 65 98 71 89 71 11 55 77 17 66 51"),
    ]

    expected_outputs = [
        18,
        26,
        31,
        22,
        45,
        56,
        0,
        59,
        48,
        14,
    ]

    for i, ((original_rows, tiles), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = find_discard_sum(original_rows, tiles)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")