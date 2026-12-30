#
# ACSL 2019-2020 - Contest 3 - Veitch - Junior Division
#

PATTERNS = (
    (240, "B"), (15, "~B"),
    (204, "A"), (102, "C"),
    (51, "~A"), (153, "~C"),
    (192, "AB"), (96, "BC"),
    (48, "~AB"), (12, "A~B"),
    (6, "~BC"), (3, "~A~B"),
    (136, "A~C"), (68, "AC"),
    (34, "~AC"), (17, "~A~C"),
    (144, "B~C"), (9, "~B~C"),
    (128, "AB~C"), (64, "ABC"),
    (32, "~ABC"), (16, "~AB~C"),
    (8, "A~B~C"), (4, "A~BC"),
    (2, "~A~BC"), (1, "~A~B~C"),
)


def get_boolean_expression(veitch_diagram):
    number = int(veitch_diagram, 16)
    terms = []

    for mask, expression in PATTERNS:
        if (number & mask) == mask:
            terms.append(expression)
            number -= mask

    return "+".join(terms)


if __name__ == "__main__":
    inputs = [
        "33",
        "3C",
        "94",
        "77",
        "95",
        "F0",
        "1D",
        "9D",
        "E9",
        "E7",
    ]

    expected_outputs = [
        "~A",
        "~AB+A~B",
        "B~C+A~BC",
        "C+~A~C",
        "~A~C+AB~C+A~BC",
        "B",
        "A~B+~A~C",
        "~C+A~BC",
        "AB+~B~C+~ABC",
        "C+AB~C+~A~B~C",
    ]

    for i, (diagram, expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = get_boolean_expression(diagram)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")