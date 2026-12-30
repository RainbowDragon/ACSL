/**
 * ACSL 2021-2022 - Contest 3 - Fibonacci & Pascal - Intermediate Division
 */

public class FibonacciPascalIntermediate {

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
     * Complete the 'findOddEvenMax' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts INTEGER fibNumber as parameter.
     */
    static String findOddEvenMax(int fibNumber) {
        int n = getFibonacciIndex(fibNumber);
        int k = 0;

        int oddCount = 1;
        int evenCount = 0;
        long maxVal = 1;
        long current = 1;

        while (k + 1 < n) {
            current = (current * (n - k) * (n - k - 1)) / ((long) n * (k + 1));
            n--;
            k++;
            if (current % 2 == 0) {
                evenCount++;
            } else {
                oddCount++;
            }
            maxVal = Math.max(maxVal, current);
        }

        return oddCount + " " + evenCount + " " + maxVal;
    }

    public static void main(String[] args) {
        int[] inputs = {
            8,
            89,
            610,
            10946,
            317811,
            55,
            1597,
            832040,
            9227465,
            1836311903
        };

        String[] expectedOutputs = {
            "2 1 4",
            "5 1 35",
            "4 4 210",
            "8 3 3003",
            "3 11 77520",
            "3 2 21",
            "5 4 495",
            "4 11 203490",
            "9 9 2042975",
            "7 16 354817320"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = findOddEvenMax(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}