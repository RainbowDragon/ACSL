/**
 * ACSL 2021-2022 - Contest 3 - Fibonacci & Pascal - Junior Division
 */

public class FibonacciPascalJunior {

    private static int getFibonacciIndex(int fibNumber) {
        int index = 1;
        int first = 1;
        int second = 1;

        while (second < fibNumber) {
            int temp = first;
            first = second;
            second += temp;
            index++;
        }

        return index;
    }

    /*
     * Complete the 'printNumbers' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts INTEGER fibNumber as parameter.
     */
    static String printNumbers(int fibNumber) {
        int n = getFibonacciIndex(fibNumber);
        int k = 0;
        long current = 1;

        StringBuilder sb = new StringBuilder();
        sb.append(current);

        while (k + 1 < n) {
            current = (current * (n - k) * (n - k - 1)) / ((long) n * (k + 1));
            n--;
            k++;
            sb.append(' ').append(current);
        }

        return sb.toString();
    }

    public static void main(String[] args) {
        int[] inputs = {
            8,
            89,
            610,
            10946,
            317811,
            2,
            55,
            1597,
            17711,
            832040
        };

        String[] expectedOutputs = {
            "1 4 3",
            "1 9 28 35 15 1",
            "1 13 66 165 210 126 28 1",
            "1 19 153 680 1820 3003 3003 1716 495 55 1",
            "1 26 300 2024 8855 26334 54264 77520 75582 48620 19448 4368 455 14",
            "1 1",
            "1 8 21 20 5",
            "1 15 91 286 495 462 210 36 1",
            "1 20 171 816 2380 4368 5005 3432 1287 220 11",
            "1 28 351 2600 12650 42504 100947 170544 203490 167960 92378 31824 6188 560 15"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = printNumbers(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}