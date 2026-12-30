/**
 * ACSL 2019-2020 - Contest 1 - Number Transformation - Intermediate Division
 */

public class NumberTransformationIntermediate {

    static long transformNumber(long num, int pos) {
        long place = 1;
        for (int i = 1; i < pos; i++) {
            place *= 10;
        }
        int pivot = (int) ((num / place) % 10);

        long result = 0;
        long base = 1;
        int index = 1;

        while (num > 0) {
            int digit = (int) (num % 10);
            if (index > pos) {
                digit = (digit + pivot) % 10;
            } else if (index < pos) {
                digit = Math.abs(digit - pivot);
            }

            result += digit * base;
            base *= 10;
            num /= 10;
            index++;
        }

        return result;
    }

    public static void main(String[] args) {
        long[][] inputs = {
            {296351L, 5},
            {762184L, 3},
            {45873216L, 7},
            {19750418L, 6},
            {386257914L, 5},
            {4318672L, 4},
            {35197545L, 1},
            {975318642L, 9},
            {9876543210L, 5},
            {314159265358L, 10}
        };

        long[] expectedOutputs = {
            193648L,
            873173L,
            95322341L,
            86727361L,
            831752441L,
            2198216L,
            80642095L,
            924681357L,
            3210941234L,
            754315221114L
        };

        for (int i = 0; i < inputs.length; i++) {
            long actual = transformNumber(inputs[i][0], (int) inputs[i][1]);
            if (actual == expectedOutputs[i]) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}