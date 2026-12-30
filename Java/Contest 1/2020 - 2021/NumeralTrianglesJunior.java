/**
 * ACSL 2020-2021 - Contest 1 - Numeral Triangles - Junior Division
 */

public class NumeralTrianglesJunior {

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
        int start = transformToSingleDigit(s);
        int step = transformToSingleDigit(d);
        int current = transformToSingleDigit((int) (start + (numbersToSkip % 9) * step));

        int sum = 0;
        for (int i = 0; i < r; i++) {
            sum += current;
            current = transformToSingleDigit(current + step);
        }
        return sum;
    }

    static int transformToSingleDigit(int number) {
        return (number - 1) % 9 + 1;
    }

    public static void main(String[] args) {
        int[][] inputs = {
            {2, 3, 5},
            {221, 2, 4},
            {184, 231, 35},
            {71, 5, 27},
            {1, 24, 100},
            {599, 23, 43},
            {4326, 1234, 80},
            {704, 1776, 200},
            {6283, 185, 31},
            {3141, 59, 26}
        };

        int[] expectedOutputs = {
            28,
            17,
            140,
            135,
            397,
            218,
            399,
            1003,
            154,
            126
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