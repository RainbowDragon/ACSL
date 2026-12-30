#
# ACSL 2023-2024 - Contest 3 - ACSL Rack-O - Intermediate Division
#


def _is_rack_in_order(rack):
    return all(rack[k] >= rack[k - 1] for k in range(1, len(rack)))


def _score_sorted_rack(rack):
    total = sum(rack)
    if not rack:
        return total

    run_len = 1
    bonus = 0
    for i in range(1, len(rack)):
        if rack[i] == rack[i - 1] + 1:
            run_len += 1
        else:
            if run_len >= 3:
                bonus += 5 * run_len
            run_len = 1
    if run_len >= 3:
        bonus += 5 * run_len

    return total + bonus


def _score_unsorted_rack(rack):
    step_downs = sum(1 for i in range(len(rack) - 1) if rack[i] > rack[i + 1])
    return -step_downs


def _update_with_rule1(rack, card):
    for k in range(1, len(rack)):
        if card + 1 == rack[k]:
            rack[k - 1] = card
            return True
    return False


def _update_with_rule2(rack, card):
    for k in range(len(rack) - 1):
        if card - 1 == rack[k]:
            rack[k + 1] = card
            return True
    return False


def _update_with_rule3(rack, card):
    for k in range(1, len(rack) - 1):
        if rack[k - 1] < card < rack[k + 1]:
            if not (rack[k - 1] < rack[k] < rack[k + 1]):
                rack[k] = card
                return True
    return False


def _update_with_rule4(rack, card):
    if len(rack) >= 2 and card < rack[1] and rack[0] > rack[1]:
        rack[0] = card
        return True
    return False


def _update_with_rule5(rack, card):
    n = len(rack)
    if n >= 2 and card > rack[n - 2] and rack[n - 1] < rack[n - 2]:
        rack[n - 1] = card
        return True
    return False


#
# Complete the 'play_rack_o' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER slots
#  2. INTEGER cards
#  3. STRING rack
#  4. STRING pile
#
def play_rack_o(slots, cards, rack, pile):
    _ = (slots, cards)
    rack_list = [int(x) for x in rack.split()]
    if _is_rack_in_order(rack_list):
        return _score_sorted_rack(rack_list)

    pile_list = [int(x) for x in pile.split()]
    for card in pile_list:
        updated = (
            _update_with_rule1(rack_list, card)
            or _update_with_rule2(rack_list, card)
            or _update_with_rule3(rack_list, card)
            or _update_with_rule4(rack_list, card)
            or _update_with_rule5(rack_list, card)
        )
        if updated and _is_rack_in_order(rack_list):
            return _score_sorted_rack(rack_list)

    return _score_unsorted_rack(rack_list)


if __name__ == "__main__":
    inputs = [
        ("10", "60", "40 35 20 56 32 58 42 17 45 34", "31 44 10 28 19 46 7 37 16 2"),
        ("15", "90", "15 12 18 9 28 17 46 51 7 53 65 70 74 84 47", "45 73 3 52 54 16 21 44 87 40 68 30 20"),
        ("12", "130", "20 110 30 16 84 40 91 69 75 7 81 15", "39 47 114 55 35 71 25 123 51 23 34 10 77 36 115"),
        ("8", "100", "6 13 47 62 32 70 76 12", "3 67 80 10 39 44 2 43 40 85 21 33 4 52"),
        ("12", "110", "44 35 22 25 79 100 85 69 87 3 56 28", "97 10 48 43 42 21 81 47 86 88 80 54 24 50"),
        ("9", "140", "74 135 61 45 92 122 14 98 138", "105 60 66 116 5 106 97 85 18 139 96"),
        ("15", "70", "27 43 24 9 70 64 3 33 30 63 11 1 25 12 35", "69 15 10 2 34 66 21 49 23 51 5 57 38 40 53"),
        ("11", "80", "68 52 8 25 22 18 29 16 74 48 34", "30 43 6 77 7 28 73 9 27 54 71 79 42 49"),
        ("15", "60", "2 10 13 19 20 26 30 34 39 41 47 48 52 58 60", "9 31 50 59 1"),
        ("10", "75", "70 65 60 55 50 45 40 35 30 20", "44 10 15 46 23 72 3 68 53 37 75 39"),
    ]

    expected_outputs = [
        341,
        752,
        656,
        421,
        -1,
        728,
        -2,
        342,
        499,
        428,
    ]

    for i, ((slots, cards, rack, pile), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = play_rack_o(int(slots), int(cards), rack, pile)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")