#
# ACSL 2022-2023 - Contest 3 - Create a Tree - Intermediate Division
#

from bisect import bisect_left


#
# Complete the 'only_left_or_right' function below.
#
# The function is expected to return a STRING.
# The function accepts STRING text as parameter.
#
def only_left_or_right(text):
    if not text:
        return "NONE NONE"

    letters = [text[0]]
    values = [0]

    for ch in text[1:]:
        idx = bisect_left(letters, ch)
        if idx == 0:
            depth = values[0] + 1
        elif idx == len(letters):
            depth = values[-1] + 1
        else:
            depth = max(values[idx - 1], values[idx]) + 1

        letters.insert(idx, ch)
        values.insert(idx, depth)

    left = []
    right = []

    for i, (ch, target) in enumerate(zip(letters, values)):
        has_left = False
        j = i - 1
        while j >= 0 and values[j] >= target:
            if values[j] == target + 1:
                has_left = True
                break
            j -= 1

        has_right = False
        j = i + 1
        while j < len(values) and values[j] >= target:
            if values[j] == target + 1:
                has_right = True
                break
            j += 1

        if has_left and not has_right:
            left.append(ch)
        if has_right and not has_left:
            right.append(ch)

    left_str = "".join(left) if left else "NONE"
    right_str = "".join(right) if right else "NONE"
    return f"{left_str} {right_str}"


if __name__ == "__main__":
    inputs = [
        "PYTHONN",
        "BINARYSEARCHTREE",
        "CORONAVIRUS",
        "FINALSFORACSL",
        "HACKERRANKPLATFORM",
        "MOTHER",
        "ACSLCONTEST",
        "SUPERCALIFRAGILISTIC",
        "JAVAPROGRAMMING",
        "ABDFHKMOQTVWYZ",
    ]

    expected_outputs = [
        "NOY H",
        "AERY CNS",
        "NOUV NONE",
        "FLS IOR",
        "AR CEL",
        "HT O",
        "T A",
        "CIILU FG",
        "AORV NONE",
        "NONE ABDFHKMOQTVWY",
    ]

    for i, (text, expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = only_left_or_right(text)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")