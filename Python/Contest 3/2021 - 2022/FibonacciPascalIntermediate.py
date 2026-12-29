#
# ACSL 2021-2022 - Contest 3 - Fibonacci & Pascal - Intermediate Division
#

def get_fibonacci_index(fib):
    index = 1
    first, second = 1, 1
    while second < fib:
        first, second = second, first + second
        index += 1
    return index


#
# Complete the 'find_odd_even_max' function below.
#
# The function is expected to return a STRING.
# The function accepts INTEGER fib as parameter.
#
def find_odd_even_max(fib):
    n = get_fibonacci_index(fib)
    k = 0
    current = 1
    count_odd = 1
    count_even = 0
    cur_max = 1

    while k + 1 < n:
        current = (current * (n - k) * (n - k - 1)) // (n * (k + 1))
        n -= 1
        k += 1
        if current % 2 == 0:
            count_even += 1
        else:
            count_odd += 1
        cur_max = max(cur_max, current)

    return f"{count_odd} {count_even} {cur_max}"


if __name__ == "__main__":
    test_cases = [
        (8, "2 1 4"),
        (89, "5 1 35"),
        (610, "4 4 210"),
        (10946, "8 3 3003"),
        (317811, "3 11 77520"),
        (55, "3 2 21"),
        (1597, "5 4 495"),
        (832040, "4 11 203490"),
        (9227465, "9 9 2042975"),
        (1836311903, "7 16 354817320"),
    ]

    for i, (fib, expected) in enumerate(test_cases, start=1):
        actual = find_odd_even_max(fib)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")