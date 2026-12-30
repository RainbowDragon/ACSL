/**
 * ACSL 2022-2023 - Contest 2 - Binary Counting - Intermediate Division
 */

public class BinaryCountingIntermediate {

    /*
     * Complete the 'findLastBinary' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts STRING s as parameter.
     */
    static int findLastBinary(String s) {
        StringBuilder sb = new StringBuilder(s.length() * 8);
        for (int i = 0; i < s.length(); i++) {
            sb.append(Integer.toBinaryString(0x100 | s.charAt(i)).substring(1));
        }

        int number = 0;
        while (true) {
            String target = Integer.toBinaryString(number);
            int first = sb.indexOf(target);
            if (first == -1) {
                return number - 1;
            }
            sb.delete(first, first + target.length());

            int last = sb.lastIndexOf(target);
            if (last != -1) {
                sb.delete(last, last + target.length());
            }

            number++;
        }
    }

    public static void main(String[] args) {
        String[] inputs = {
            "Roses are red.",
            "A is Alpha; B is Bravo; C is Charlie.",
            "A stitch in time saves nine.",
            "1, 2: Buckle my shoe! 3, 4: Shut the door!",
            "Is HackerRank the platform used by ACSL?",
            "The quick brown fox jumped over the lazy dogs.",
            "ACSL is 45 years old and going strong.",
            "What was the first computer programming language you learned?",
            "Supercalifragilisticexpialidocious!",
            "Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz."
        };

        int[] expectedOutputs = {
            12,
            20,
            14,
            22,
            27,
            29,
            27,
            30,
            20,
            26
        };

        for (int i = 0; i < inputs.length; i++) {
            int actual = findLastBinary(inputs[i]);
            if (actual == expectedOutputs[i]) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}