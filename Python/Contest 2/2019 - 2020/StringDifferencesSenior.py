#
# ACSL 2019-2020 - Contest 2 - String Differences - Senior Division
#

def get_upper_case_string(s):
    return "".join(ch for ch in s.upper() if "A" <= ch <= "Z")


def get_longest_common_substring(s1, s2):
    m, n = len(s1), len(s2)
    dp = [0] * (n + 1)
    best_len = 0
    best_sub = ""

    for i in range(1, m + 1):
        prev = 0
        for j in range(1, n + 1):
            temp = dp[j]
            if s1[i - 1] == s2[j - 1]:
                dp[j] = prev + 1
                if dp[j] > best_len:
                    best_len = dp[j]
                    best_sub = s1[i - best_len:i]
                elif dp[j] == best_len:
                    candidate = s1[i - best_len:i]
                    if candidate < best_sub:
                        best_sub = candidate
            else:
                dp[j] = 0
            prev = temp

    return best_sub


def get_difference_factor(s1, s2):
    common = get_longest_common_substring(s1, s2)
    length = len(common)

    if length == 0:
        return 0

    i1 = s1.index(common)
    i2 = s2.index(common)

    left_count = get_difference_factor(s1[:i1], s2[:i2])
    right_count = get_difference_factor(s1[i1 + length:], s2[i2 + length:])
    return left_count + length + right_count


def difference_factor(s1, s2):
    return get_difference_factor(
        get_upper_case_string(s1),
        get_upper_case_string(s2),
    )


if __name__ == "__main__":
    inputs = [
        (
            "I am going home now",
            "I will go home now",
        ),
        (
            "The big black bear bit a big black bug",
            "The big black bug bled black blood",
        ),
        (
            "Complementary angle measures sum to 90 degrees.",
            "The measures of supplementary angles add to 180 degrees.",
        ),
        (
            "A Tale of Two Cities was published by Dickens in 1859.",
            "In 1839, Charles Dickens published Nicholas Nickleby.",
        ),
        (
            "Connecticut is The Constitution State.",
            "Hartford is the capital of Connecticut.",
        ),
        (
            "To be or not to be, that is the question.",
            "To err is human; to really foul things up requires a computer.",
        ),
        (
            "The Pythagorean Theorem says that the sum of the squares of the two legs equals the square of the hypotenuse.",
            "To find a leg using the Pythagorean Theorem, take the square root of the hypotenuse squared minus the other leg squared.",
        ),
        (
            "Uncle Tom's Cabin was published by Harriet Beecher Stowe in 1852.",
            "In 1876, Mark Twain published The Adventures of Tom Sawyer.",
        ),
        (
            "Once upon a midnight dreary while I pondered weak and weary,",
            "Over many a quaint and curious volume of forgotten lore.",
        ),
        (
            "A tutor who tooted the flute tried to tutor two tooters to toot!",
            "Is it harder to toot or to tutor two tooters to toot?",
        ),
    ]

    expected_outputs = [
        10,
        19,
        26,
        18,
        11,
        14,
        50,
        20,
        9,
        31,
    ]

    for i, ((s1, s2), expected) in enumerate(
        zip(inputs, expected_outputs), start=1
    ):
        actual = difference_factor(s1, s2)
        if actual == expected:
            print(f"Test Case {i}: Passed!")
        else:
            print(f"Test Case {i}: Failed! Expected {expected}, got {actual}")