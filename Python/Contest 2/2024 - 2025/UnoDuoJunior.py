#
# ACSL 2024-2025 - Contest 2 - Uno Duo - Junior Division
#

def is_matched(card1, card2):
    return sum(c1 == c2 for c1, c2 in zip(card1, card2)) == 2


#
# Complete the 'print_pile' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. STRING pile
#  2. STRING hand
#
def print_pile(pile, hand):
    card_list = hand.split()
    result = [pile]

    while True:
        top = result[-1]
        for idx, card in enumerate(card_list):
            if is_matched(top, card):
                result.append(card_list.pop(idx))
                break
        else:
            break

    return " ".join(result)


if __name__ == "__main__":
    inputs = [
        ("B3O", "R3X B1T B2T R1X B3X B1X Y4O"),
        ("R4S", "R4X B4X B3X B3T G3T G1T R1O"),
        ("B1T", "G1O B1O R1T B4T G4O R4O R1X"),
        ("G3S", "R3S G1O B4X G2S Y4S G3T G3X"),
        ("Y4O", "Y1S G4S B4S G2S R1T G2X Y2T"),
        ("G2T", "Y1S G4S B4S G2S R1T G2X Y2T"),
        ("Y2S", "B2S Y1X G2S R4S G1O Y4T G2T"),
        ("R1S", "G4S B1T G1T B4S Y2X Y1S Y1T"),
        ("R2X", "Y2T Y1T G2T B4O G1X R4X B3S"),
        ("G1O", "R1O B3S G1X R3O R4O R4T B3X"),
        ("R1S", "G1S B1T G1T Y4S Y2S Y1S Y1T"),
        ("Y4O", "G1X Y1O Y1X R2X B4S B4O R1X"),
    ]

    expected_outputs = [
        "B3O B3X R3X R1X B1X B1T B2T",
        "R4S R4X B4X B3X B3T G3T G1T",
        "B1T B1O G1O G4O R4O",
        "G3S R3S",
        "Y4O",
        "G2T G2S G4S B4S",
        "Y2S B2S G2S G2T",
        "R1S Y1S Y1T B1T G1T",
        "R2X R4X",
        "G1O R1O R3O R4O R4T",
        "R1S G1S G1T B1T Y1T Y1S Y4S Y2S",
        "Y4O Y1O Y1X G1X R1X R2X",
    ]

    for i, ((pile, hand), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = print_pile(pile, hand)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")