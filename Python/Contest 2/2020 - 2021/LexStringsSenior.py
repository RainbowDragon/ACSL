#
# ACSL 2020-2021 - Contest 2 - Lex Strings - Senior Division
#

#
# Complete the 'rearranged_string' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. STRING s
#
def rearranged_string(s):
    char_count = [0] * 128
    max_count = 0

    for ch in s:
        if ch.isascii() and ch.isalnum():
            index = ord(ch)
            char_count[index] += 1
            if char_count[index] > max_count:
                max_count = char_count[index]

    blocks = [""] * (max_count + 1)
    for code in range(128):
        if char_count[code] > 0:
            blocks[char_count[code]] += chr(code)

    result = []
    ascending = True
    for count in range(max_count, 0, -1):
        if blocks[count]:
            chars = blocks[count] if ascending else blocks[count][::-1]
            result.append(f"{count}{chars}")
            ascending = not ascending

    return ",".join(result)


if __name__ == "__main__":
    test_cases = [
        (
            "This is an Example of Sorting an interesting string",
            "6in,4ts,3aegr,2o,1ESTfhlmpx",
        ),
        (
            "HackerRank.com was used for the ACSL Finals this year.",
            "5a,4se,3r,2tonkihc,1ACFHLRSdflmuwy",
        ),
        (
            "The digits of PI are 3.141592653.",
            "2135ei,1tsrohgfdaTPI9642",
        ),
        (
            "She sells seashells by the seashore.",
            "7es,4lh,2a,1ytrobS",
        ),
        (
            "Programming languages include Java, Python, C++, Visual BASIC, Ruby, and Scratch.",
            "8a,5n,4gu,3rlic,2CPSdehmosty,1vbVRJIBA",
        ),
        (
            "COVID-19 is a global pandemic and a virus that changed everything in the entire world.",
            "7ae,6ni,5t,4rhd,3gl,2vsoc,119CDIOVbmpuwy",
        ),
        (
            "The Computer Science Teacher Association had a virtual Conference in 2020.",
            "9e,5nica,4or,3th,202CTsu,1vpmlfdSA",
        ),
        (
            "The digits of PI are 3.14159265358979323846264778327, not rounded.",
            "53,472,345689deo,2trni1,1IPTafghsu",
        ),
        (
            "Peter Piper picked a peck of pickled peppers. How many pickled peppers did Peter Piper pick?",
            "14e,13p,7i,6r,5cdk,4P,2alost,1ywnmfH",
        ),
        (
            "There are 10 kinds of people: those who know binary and those who don't.",
            "8o,7e,5hn,3wtsrda,2ikp,1ylfbT10",
        ),
    ]

    for i, (s, expected) in enumerate(test_cases, start=1):
        actual = rearranged_string(s)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")