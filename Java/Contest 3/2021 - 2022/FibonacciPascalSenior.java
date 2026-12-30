/**
 * ACSL 2021-2022 - Contest 3 - Fibonacci & Pascal - Senior Division
 */

import java.util.HashMap;
import java.util.Map;

public class FibonacciPascalSenior {

    private static int getFibonacciIndex(long fibNumber) {
        int index = 1;
        long first = 1;
        long second = 1;

        while (second < fibNumber) {
            long temp = first;
            first = second;
            second += temp;
            index++;
        }

        return index;
    }

    /*
     * Complete the 'countUniqueValues' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts LONG_INTEGER fibNumber as parameter.
     */
    static int countUniqueValues(long fibNumber) {
        int index = getFibonacciIndex(fibNumber);
        Map<Long, Integer> countMap = new HashMap<>();

        for (int k = 1; k <= index; k++) {
            int i = 0;
            int n = k;
            long current = 1;
            countMap.merge(current, 1, Integer::sum);

            while (i + 1 < n) {
                current = (current * (n - i) * (n - i - 1)) / ((long) n * (i + 1));
                n--;
                i++;
                countMap.merge(current, 1, Integer::sum);
            }
        }

        int result = 0;
        for (int count : countMap.values()) {
            if (count == 1) {
                result++;
            }
        }

        return result;
    }

    public static void main(String[] args) {
        long[] inputs = {
            8L,
            89L,
            610L,
            10946L,
            317811L,
            55L,
            1597L,
            832040L,
            9227465L,
            1836311903L
        };

        int[] expectedOutputs = {
            2,
            8,
            16,
            31,
            58,
            6,
            21,
            67,
            96,
            171
        };

        for (int i = 0; i < inputs.length; i++) {
            int actual = countUniqueValues(inputs[i]);
            if (expectedOutputs[i] == actual) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}