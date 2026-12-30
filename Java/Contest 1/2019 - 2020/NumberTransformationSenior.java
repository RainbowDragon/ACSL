/**
 * ACSL 2019-2020 - Contest 1 - Number Transformation - Senior Division
 */

public class NumberTransformationSenior {

    static int countPrimeFactors(long num) {
        int count = 0;

        if (num % 2 == 0) {
            count++;
            while (num % 2 == 0) {
                num /= 2;
            }
        }

        for (long i = 3; i * i <= num; i += 2) {
            if (num % i == 0) {
                count++;
                while (num % i == 0) {
                    num /= i;
                }
            }
        }

        if (num > 1) {
            count++;
        }

        return count;
    }

    static String transformNumber(long num, int pos) {
        String s = Long.toString(num);
        int pivotIdx = s.length() - pos;
        int pivot = s.charAt(pivotIdx) - '0';
        int primeFactorCount = countPrimeFactors(num);

        StringBuilder result = new StringBuilder();
        for (int i = 0; i < s.length(); i++) {
            int digit = s.charAt(i) - '0';
            if (i < pivotIdx) {
                result.append(digit + pivot);
            } else if (i == pivotIdx) {
                result.append(primeFactorCount);
            } else {
                result.append(Math.abs(digit - pivot));
            }
        }

        return result.toString();
    }

    public static void main(String[] args) {
        long[][] inputs = {
            {102438L, 3},
            {4329L, 1},
            {6710L, 2},
            {16807L, 1},
            {60098065452L, 7},
            {43287L, 3},
            {72431685L, 1},
            {246897531573L, 12},
            {96783L, 5},
            {16058314729L, 3}
        };

        String[] expectedOutputs = {
            "546414",
            "1312113",
            "7841",
            "8131571",
            "1488173823436",
            "65365",
            "12798611133",
            "424675311351",
            "23216",
            "8137121510811152"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = transformNumber(inputs[i][0], (int) inputs[i][1]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}