#
# ACSL 2022-2023 - Contest 2 - Binary Counting - Junior Division
#

#
# Complete the 'find_last_binary' function below.
#
# The function is expected to return an INTEGER.
# The function accepts STRING s as parameter.
#
def find_last_binary(s):
    concatenated = "".join(f"{ord(ch):08b}" for ch in s)

    number = 0
    while f"{number:b}" in concatenated:
        number += 1

    return number - 1


if __name__ == "__main__":
    inputs = [
        "Roses are red.",
        "A is Alpha; B is Bravo; C is Charlie.",
        "A stitch in time saves nine.",
        "1, 2: Buckle my shoe! 3, 4: Shut the door!",
        "Is HackerRank the platform used by ACSL?",
        "What was the first computer programming language you learned?",
        "Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz.",
        "Knock, knock. Who is there? Hawaii. Hawaii who? I am good, Hawaii you?",
        "How do you use HackerRank to do each ACSL competition?",
        "~{w|x|y|z}",
    ]

    expected_outputs = [
        16,
        20,
        14,
        30,
        61,
        61,
        30,
        64,
        33,
        20,
    ]

    for i, (s, expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = find_last_binary(s)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")