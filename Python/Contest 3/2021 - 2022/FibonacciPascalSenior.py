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
    inputs = [
        8,
        89,
        610,
        10946,
        317811,
        55,
        1597,
        832040,
        9227465,
        1836311903,
    ]

    expected_outputs = [
        2,
        8,
        16,
        31,
        58,
        6,
        21,
        67,
        96,
        171,
    ]

    for i, (fib, expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = count_unique_values(fib)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")