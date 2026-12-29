#
# ACSL 2019-2020 - Contest 2 - String Differences - Intermediate Division
#

def sameness_factor(s1, s2):
    done = False

    while not done:
        done = True
        min_len = min(len(s1), len(s2))

        new_s1 = []
        new_s2 = []
        for k in range(min_len):
            if s1[k] != s2[k]:
                new_s1.append(s1[k])
                new_s2.append(s2[k])
            else:
                done = False

        s1 = "".join(new_s1) + s1[min_len:]
        s2 = "".join(new_s2) + s2[min_len:]

        if not done:
            continue

        min_len = min(len(s1), len(s2))
        for k in range(min_len):
            if k + 1 < len(s2) and s1[k] == s2[k + 1]:
                s2 = s2[:k] + s2[k + 1:]
                done = False
                break
            if k + 1 < len(s1) and s1[k + 1] == s2[k]:
                s1 = s1[:k] + s1[k + 1:]
                done = False
                break

    min_len = min(len(s1), len(s2))
    result = sum(ord(s1[k]) - ord(s2[k]) for k in range(min_len))
    result += abs(len(s1) - len(s2))
    return result


if __name__ == "__main__":
    test_cases = [
        ("BLAMEABLENESSES", "BLAMELESSNESSES", -35),
        ("MEZZAMINES", "RAZZMATAZZ", -5),
        ("ABBREVIATIONS", "ABBREVIATORS", -4),
        ("ABCDEFGHIJKLMNO", "ABKCLDZZHQJWWLX", -86),
        ("ABCDEFGHIJKL", "ABXEWFRRH", -52),
        ("MYARTLOLLIPOPS", "MYLARBALLOONS", 23),
        ("MASSACHUSETTSBAYCOLONY", "MINUTEMANNATIONALHISTORICALPARK", 27),
        ("LOWERMACTOWNSHIPPA", "CRANBERRYTOWNSHIPPA", 11),
        ("AMERICANCOMPUTERSCIENCELEAGUE", "NATIONALACADEMICGAMESLEAGUE", 68),
        ("ABCDEFGHIJK", "ABDCEFGKILKJMN", -9),
    ]

    for i, (s1, s2, expected) in enumerate(test_cases, start=1):
        actual = sameness_factor(s1, s2)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")