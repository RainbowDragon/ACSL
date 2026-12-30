#
# ACSL 2019-2020 - Contest 4 - Patolli - Junior Division
#

START_OF_TURN = (6, 11, 16, 21, 26, 34, 39, 44, 49)


def is_prime(number):
    if number < 2:
        return False
    k = 2
    while k * k <= number:
        if number % k == 0:
            return False
        k += 1
    return True


def is_perfect_square(number):
    if number <= 4:
        return False
    root = int(number ** 0.5)
    return root * root == number


def will_move_horizontal_and_vertical(current, next_location):
    return any(
        current <= start and next_location >= start + 2
        for start in START_OF_TURN
    )


def move(current, roll, markers):
    next_location = current + roll

    if current == 52 or next_location > 52 or next_location in markers:
        return current

    if is_prime(next_location):
        for _ in range(6):
            if next_location + 1 > 52 or (next_location + 1) in markers:
                break
            next_location += 1
        return next_location

    if is_perfect_square(next_location):
        for _ in range(6):
            if next_location - 1 < 1 or (next_location - 1) in markers:
                break
            next_location -= 1
        return next_location

    if will_move_horizontal_and_vertical(current, next_location):
        for loc in range(next_location, current, -1):
            if loc % roll == 0 and loc not in markers:
                return loc
        return current

    return next_location


def get_final_location(input_str):
    tokens = input_str.split()
    markers = {int(tokens[k]) for k in range(3)}
    current = int(tokens[3])
    number_of_rolls = int(tokens[4])

    for k in range(number_of_rolls):
        roll = int(tokens[k + 5])
        current = move(current, roll, markers)

    return "GAME OVER" if current == 52 else str(current)


if __name__ == "__main__":
    inputs = [
        "4 6 8 1 5 6 3 5 1 1",
        "10 24 32 8 4 4 4 3 5",
        "10 22 32 8 7 4 4 3 5 5 5 6",
        "17 20 27 16 7 3 5 4 6 5 1 4",
        "43 46 50 40 5 3 1 2 4 4",
        "25 27 49 22 7 2 2 6 6 5 3 6",
        "50 41 38 45 9 4 2 5 3 1 6 4 3 1",
        "21 26 30 19 6 6 4 6 1 2 3",
        "5 14 18 2 7 2 5 4 5 2 1 6",
        "10 17 20 9 12 4 5 3 1 6 2 3 3 5 4 1 6",
    ]

    expected_outputs = [
        "17",
        "23",
        "33",
        "34",
        "GAME OVER",
        "42",
        "GAME OVER",
        "27",
        "15",
        "48",
    ]

    for i, (line, expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = get_final_location(line)
        if expected == actual:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")