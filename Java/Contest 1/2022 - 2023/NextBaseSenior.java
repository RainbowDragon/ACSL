/**
 * ACSL 2022-2023 - Contest 1 - Next Base - Senior Division
 */

public class NextBaseSenior {

    /*
     * Complete the 'findModeCount' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts following parameters:
     *  1. INTEGER num
     *  2. INTEGER base
     *  3. STRING start
     */
    static int findModeCount(int num, int base, String start) {
        int[] counts = new int[base];
        long startValue = Long.parseLong(start, base);

        for (int i = 0; i < num; i++) {
            long number = startValue + i;
            while (number > 0) {
                counts[(int) (number % base)]++;
                number /= base;
            }
        }

        int result = 0;
        for (int count : counts) {
            result = Math.max(result, count);
        }

        return result;
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"15", "8", "2"},
            {"25", "2", "1111011"},
            {"20", "12", "9AB"},
            {"10", "16", "ABCDEF"},
            {"1000", "2", "1"},
            {"50", "4", "12"},
            {"75", "9", "384"},
            {"500", "14", "9CBA"},
            {"700", "11", "AAA0"},
            {"25", "2", "110000111010"}
        };

        int[] expectedOutputs = {
            9,
            105,
            14,
            10,
            4938,
            42,
            88,
            336,
            940,
            165
        };

        for (int i = 0; i < inputs.length; i++) {
            int actual = findModeCount(
                Integer.parseInt(inputs[i][0]),
                Integer.parseInt(inputs[i][1]),
                inputs[i][2]
            );
            if (actual == expectedOutputs[i]) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}