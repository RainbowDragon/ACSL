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
    test_cases = [
        ("Roses are red.", 16),
        ("A is Alpha; B is Bravo; C is Charlie.", 20),
        ("A stitch in time saves nine.", 14),
        ("1, 2: Buckle my shoe! 3, 4: Shut the door!", 30),
        ("Is HackerRank the platform used by ACSL?", 61),
        ("What was the first computer programming language you learned?", 61),
        ("Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz.", 30),
        ("Knock, knock. Who is there? Hawaii. Hawaii who? I am good, Hawaii you?", 64),
        ("How do you use HackerRank to do each ACSL competition?", 33),
        ("~{w|x|y|z}", 20),
    ]

    for i, (s, expected) in enumerate(test_cases, start=1):
        actual = find_last_binary(s)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")