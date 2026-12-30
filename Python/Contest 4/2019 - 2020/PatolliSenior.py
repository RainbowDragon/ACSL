#
# ACSL 2019-2020 - Contest 4 - Patolli - Senior Division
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
    player1 = [int(tokens[k]) for k in range(3)]
    player2 = [int(tokens[k + 3]) for k in range(3)]
    number_of_rolls = int(tokens[6])

    for r in range(number_of_rolls):
        roll = int(tokens[r + 7])
        player1.sort()
        player2.sort()

        markers = {loc for loc in player1 + player2 if loc != 52}

        if r % 2 == 0:
            markers.discard(player1[0])
            player1[0] = move(player1[0], roll, markers)
        else:
            markers.discard(player2[0])
            player2[0] = move(player2[0], roll, markers)

    sum1 = sum(loc for loc in player1 if loc != 52)
    sum2 = sum(loc for loc in player2 if loc != 52)
    return f"{sum1} {sum2}"


if __name__ == "__main__":
    inputs = [
        "3 15 18 5 13 21 4 4 5 4 4",
        "1 11 20 3 7 16 8 3 5 6 4 6 6 6 1",
        "18 22 15 6 10 5 6 3 2 6 5 1 4",
        "12 20 15 40 35 30 5 1 2 3 4 5",
        "25 20 15 12 9 6 7 6 5 4 5 3 1 6",
        "1 9 18 3 10 17 8 3 1 6 4 6 6 5 5",
        "40 44 48 50 30 45 12 5 3 1 2 4 6 5 4 3 2 1 6",
        "38 41 48 34 42 46 10 6 6 5 1 6 3 5 1 5 2",
        "4 20 38 12 23 44 10 5 6 4 6 3 6 3 4 4 3",
        "17 34 41 15 29 39 16 6 1 5 1 4 6 2 3 5 1 5 5 5 3 3 6",
    ]

    expected_outputs = [
        "49 46",
        "51 34",
        "55 37",
        "54 111",
        "71 33",
        "31 44",
        "144 138",
        "145 135",
        "85 113",
        "138 124",
    ]

    for i, (line, expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = get_final_location(line)
        if expected == actual:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")