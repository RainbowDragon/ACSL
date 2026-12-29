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
    test_cases = [
        ("Roses are red.", 12),
        ("A is Alpha; B is Bravo; C is Charlie.", 20),
        ("A stitch in time saves nine.", 14),
        ("1, 2: Buckle my shoe! 3, 4: Shut the door!", 22),
        ("Is HackerRank the platform used by ACSL?", 27),
        ("The quick brown fox jumped over the lazy dogs.", 29),
        ("ACSL is 45 years old and going strong.", 27),
        ("What was the first computer programming language you learned?", 30),
        ("Supercalifragilisticexpialidocious!", 20),
        ("Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz.", 26),
    ]

    for i, (s, expected) in enumerate(test_cases, start=1):
        actual = find_last_binary(s)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")