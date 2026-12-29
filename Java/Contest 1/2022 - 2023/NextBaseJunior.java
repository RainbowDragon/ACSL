/**
 * ACSL 2022-2023 - Contest 1 - Next Base - Junior Division
 */

public class NextBaseJunior {

    /*
     * Complete the 'findDigitSum' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts following parameters:
     *  1. INTEGER num
     *  2. INTEGER base
     *  3. INTEGER start
     */
    static int findDigitSum(int num, int base, long start) {
        long startValue = Long.parseLong(Long.toString(start), base);
        int result = 0;

        for (int i = 0; i < num; i++) {
            long number = startValue + i;
            while (number > 0) {
                result += (int) (number % base);
                number /= base;
            }
        }

        return result;
    }

    public static void main(String[] args) {
        long[][] input = {
            {15, 8, 2L}, {20, 3, 12L}, {25, 5, 324L}, {13, 9, 1652L}, {45, 2, 1111011L},
            {1000, 8, 10L}, {50, 4, 13L}, {75, 9, 384L}, {100, 6, 555L}, {25, 2, 1100001110L}
        };

        int[] output = {65, 64, 189, 212, 170, 10948, 225, 876, 675, 121};

        for (int i = 0; i < input.length; i++) {
            int result = findDigitSum((int) input[i][0], (int) input[i][1], input[i][2]);
            if (output[i] == result) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, output[i], result);
            }
        }
    }
}