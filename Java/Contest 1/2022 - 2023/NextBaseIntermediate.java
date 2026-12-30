/**
 * ACSL 2022-2023 - Contest 1 - Next Base - Intermediate Division
 */

public class NextBaseIntermediate {

    /*
     * Complete the 'countLargestDigit' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts following parameters:
     *  1. INTEGER num
     *  2. INTEGER base
     *  3. INTEGER start
     */
    static int countLargestDigit(int num, int base, long start) {
        long startValue = Long.parseLong(Long.toString(start), base);
        int largestDigit = base - 1;
        int result = 0;

        for (int i = 0; i < num; i++) {
            long number = startValue + i;
            while (number > 0) {
                if (number % base == largestDigit) {
                    result++;
                }
                number /= base;
            }
        }

        return result;
    }

    public static void main(String[] args) {
        long[][] inputs = {
            {15, 8, 2L},
            {20, 3, 12L},
            {25, 5, 324L},
            {13, 9, 1652L},
            {45, 2, 1111011L},
            {1000, 8, 10L},
            {50, 4, 13L},
            {75, 9, 384L},
            {100, 6, 555L},
            {25, 2, 1100001110L}
        };

        int[] expectedOutputs = {
            2,
            21,
            24,
            1,
            170,
            357,
            34,
            13,
            31,
            121
        };

        for (int i = 0; i < inputs.length; i++) {
            int actual = countLargestDigit((int) inputs[i][0], (int) inputs[i][1], inputs[i][2]);
            if (actual == expectedOutputs[i]) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}