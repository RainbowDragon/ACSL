#
# ACSL 2022-2023 - Contest 2 - Binary Counting - Senior Division
#

def remove_sequence(text, base_fmt):
    number = 0
    while True:
        target = format(number, base_fmt)
        first = text.find(target)
        if first == -1:
            return text, number - 1

        text = text[:first] + text[first + len(target):]

        last = text.rfind(target)
        if last != -1:
            text = text[:last] + text[last + len(target):]

        number += 1


#
# Complete the 'find_last_octal' function below.
#
# The function is expected to return an INTEGER.
# The function accepts STRING s as parameter.
#
def find_last_octal(s):
    binary_str = "".join(f"{ord(ch):08b}" for ch in s)
    remaining_binary, _ = remove_sequence(binary_str, "b")

    if not remaining_binary:
        return -1

    octal_str = f"{int(remaining_binary, 2):o}"
    _, last_octal = remove_sequence(octal_str, "o")
    return last_octal


if __name__ == "__main__":
    test_cases = [
        ("Roses are red.", 4),
        ("A is for Alpha; B is for Bravo; C is for Charlie.", 9),
        ("A stitch in time saves nine.", 8),
        ("1, 2: Buckle my shoe! 3, 4: Shut the door!", 6),
        ("The quick brown fox jumped over the lazy dogs.", 5),
        ("ACSL is 45 years old and going strong.", 6),
        ("What was the first computer programming language you learned?", 9),
        ("Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz.", 9),
        ("zyxwvutsrqponmlkjihgfedcba", 2),
        ("~{w|x|y|z}", -1),
    ]

    for i, (s, expected) in enumerate(test_cases, start=1):
        actual = find_last_octal(s)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")