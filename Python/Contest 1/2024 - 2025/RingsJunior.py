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
    inputs = [
        ("BRAG", "BOB"),
        ("AABBOOGG", "BAROBA"),
        ("GBORABORBA", "BAAAAOORGGGB"),
        ("OORRRGRBBRRAAABB", "AAAAGRRRRGRRRBBOO"),
        ("BARROGGBBGO", "BBAAAARRRGGGOOOO"),
        ("AAAABBBOOGGGRRR", "RRBBOOOGGGAAAA"),
        ("AROBG", "BRAGGROG"),
        ("BOBBRAGROB", "BARBAGGRAB"),
        ("BBBAAAOOOGGGRRR", "BBBBBAAAAGGGOOR"),
        ("RRRRRRBBBBGGGGGGAAAO", "AAAAAAOOOOOORRRBBBBB"),
        ("BABAGORBABAGORBABAGORBABAGOR", "GORBAGORBAGORBAGORBAGORBAGORBA"),
        ("RRRGGGGBBBBAAOOOBBBAAARRBB", "BBBBAAAAOOOOBBBGGGRRRGOAGOAGO"),
    ]

    expected_outputs = [
        "15 11",
        "26 18",
        "32 31",
        "42 35",
        "40 36",
        "40 36",
        "21 14",
        "36 29",
        "50 42",
        "57 54",
        "84 84",
        "90 85",
    ]

    for i, ((tosses1, tosses2), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = score_tosses(tosses1, tosses2)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")