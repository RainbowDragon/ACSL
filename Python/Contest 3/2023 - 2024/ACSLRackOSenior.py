#
# ACSL 2023-2024 - Contest 3 - ACSL Rack-O - Senior Division
#


def _step_downs(rack):
    return sum(1 for i in range(1, len(rack)) if rack[i] < rack[i - 1])


def _interval_bounds(slots, cards, slot_idx):
    interval = cards // slots if cards % slots == 0 else cards // slots + 1
    low = slot_idx * interval + 1
    high = min(cards, (slot_idx + 1) * interval)
    return low, high


def _strategy_a(rack, cards, card):
    slots = len(rack)
    interval = cards // slots if cards % slots == 0 else cards // slots + 1
    slot_idx = min(slots - 1, (card - 1) // interval)
    low, high = _interval_bounds(slots, cards, slot_idx)

    if low <= rack[slot_idx] <= high:
        return None

    candidate = rack[:]
    candidate[slot_idx] = card
    return _step_downs(candidate), slot_idx, candidate


def _strategy_b(rack, card):
    slots = len(rack)
    for i in range(slots - 2):
        a, b, c = rack[i], rack[i + 1], rack[i + 2]
        if a < b < c:
            continue

        best_for_triple = None
        for pos in (i, i + 1, i + 2):
            candidate = rack[:]
            candidate[pos] = card
            ta, tb, tc = candidate[i], candidate[i + 1], candidate[i + 2]
            if ta < tb < tc:
                score = _step_downs(candidate)
                if best_for_triple is None or score < best_for_triple[0]:
                    best_for_triple = (score, pos, candidate)

        if best_for_triple is not None:
            return best_for_triple

    return None


#
# Complete the 'play_rack_o' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. STRING info
#  2. STRING rack
#  3. STRING pile
#
def play_rack_o(info, rack, pile):
    slots, cards = [int(x) for x in info.split()]
    rack_list = [int(x) for x in rack.split()][:slots]
    pile_list = [int(x) for x in pile.split()] if pile.strip() else []

    current_score = _step_downs(rack_list)
    if current_score == 0:
        return " ".join(str(x) for x in rack_list)

    for card in pile_list:
        cand_a = _strategy_a(rack_list, cards, card)
        cand_b = _strategy_b(rack_list, card)

        chosen = None
        if cand_a is not None and cand_a[0] <= current_score:
            if cand_b is not None and cand_b[0] < cand_a[0] and cand_b[0] <= current_score:
                chosen = cand_b
            else:
                chosen = cand_a
        elif cand_b is not None and cand_b[0] <= current_score:
            chosen = cand_b

        if chosen is not None:
            current_score, _, rack_list = chosen
            if current_score == 0:
                break

    return " ".join(str(x) for x in rack_list)


if __name__ == "__main__":
    inputs = [
        ("9 70", "40 35 30 56 32 58 44 17 45", "31 37 10 28 21 62 7 64 16 12"),
        ("15 90", "15 12 18 9 28 17 46 51 7 53 65 70 74 84 47", "45 73 3 52 54 16 21 44 87 40 68 30 37"),
        ("12 130", "20 110 30 16 84 40 91 69 75 7 81 15", "33 47 114 55 35 71 25 123 51 23 34 10 100 77 36 115"),
        ("8 100", "6 13 47 62 32 70 76 12", "3 67 80 10 39 44 2 43 90 85 21 63 4 52"),
        ("12 110", "44 35 22 25 79 100 85 69 87 3 56 28", "97 10 48 43 42 21 81 47 86 88 80 54 24 50"),
        ("9 140", "74 135 61 45 92 122 14 98 138", "105 60 66 116 5 106 97 85 18 139 96"),
        ("15 75", "27 43 24 9 70 64 3 33 30 63 11 1 25 12 35", "69 15 10 2 34 66 21 49 23 51 5 57 38 40 53"),
        ("11 85", "68 52 8 25 22 18 29 16 74 48 34", "30 43 6 77 7 28 73 9 27 54 71 79 42 49"),
        ("15 60", "2 10 13 19 20 26 30 34 39 41 47 48 52 58 60", "9 31 50 59 1"),
        ("10 75", "70 65 60 55 50 45 40 35 30 20", "44 10 15 46 23 72 3 68 53 37 52 75 39 51 18 71 73 62"),
    ]

    expected_outputs = [
        "7 10 21 31 32 37 44 62 64",
        "3 12 18 21 30 37 40 51 52 53 65 70 74 84 87",
        "10 25 30 34 35 40 47 69 75 100 114 123",
        "6 21 39 43 63 70 80 85",
        "10 35 81 86 88 24 42 80 87 97 56 28",
        "5 18 61 66 92 97 106 116 138",
        "2 43 53 9 23 64 66 10 30 49 51 57 25 34 35",
        "6 7 8 25 30 43 54 71 74 77 79",
        "2 10 13 19 20 26 30 34 39 41 47 48 52 58 60",
        "3 10 23 46 50 51 52 53 72 75",
    ]

    for i, ((info, rack, pile), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = play_rack_o(info, rack, pile)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected '{expected}', got '{actual}'")