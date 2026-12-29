#
# ACSL 2020-2021 - Contest 4 - Graphs - Intermediate Division
#

#
# Complete the 'sum_paths_of_length2' function below.
#
# The function is expected to return an INTEGER.
# The function accepts STRING edges as parameter.
#
def sum_paths_of_length2(edges):
    graph = [[False] * 10 for _ in range(10)]

    for token in edges.split():
        number = int(token)
        graph[number // 10][number % 10] = True

    result = 0
    for x in range(1, 10):
        for y in range(1, 10):
            if x == y or not graph[x][y]:
                continue
            for z in range(1, 10):
                if z != x and z != y and graph[y][z]:
                    result += x * 100 + y * 10 + z

    return result


if __name__ == "__main__":
    test_cases = [
        ("12 23 34 41 31", 1653),
        ("12 23 34 41 13 32", 1789),
        ("76 75 12 13 23 31 34 41 56", 2956),
        ("34 45 56 63 64 61 13", 4515),
        ("12 21 13 15 53 33", 581),
        ("12 31 41 42 43 45 51 63 64 56 16", 8478),
        ("12 13 22 23 24 34 42 98 71 87 17 96 67", 6301),
        ("12 14 21 24 25 32 41 43 59 65 91 87 76 95", 7880),
        ("11 12 14 15 23 25 31 43 45 51 52 68 79 87 89", 7249),
        ("55 77 45 54", 0),
    ]

    for i, (edges, expected) in enumerate(test_cases, start=1):
        actual = sum_paths_of_length2(edges)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")