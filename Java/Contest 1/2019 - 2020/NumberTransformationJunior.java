/**
 * ACSL 2019-2020 - Contest 1 - Number Transformation - Junior Division
 */

public class NumberTransformationJunior {

    static long transformNumber(long num, int pos, int delta) {
        long place = 1;
        for (int i = 1; i < pos; i++) {
            place *= 10;
        }

        long prefix = num / (place * 10);
        int digit = (int) ((num / place) % 10);
        int newDigit;

        if (digit < 5) {
            newDigit = (digit + delta) % 10;
        } else {
            int diff = Math.abs(digit - delta);
            while (diff > 9) {
                diff /= 10;
            }
            newDigit = diff;
        }

        return (prefix * 10 + newDigit) * place;
    }

    public static void main(String[] args) {
        long[][] inputs = {
            {124987L, 2, 3},
            {540670L, 3, 9},
            {7145042L, 2, 8},
            {124987L, 2, 523},
            {4386709L, 1, 2},
            {4318762L, 4, 3},
            {72431685L, 1, 7},
            {123456789L, 7, 8},
            {9876543210L, 10, 25},
            {314159265358L, 8, 428}
        };

        long[] expectedOutputs = {
            124950L,
            540300L,
            7145020L,
            124950L,
            4386707L,
            4315000L,
            72431682L,
            121000000L,
            1000000000L,
            314140000000L
        };

        for (int i = 0; i < inputs.length; i++) {
            long actual = transformNumber(inputs[i][0], (int) inputs[i][1], (int) inputs[i][2]);
            if (actual == expectedOutputs[i]) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}