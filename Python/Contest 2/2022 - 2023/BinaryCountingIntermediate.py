#
# ACSL 2022-2023 - Contest 2 - Binary Counting - Intermediate Division
#

#
# Complete the 'find_last_binary' function below.
#
# The function is expected to return an INTEGER.
# The function accepts STRING s as parameter.
#
def find_last_binary(s):
    binary_str = "".join(f"{ord(ch):08b}" for ch in s)

    number = 0
    while True:
        target = f"{number:b}"
        first = binary_str.find(target)
        if first == -1:
            return number - 1

        binary_str = binary_str[:first] + binary_str[first + len(target):]

        last = binary_str.rfind(target)
        if last != -1:
            binary_str = binary_str[:last] + binary_str[last + len(target):]

        number += 1


if __name__ == "__main__":
    inputs = [
        "Roses are red.",
        "A is Alpha; B is Bravo; C is Charlie.",
        "A stitch in time saves nine.",
        "1, 2: Buckle my shoe! 3, 4: Shut the door!",
        "Is HackerRank the platform used by ACSL?",
        "The quick brown fox jumped over the lazy dogs.",
        "ACSL is 45 years old and going strong.",
        "What was the first computer programming language you learned?",
        "Supercalifragilisticexpialidocious!",
        "Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz.",
    ]

    expected_outputs = [
        12,
        20,
        14,
        22,
        27,
        29,
        27,
        30,
        20,
        26,
    ]

    for i, (s, expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = find_last_binary(s)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")