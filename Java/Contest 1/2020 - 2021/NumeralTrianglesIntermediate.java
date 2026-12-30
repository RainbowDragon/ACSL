/**
 * ACSL 2020-2021 - Contest 1 - Numeral Triangles - Intermediate Division
 */

public class NumeralTrianglesIntermediate {

    /*
     * Complete the 'sumOfLastRow' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts following parameters:
     *  1. INTEGER s
     *  2. INTEGER d
     *  3. INTEGER r
     */
    static int sumOfLastRow(int s, int d, int r) {
        long numbersToSkip = (long) r * (r - 1) / 2;
        long start = octToDecimal(s);
        long delta = octToDecimal(d);
        long current = start + delta * numbersToSkip;

        int sum = 0;
        for (int i = 0; i < r; i++) {
            sum += sumOfOctDigit(current);
            current += delta;
        }
        return sum;
    }

    static int octToDecimal(int octNumber) {
        int number = 0;
        int base = 1;

        while (octNumber > 0) {
            int digit = octNumber % 10;
            number += digit * base;
            base *= 8;
            octNumber /= 10;
        }
        return number;
    }

    static int sumOfOctDigit(long number) {
        int sum = 0;

        while (number > 0) {
            sum += (int) (number % 8);
            number /= 8;
        }
        return sum;
    }

    public static void main(String[] args) {
        int[][] inputs = {
            {2, 3, 5},
            {221, 2, 4},
            {1, 4, 20},
            {10, 10, 10},
            {3245, 5, 11},
            {4567, 7, 65},
            {3141, 5, 26},
            {765, 43, 21},
            {704, 1776, 20},
            {77, 7, 100}
        };

        int[] expectedOutputs = {
            36,
            38,
            230,
            99,
            178,
            1038,
            429,
            329,
            374,
            1547
        };

        for (int i = 0; i < inputs.length; i++) {
            int actual = sumOfLastRow(inputs[i][0], inputs[i][1], inputs[i][2]);
            if (actual == expectedOutputs[i]) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}