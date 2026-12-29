#
# ACSL 2024-2025 - Contest 1 - Rings - Junior Division
#

POINT_MAP = {
    "A": 1, "R": 1,
    "O": 3, "G": 3,
    "B": 6,
}


def get_score(tosses):
    return sum(POINT_MAP.get(toss, 0) for toss in tosses)


#
# Complete the 'score_tosses' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. STRING tosses1
#  2. STRING tosses2
#
def score_tosses(tosses1, tosses2):
    score1 = get_score(tosses1)
    score2 = get_score(tosses2)
    return f"{max(score1, score2)} {min(score1, score2)}"


if __name__ == "__main__":
    test_cases = [
        ("BRAG", "BOB", "15 11"),
        ("AABBOOGG", "BAROBA", "26 18"),
        ("GBORABORBA", "BAAAAOORGGGB", "32 31"),
        ("OORRRGRBBRRAAABB", "AAAAGRRRRGRRRBBOO", "42 35"),
        ("BARROGGBBGO", "BBAAAARRRGGGOOOO", "40 36"),
        ("AAAABBBOOGGGRRR", "RRBBOOOGGGAAAA", "40 36"),
        ("AROBG", "BRAGGROG", "21 14"),
        ("BOBBRAGROB", "BARBAGGRAB", "36 29"),
        ("BBBAAAOOOGGGRRR", "BBBBBAAAAGGGOOR", "50 42"),
        ("RRRRRRBBBBGGGGGGAAAO", "AAAAAAOOOOOORRRBBBBB", "57 54"),
        ("BABAGORBABAGORBABAGORBABAGOR", "GORBAGORBAGORBAGORBAGORBAGORBA", "84 84"),
        ("RRRGGGGBBBBAAOOOBBBAAARRBB", "BBBBAAAAOOOOBBBGGGRRRGOAGOAGO", "90 85"),
    ]

    for i, (tosses1, tosses2, expected) in enumerate(test_cases, start=1):
        actual = score_tosses(tosses1, tosses2)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")