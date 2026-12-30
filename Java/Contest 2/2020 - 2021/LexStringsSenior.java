/**
 * ACSL 2020-2021 - Contest 2 - Lex Strings - Senior Division
 */

public class LexStringsSenior {

    static int getIndexOfChar(char c) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            return c;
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
        int[] charCount = new int[128];
        int maxCount = 0;

        for (int i = 0; i < s.length(); i++) {
            int index = getIndexOfChar(s.charAt(i));
            if (index != -1) {
                charCount[index]++;
                maxCount = Math.max(maxCount, charCount[index]);
            }
        }

        StringBuilder[] blocks = new StringBuilder[maxCount + 1];
        for (int i = 0; i < 128; i++) {
            int count = charCount[i];
            if (count > 0) {
                if (blocks[count] == null) {
                    blocks[count] = new StringBuilder();
                }
                blocks[count].append((char) i);
            }
        }

        StringBuilder sb = new StringBuilder();
        boolean ascending = true;

        for (int i = maxCount; i > 0; i--) {
            if (blocks[i] != null) {
                if (!sb.isEmpty()) {
                    sb.append(',');
                }
                sb.append(i);
                sb.append(ascending ? blocks[i] : blocks[i].reverse());
                ascending = !ascending;
            }
        }

        return sb.toString();
    }

    public static void main(String[] args) {
        String[] inputs = {
            "This is an Example of Sorting an interesting string",
            "HackerRank.com was used for the ACSL Finals this year.",
            "The digits of PI are 3.141592653.",
            "She sells seashells by the seashore.",
            "Programming languages include Java, Python, C++, Visual BASIC, Ruby, and Scratch.",
            "COVID-19 is a global pandemic and a virus that changed everything in the entire world.",
            "The Computer Science Teacher Association had a virtual Conference in 2020.",
            "The digits of PI are 3.14159265358979323846264778327, not rounded.",
            "Peter Piper picked a peck of pickled peppers. How many pickled peppers did Peter Piper pick?",
            "There are 10 kinds of people: those who know binary and those who don't."
        };

        String[] expectedOutputs = {
            "6in,4ts,3aegr,2o,1ESTfhlmpx",
            "5a,4se,3r,2tonkihc,1ACFHLRSdflmuwy",
            "2135ei,1tsrohgfdaTPI9642",
            "7es,4lh,2a,1ytrobS",
            "8a,5n,4gu,3rlic,2CPSdehmosty,1vbVRJIBA",
            "7ae,6ni,5t,4rhd,3gl,2vsoc,119CDIOVbmpuwy",
            "9e,5nica,4or,3th,202CTsu,1vpmlfdSA",
            "53,472,345689deo,2trni1,1IPTafghsu",
            "14e,13p,7i,6r,5cdk,4P,2alost,1ywnmfH",
            "8o,7e,5hn,3wtsrda,2ikp,1ylfbT10"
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