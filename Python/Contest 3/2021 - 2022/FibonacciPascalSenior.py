#
# ACSL 2021-2022 - Contest 3 - Fibonacci & Pascal - Senior Division
#
from collections import Counter


def get_fibonacci_index(fib):
    index = 1
    first, second = 1, 1
    while second < fib:
        first, second = second, first + second
        index += 1
    return index


#
# Complete the 'count_unique_values' function below.
#
# The function is expected to return an INTEGER.
# The function accepts INTEGER fib as parameter.
#
def count_unique_values(fib):
    n = get_fibonacci_index(fib)
    counts = Counter()

    for k in range(1, n + 1):
        j = 0
        m = k
        current = 1
        counts[current] += 1

        while j + 1 < m:
            current = (current * (m - j) * (m - j - 1)) // (m * (j + 1))
            m -= 1
            j += 1
            counts[current] += 1

    return sum(1 for count in counts.values() if count == 1)


if __name__ == "__main__":
    test_cases = [
        (8, 2),
        (89, 8),
        (610, 16),
        (10946, 31),
        (317811, 58),
        (55, 6),
        (1597, 21),
        (832040, 67),
        (9227465, 96),
        (1836311903, 171),
    ]

    for i, (fib, expected) in enumerate(test_cases, start=1):
        actual = count_unique_values(fib)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")