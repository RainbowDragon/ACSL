#
# ACSL 2019-2020 - Contest 3 - Veitch - Intermediate Division
#

GRID = (
    "1100", "1110", "0110", "0100",
    "1101", "1111", "0111", "0101",
    "1001", "1011", "0011", "0001",
    "1000", "1010", "0010", "0000",
)


def convert_expression(expression):
    bits = []
    for ch in "ABCD":
        if f"~{ch}" in expression:
            bits.append("0")
        elif ch in expression:
            bits.append("1")
        else:
            bits.append("*")
    return "".join(bits)


def check_match(binary_expression, cell):
    return all(b == "*" or b == c for b, c in zip(binary_expression, cell))


def get_veitch_diagram(boolean_expression):
    veitch_diagram = [0] * 16

    for expression in boolean_expression.split("+"):
        binary_expression = convert_expression(expression)
        for k, cell in enumerate(GRID):
            if check_match(binary_expression, cell):
                veitch_diagram[k] = 1

    hex_digits = []
    for k in range(0, 16, 4):
        value = (
            8 * veitch_diagram[k]
            + 4 * veitch_diagram[k + 1]
            + 2 * veitch_diagram[k + 2]
            + veitch_diagram[k + 3]
        )
        hex_digits.append(f"{value:X}")

    return "".join(hex_digits)


if __name__ == "__main__":
    inputs = [
        "AB+~AB+~A~B",
        "AB~C~D+AB~CD+~A~B~CD",
        "AB~C~D+~AB~C~D+A~B~C~D",
        "B~D+~B~D",
        "~A~BD+~A~B~D",
        "B~D+~A~BD+A~B~C",
        "~B~C+BCD+B~C~D",
        "A~C+ACD+~A~CD",
        "AB~D+~ABD+A~BD+~A~B~D",
        "B~D+~A~CD+~A~B~C~D",
        "~A~B+AB+~CD+C~D",
        "B~D+AC+~A~B+CD",
        "~ABD+~BCD+D",
        "~A~BD+~A~BD+AC+BD",
        "~ABC~D+A~B~C~D+~A~B~C",
    ]

    expected_outputs = [
        "FF33",
        "8810",
        "9008",
        "F00F",
        "0033",
        "F0B8",
        "9699",
        "8DD8",
        "C3C3",
        "F111",
        "EDB7",
        "F677",
        "0FF0",
        "4F74",
        "2019",
    ]

    for i, (expr, expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = get_veitch_diagram(expr)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")