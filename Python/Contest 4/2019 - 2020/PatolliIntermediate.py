#
# ACSL 2019-2020 - Contest 4 - Patolli - Intermediate Division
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
    starts = [int(tokens[k + 3]) for k in range(3)]
    number_of_rolls = int(tokens[6])

    for k in range(number_of_rolls):
        roll = int(tokens[k + 7])
        starts.sort()
        markers.discard(starts[0])
        markers.add(starts[1])
        markers.add(starts[2])
        starts[0] = move(starts[0], roll, markers)
        markers.discard(starts[1])
        markers.discard(starts[2])

    ends = sorted(loc for loc in starts if loc != 52)
    return "GAME OVER" if not ends else " ".join(map(str, ends))


if __name__ == "__main__":
    inputs = [
        "4 14 24 1 8 12 6 6 3 5 1 5 6",
        "14 28 31 10 20 24 7 6 6 5 5 6 2 4",
        "5 30 33 3 20 24 8 6 6 6 5 6 3 4 6",
        "4 11 15 2 8 20 5 5 2 5 1 6",
        "45 50 48 42 46 40 6 3 2 6 5 4 1",
        "37 41 47 35 43 48 6 5 5 6 5 4 2",
        "13 29 39 15 21 31 10 4 5 2 4 6 6 5 5 6 5",
        "43 47 40 28 30 32 10 5 3 2 6 1 5 2 6 3 2",
        "1 5 10 2 12 8 12 5 5 4 4 3 3 2 2 1 1 6 6",
        "20 25 15 30 18 24 16 6 6 4 5 2 1 6 4 2 3 6 5 4 5 3 1",
    ]

    expected_outputs = [
        "13 15 18",
        "26 29 30",
        "20 23 24",
        "14 16 20",
        "44 46 47",
        "49 50",
        "34 35 36",
        "37 38 39",
        "9 11 12",
        "32 33 35",
    ]

    for i, (line, expected) in enumerate(zip(inputs, expected_outputs), start=1):
        actual = get_final_location(line)
        if expected == actual:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")