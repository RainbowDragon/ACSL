#
# ACSL 2022-2023 - Contest 3 - Create a Tree - Junior Division
#

from bisect import bisect_left


#
# Complete the 'create_tree' function below.
#
# The function is expected to return a STRING.
# The function accepts STRING text as parameter.
#
def create_tree(text):
    if not text:
        return ""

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

    max_depth = max(values)
    result = []
    for target_depth in range(max_depth + 1):
        for ch, depth in zip(letters, values):
            if depth == target_depth:
                result.append(ch)

    return "".join(result)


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
        "PHYOTNN",
        "BAIAENCHRERYERST",
        "CAOORNRVIUS",
        "FAIAFNCLSLORS",
        "HAKACKRAERTFNLPMOR",
        "MHOETR",
        "ACCSLTEOTNS",
        "SPUERTCLRSAIACFLGIII",
        "JAVAGPAGIORMRMN",
        "ABDFHKMOQTVWYZ",
    ]

    for i, (text, expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = create_tree(text)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")