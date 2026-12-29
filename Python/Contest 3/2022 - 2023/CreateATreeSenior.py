#
# ACSL 2022-2023 - Contest 3 - Create a Tree - Senior Division
#
from bisect import bisect_left


def _find_left_child(values, idx, left_bound):
    target = values[idx] + 1
    for j in range(idx - 1, left_bound - 1, -1):
        if values[j] < values[idx]:
            break
        if values[j] == target:
            return j
    return -1


def _find_right_child(values, idx, right_bound):
    target = values[idx] + 1
    for j in range(idx + 1, right_bound + 1):
        if values[j] < values[idx]:
            break
        if values[j] == target:
            return j
    return -1


def _traverse(letters, values, idx, left_bound, right_bound, preorder, postorder):
    preorder.append(letters[idx])

    left_child = _find_left_child(values, idx, left_bound)
    if left_child != -1:
        _traverse(letters, values, left_child, left_bound, idx - 1, preorder, postorder)

    right_child = _find_right_child(values, idx, right_bound)
    if right_child != -1:
        _traverse(letters, values, right_child, idx + 1, right_bound, preorder, postorder)

    postorder.append(letters[idx])


#
# Complete the 'preorder_and_postorder' function below.
#
# The function is expected to return a STRING.
# The function accepts STRING text as parameter.
#
def preorder_and_postorder(text):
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

    root_idx = values.index(0)
    preorder = []
    postorder = []
    _traverse(letters, values, root_idx, 0, len(letters) - 1, preorder, postorder)

    return f"{''.join(preorder)} {''.join(postorder)}"


if __name__ == "__main__":
    test_cases = [
        ("PYTHONN", "PHONNYT NNOHTYP"),
        ("BINARYSEARCHTREE", "BAAIECEEHNRRRYST AAEECHERRTSYRNIB"),
        ("CORONAVIRUS", "CAOONIRRVUS AINORSUVROC"),
        ("FINALSFORACSL", "FAAFCINLLSORS ACFALLSROSNIF"),
        ("HACKERRANKPLATFORM", "HAAACEFKKRRNLMPORT AAFECAKMLORPNRTRKH"),
        ("MOTHER", "MHEOTR EHRTOM"),
        ("ACSLCONTEST", "ACCSLEONSTT CENSOLTTSCA"),
        ("SUPERCALIFRAGILISTIC", "SPECAACLIFGIIILRRSUT ACACIIIGFLILERSRPTUS"),
        ("JAVAPROGRAMMING", "JAAAGGIVPOMMNRR AAGIGAMNMORRPVJ"),
        ("ABDFHKMOQTVWYZ", "ABDFHKMOQTVWYZ ZYWVTQOMKHFDBA"),
    ]

    for i, (text, expected) in enumerate(test_cases, start=1):
        actual = preorder_and_postorder(text)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")