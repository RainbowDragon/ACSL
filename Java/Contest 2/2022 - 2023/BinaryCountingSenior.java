/**
 * ACSL 2022-2023 - Contest 2 - Binary Counting - Senior Division
 */

public class BinaryCountingSenior {

    static int removeSequence(StringBuilder sb, int base) {
        int number = 0;
        while (true) {
            String target = Integer.toString(number, base);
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

    static String binaryToOctal(String binary) {
        if (binary.isEmpty()) {
            return "";
        }

        int pad = (3 - (binary.length() % 3)) % 3;
        String padded = "0".repeat(pad) + binary;

        StringBuilder octal = new StringBuilder(padded.length() / 3);
        for (int i = 0; i < padded.length(); i += 3) {
            int digit = (padded.charAt(i) - '0') * 4
                      + (padded.charAt(i + 1) - '0') * 2
                      + (padded.charAt(i + 2) - '0');
            if (digit != 0 || !octal.isEmpty()) {
                octal.append((char) ('0' + digit));
            }
        }

        return octal.isEmpty() ? "0" : octal.toString();
    }

    /*
     * Complete the 'findLastOctal' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts STRING s as parameter.
     */
    static int findLastOctal(String s) {
        StringBuilder binary = new StringBuilder(s.length() * 8);
        for (int i = 0; i < s.length(); i++) {
            binary.append(Integer.toBinaryString(0x100 | s.charAt(i)).substring(1));
        }

        removeSequence(binary, 2);
        String octalStr = binaryToOctal(binary.toString());
        if (octalStr.isEmpty()) {
            return -1;
        }

        return removeSequence(new StringBuilder(octalStr), 8);
    }

    public static void main(String[] args) {
        String[] inputs = {
            "Roses are red.",
            "A is for Alpha; B is for Bravo; C is for Charlie.",
            "A stitch in time saves nine.",
            "1, 2: Buckle my shoe! 3, 4: Shut the door!",
            "The quick brown fox jumped over the lazy dogs.",
            "ACSL is 45 years old and going strong.",
            "What was the first computer programming language you learned?",
            "Lions and Tigers and Bears, Oh My! This is from The Wizard of Oz.",
            "zyxwvutsrqponmlkjihgfedcba",
            "~{w|x|y|z}"
        };

        int[] expectedOutputs = {
            4,
            9,
            8,
            6,
            5,
            6,
            9,
            9,
            2,
            -1
        };

        for (int i = 0; i < inputs.length; i++) {
            int actual = findLastOctal(inputs[i]);
            if (actual == expectedOutputs[i]) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}