/**
 * ACSL 2020-2021 - Contest 2 - Lex Strings - Junior Division
 */

public class LexStringsJunior {

    static int getIndexOfChar(char c) {
        if (c >= 'A' && c <= 'Z') {
            return c - 'A';
        }
        if (c >= 'a' && c <= 'z') {
            return c - 'a';
        }
        return -1;
    }

    /*
     * Complete the 'rearrangeString' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts STRING s as parameter.
     */
    static String rearrangeString(String s) {
        int[] charCount = new int[26];
        int maxCount = 0;

        for (int i = 0; i < s.length(); i++) {
            int index = getIndexOfChar(s.charAt(i));
            if (index != -1) {
                charCount[index]++;
                maxCount = Math.max(maxCount, charCount[index]);
            }
        }

        StringBuilder sb = new StringBuilder();
        char lastChar = '\0';

        for (int j = 0; j < maxCount; j++) {
            for (int i = 0; i < 26; i++) {
                if (charCount[i] > j) {
                    char curChar = (char) ('a' + i);
                    if (lastChar != curChar) {
                        sb.append(curChar);
                        lastChar = curChar;
                    }
                }
            }
        }

        return sb.toString();
    }

    public static void main(String[] args) {
        String[] inputs = {
            "A good sorting algorithm.",
            "Tennessee is the volunteer state.",
            "Einstein was a genius.",
            "Tom Sawyer & the Mississippi River",
            "She sells seashells by the seashore.",
            "Peter Piper picked a peck of pickled peppers.",
            "Computer Science Teachers Association had a virtual Conference in 2020.",
            "HackerRank.com was used for the ACSL Finals this past year.",
            "Programming languages include Java, Python, C++, BASIC, and Scratch.",
            "COVID-19 is a global pandemic and a virus that changed everything."
        };

        String[] expectedOutputs = {
            "adghilmnorstagiortgo",
            "aehilnorstuvenstenstestete",
            "aeginstuwaeinseins",
            "aehimoprstvwyeimprsteirsisis",
            "abehlorstyaehlsehlsehlseseses",
            "acdefikloprstcdeikprceikprepepepepep",
            "acdefhilmnoprstuvacehinorstuaceinorstaceinorstaceinacece",
            "acdefhiklmnoprstuwyacefhiklnorstacehrstaersasasa",
            "abcdeghijlmnoprstuvyacdeghilmnoprstuacginrsacgnacna",
            "abcdeghilmnoprstuvyacdeghilnorstvacdeghintvadeinaia"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = rearrangeString(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}