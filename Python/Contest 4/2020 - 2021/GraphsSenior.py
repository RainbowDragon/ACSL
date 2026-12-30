#
# ACSL 2020-2021 - Contest 4 - Graphs - Senior Division
#

#
# Complete the 'sum_paths_of_length_n' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER length
#  2. STRING edges
#
def sum_paths_of_length_n(length, edges):
    adj = [[] for _ in range(10)]
    for token in edges.split():
        number = int(token)
        u, v = number // 10, number % 10
        if v not in adj[u]:
            adj[u].append(v)

    visited = [False] * 10
    total = 0

    def dfs(node, depth, current_val):
        nonlocal total
        if depth == length:
            total += current_val
            return
        for nxt in adj[node]:
            if not visited[nxt]:
                visited[nxt] = True
                dfs(nxt, depth + 1, current_val * 10 + nxt)
                visited[nxt] = False

    for start in range(1, 10):
        visited[start] = True
        dfs(start, 0, start)
        visited[start] = False

    return total


if __name__ == "__main__":
    inputs = [
        (2, "12 23 34 41 31"),
        (3, "12 23 34 41 13 32"),
        (4, "67 75 54 12 13 23 31 34 41 45 56"),
        (3, "34 45 56 63 64 61 13"),
        (2, "12 21 13 15 53 33"),
        (2, "12 31 41 42 43 45 51 63 64 56 16"),
        (3, "12 13 22 23 24 34 42 98 71 87 17 96 67"),
        (4, "12 14 21 24 25 32 41 43 59 65 91 87 76 95"),
        (3, "11 12 14 15 23 25 31 43 45 51 52 68 79 87 89"),
        (2, "55 77 45 54"),
    ]

    expected_outputs = [
        1653,
        15242,
        356313,
        37651,
        581,
        8478,
        74349,
        754366,
        59578,
        0,
    ]

    for i, ((length, edges), expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = sum_paths_of_length_n(length, edges)
        if expected == actual:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")