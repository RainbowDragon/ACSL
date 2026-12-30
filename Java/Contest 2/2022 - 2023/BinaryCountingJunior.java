/**
 * ACSL 2022-2023 - Contest 2 - Binary Counting - Junior Division
 */

public class BinaryCountingJunior {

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
        String binaryString = sb.toString();

        int number = 0;
        while (binaryString.contains(Integer.toBinaryString(number))) {
            number++;
        }

        return number - 1;
    }

    public static void main(String[] args) {
        String[] inputs = {
            "Roses are red.",
            "A is Alpha; B is Bravo; C is Charlie.",
            "A stitch in time saves nine.",
            "1, 2: Buckle my shoe! 3, 4: Shut the door!",
            "Is HackerRank the platform used by ACSL?",
            "What was the first computer programming language you learned?",
            "Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz.",
            "Knock, knock. Who is there? Hawaii. Hawaii who? I am good, Hawaii you?",
            "How do you use HackerRank to do each ACSL competition?",
            "~{w|x|y|z}"
        };

        int[] expectedOutputs = {
            16,
            20,
            14,
            30,
            61,
            61,
            30,
            64,
            33,
            20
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