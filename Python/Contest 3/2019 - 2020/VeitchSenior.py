#
# ACSL 2019-2020 - Contest 3 - Veitch - Senior Division
#

BINARY_EXPRESSIONS = (
    "*1**", "***1", "*0**", "1***", "**1*", "0***", "**0*", "***0",
    "*1*0", "*1*1", "*0*1", "*0*0", "1*0*", "1*1*", "0*1*", "0*0*",
    "11**", "*11*", "01**", "1**1", "**11", "0**1", "10**", "*01*",
    "00**", "*10*", "**01", "*00*", "1**0", "**10", "0**0", "**00",
    "11*0", "*110", "01*0", "11*1", "*111", "01*1", "10*1", "*011",
    "00*1", "10*0", "*010", "00*0", "110*", "1*01", "100*", "111*",
    "1*11", "101*", "011*", "0*11", "001*", "010*", "0*01", "000*",
    "*100", "*101", "*001", "*000", "1*00", "1*10", "0*10", "0*00",
    "1100", "1110", "0110", "0100", "1101", "1111", "0111", "0101",
    "1001", "1011", "0011", "0001", "1000", "1010", "0010", "0000",
)

GRID = (
    "1100", "1110", "0110", "0100",
    "1101", "1111", "0111", "0101",
    "1001", "1011", "0011", "0001",
    "1000", "1010", "0010", "0000",
)


def check_match(binary_expression, cell):
    return all(b == "*" or b == c for b, c in zip(binary_expression, cell))


def get_integer_from_binary_expression(binary_expression):
    result = 0
    for cell in GRID:
        result = (result << 1) | int(check_match(binary_expression, cell))
    return result


def get_boolean_expression_from_binary_expression(binary_expression):
    parts = []
    for var, bit in zip("ABCD", binary_expression):
        if bit == "1":
            parts.append(var)
        elif bit == "0":
            parts.append(f"~{var}")
    return "".join(parts)


PATTERNS = tuple(
    (
        get_integer_from_binary_expression(expr),
        get_boolean_expression_from_binary_expression(expr),
    )
    for expr in BINARY_EXPRESSIONS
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
        "FF33",
        "00CC",
        "6090",
        "8810",
        "9008",
        "F0B8",
        "9699",
        "8DD8",
        "C3C3",
        "F111",
        "F620",
        "F677",
        "910A",
        "4F74",
        "2019",
    ]

    expected_outputs = [
        "B+~A~B",
        "A~B",
        "BC~D+~B~CD",
        "AB~C+~A~B~CD",
        "B~C~D+A~B~C~D",
        "B~D+~A~BD+A~B~C",
        "~B~C+BCD+B~C~D",
        "A~C+ACD+~A~CD",
        "AB~D+~ABD+A~BD+~A~B~D",
        "B~D+~A~CD+~A~B~C~D",
        "B~D+BCD+~A~BCD",
        "C+~A~B~C+B~C~D",
        "~AB~C+A~C~D+~A~BC~D",
        "BD+~BCD+AC~D+~A~B~CD",
        "~A~B~C+~ABC~D+A~B~C~D",
    ]

    for i, (diagram, expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = get_boolean_expression(diagram)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")