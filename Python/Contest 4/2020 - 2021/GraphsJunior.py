#
# ACSL 2020-2021 - Contest 4 - Graphs - Junior Division
#

#
# Complete the 'find_characteristic' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER choice
#  2. STRING edges
#
def find_characteristic(choice, edges):
    graph = [[False] * 10 for _ in range(10)]

    for token in edges.split():
        number = int(token)
        graph[number // 10][number % 10] = True

    if choice == 1:
        cycles_1 = sum(graph[x][x] for x in range(1, 10))
        cycles_2 = sum(
            1
            for x in range(1, 10)
            for y in range(x + 1, 10)
            if graph[x][y] and graph[y][x]
        )
        return cycles_1 + cycles_2

    if choice == 2:
        max_degree = -1
        best_sum = 0
        for x in range(1, 10):
            degree = 0
            edge_sum = 0
            for y in range(1, 10):
                if graph[x][y]:
                    degree += 1
                    edge_sum += x * 10 + y
            if degree > max_degree:
                max_degree = degree
                best_sum = edge_sum
        return best_sum

    if choice == 3:
        return sum(
            1
            for x in range(1, 10)
            for y in range(1, 10)
            for z in range(1, 10)
            if graph[x][y] and graph[y][z]
        )

    return 0


if __name__ == "__main__":
    inputs = [
        (2, "12 13 23 31 34 41"),
        (1, "12 23 34 11 21 32 45 53 95 43 99 29 91"),
        (3, "12 23 34 41 31 52 45 61 14 21 33 55 13 54 32 56 36"),
        (1, "12 11 33 34 43 55 52 41 31 25 88 79 98 45 13 42 87 35 51 21 14 78"),
        (2, "12 11 33 34 43 55 52 41 31 25 88 79 98 45 13 42 87 35 51 21 14 78"),
        (1, "12 31 41 42 43 45 51 63 64 56 16"),
        (2, "12 13 22 23 24 34 42 98 71 87 17 96 67"),
        (3, "12 14 21 24 25 32 41 43 59 65 91 87 76 95"),
        (2, "11 12 14 15 23 25 31 43 45 51 52 68 79 87 89"),
        (3, "55 77 45 54"),
    ]

    expected_outputs = [
        25,
        5,
        49,
        10,
        50,
        0,
        42,
        24,
        52,
        6,
    ]

    for i, ((choice, edges), expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = find_characteristic(choice, edges)
        if expected == actual:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")