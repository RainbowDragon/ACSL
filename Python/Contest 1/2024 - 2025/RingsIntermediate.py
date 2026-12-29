#
# ACSL 2024-2025 - Contest 1 - Rings - Intermediate Division
#

POINT_MAP = {
    "A": 1, "R": 1,
    "O": 3, "G": 3,
    "B": 6,
}


def get_score(tosses):
    score = 0
    for toss in tosses.split():
        score += sum(POINT_MAP.get(ch, 0) for ch in toss)
        if len(toss) == 2:
            score += 1
    return score


#
# Complete the 'score_tosses' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. STRING tosses1
#  2. STRING tosses2
#  3. STRING tosses3
#
def score_tosses(tosses1, tosses2, tosses3):
    scores = sorted(
        (get_score(t) for t in (tosses1, tosses2, tosses3)),
        reverse=True,
    )
    return " ".join(map(str, scores))


if __name__ == "__main__":
    test_cases = [
        ("GR A B", "OB BG AO O", "R G", "28 12 4"),
        ("A R O G B", "A A B B", "R O B", "14 14 10"),
        ("AO OB B G A B BG GR", "R R G G AO AO BG BG B", "AO GR A B R G O BG OB", "46 44 44"),
        ("A A A B B R O O O O", "BG BG GR GR O O O A B", "BG BG GR GR O O O B B G", "54 46 28"),
        ("A B B O O G AO OB GR BG", "GR GR BG BG OB AO AO", "B B B G G G A A A GR AO", "52 50 40"),
        ("GR BG OB AO A G B", "A O B AO GR GR BG O GR AO", "O O B G A A GR OB AO BG", "48 47 40"),
        ("A R R B B B G G O", "G R A B B R A G O O", "A R B G O B G A", "30 28 24"),
        ("AO AO BG GR BG OB OB OB AO", "BG BG BG BG AO AO AO GR OB OB", "BG GR AO AO GR BG OB OB", "80 70 60"),
        ("B G O R A B G O O R A B G O R A B G O R A", "AO BG GR OB AO BG GR B A O BG GR OB", "B R A G B OB R A G B O G AO BG BG AO GR", "85 79 59"),
        ("AO GR GR OB O B OB BG B G BG BG AO G R GR OB BG BG", "AO OB G R BG AO O B GR BG AO OB GR BG A GR BG AO OB GR BG", "AO OB GR BG AO OB G R BG R A G OB B AO", "134 127 85"),
        ("AO OB GR BG A B R G O", "OB GR BG AO B R G O A", "GR BG AO OB R G O A B", "44 44 44"),
        ("O BG GR OB OB B A GR BG BG BG OB", "O G A GR OB AO BG BG B G AO OB OB OB BG", "B B B B B B B B B B B B B B B", "101 90 90"),
    ]

    for i, (tosses1, tosses2, tosses3, expected) in enumerate(test_cases, start=1):
        actual = score_tosses(tosses1, tosses2, tosses3)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")