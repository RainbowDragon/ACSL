/**
 * ACSL 2019-2020 - Contest 2 - String Differences - Senior Division
 */

public class StringDifferencesSenior {

    static String getUpperCaseString(String s) {
        StringBuilder sb = new StringBuilder();
        s = s.toUpperCase();
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c >= 'A' && c <= 'Z') {
                sb.append(c);
            }
        }
        return sb.toString();
    }

    static String getLongestCommonSubstring(String s1, String s2) {
        int m = s1.length();
        int n = s2.length();
        int[] dp = new int[n + 1];
        int bestLen = 0;
        String bestSub = "";

        for (int i = 1; i <= m; i++) {
            int prev = 0;
            for (int j = 1; j <= n; j++) {
                int temp = dp[j];
                if (s1.charAt(i - 1) == s2.charAt(j - 1)) {
                    dp[j] = prev + 1;
                    if (dp[j] > bestLen) {
                        bestLen = dp[j];
                        bestSub = s1.substring(i - bestLen, i);
                    } else if (dp[j] == bestLen) {
                        String candidate = s1.substring(i - bestLen, i);
                        if (candidate.compareTo(bestSub) < 0) {
                            bestSub = candidate;
                        }
                    }
                } else {
                    dp[j] = 0;
                }
                prev = temp;
            }
        }

        return bestSub;
    }

    static int getDifferenceFactor(String s1, String s2) {
        String common = getLongestCommonSubstring(s1, s2);
        int len = common.length();

        if (len == 0) {
            return 0;
        }

        int i1 = s1.indexOf(common);
        int i2 = s2.indexOf(common);

        int leftCount = getDifferenceFactor(s1.substring(0, i1), s2.substring(0, i2));
        int rightCount = getDifferenceFactor(s1.substring(i1 + len), s2.substring(i2 + len));

        return leftCount + len + rightCount;
    }

    static int differenceFactor(String s1, String s2) {
        return getDifferenceFactor(getUpperCaseString(s1), getUpperCaseString(s2));
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {
                "I am going home now",
                "I will go home now"
            },
            {
                "The big black bear bit a big black bug",
                "The big black bug bled black blood"
            },
            {
                "Complementary angle measures sum to 90 degrees.",
                "The measures of supplementary angles add to 180 degrees."
            },
            {
                "A Tale of Two Cities was published by Dickens in 1859.",
                "In 1839, Charles Dickens published Nicholas Nickleby."
            },
            {
                "Connecticut is The Constitution State.",
                "Hartford is the capital of Connecticut."
            },
            {
                "To be or not to be, that is the question.",
                "To err is human; to really foul things up requires a computer."
            },
            {
                "The Pythagorean Theorem says that the sum of the squares of the two legs equals the square of the hypotenuse.",
                "To find a leg using the Pythagorean Theorem, take the square root of the hypotenuse squared minus the other leg squared."
            },
            {
                "Uncle Tom's Cabin was published by Harriet Beecher Stowe in 1852.",
                "In 1876, Mark Twain published The Adventures of Tom Sawyer."
            },
            {
                "Once upon a midnight dreary while I pondered weak and weary,",
                "Over many a quaint and curious volume of forgotten lore."
            },
            {
                "A tutor who tooted the flute tried to tutor two tooters to toot!",
                "Is it harder to toot or to tutor two tooters to toot?"
            }
        };

        int[] expectedOutputs = {
            10,
            19,
            26,
            18,
            11,
            14,
            50,
            20,
            9,
            31
        };

        for (int i = 0; i < inputs.length; i++) {
            int actual = differenceFactor(inputs[i][0], inputs[i][1]);
            if (actual == expectedOutputs[i]) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}