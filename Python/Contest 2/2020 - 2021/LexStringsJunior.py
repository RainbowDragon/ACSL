#
# ACSL 2020-2021 - Contest 2 - Lex Strings - Junior Division
#

#
# Complete the 'rearranged_string' function below.
#
# The function is expected to return a STRING.
# The function accepts STRING s as parameter.
#
def rearranged_string(s):
    char_count = [0] * 26
    for ch in s.lower():
        if "a" <= ch <= "z":
            char_count[ord(ch) - ord("a")] += 1

    max_count = max(char_count)
    result = []
    last_char = ""

    for j in range(max_count):
        for k in range(26):
            if char_count[k] > j:
                cur_char = chr(k + ord("a"))
                if cur_char != last_char:
                    result.append(cur_char)
                    last_char = cur_char

    return "".join(result)


if __name__ == "__main__":
    inputs = [
        "A good sorting algorithm.",
        "Tennessee is the volunteer state.",
        "Einstein was a genius.",
        "Tom Sawyer & the Mississippi River",
        "She sells seashells by the seashore.",
        "Peter Piper picked a peck of pickled peppers.",
        "Computer Science Teachers Association had a virtual Conference in 2020.",
        "HackerRank.com was used for the ACSL Finals this past year.",
        "Programming languages include Java, Python, C++, BASIC, and Scratch.",
        "COVID-19 is a global pandemic and a virus that changed everything.",
    ]

    expected_outputs = [
        "adghilmnorstagiortgo",
        "aehilnorstuvenstenstestete",
        "aeginstuwaeinseins",
        "aehimoprstvwyeimprsteirsisis",
        "abehlorstyaehlsehlsehlseseses",
        "acdefikloprstcdeikprceikprepepepepep",
        "acdefhilmnoprstuvacehinorstuaceinorstaceinorstaceinacece",
        "acdefhiklmnoprstuwyacefhiklnorstacehrstaersasasa",
        "abcdeghijlmnoprstuvyacdeghilmnoprstuacginrsacgnacna",
        "abcdeghilmnoprstuvyacdeghilnorstvacdeghintvadeinaia",
    ]

    for i, (s, expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = rearranged_string(s)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")