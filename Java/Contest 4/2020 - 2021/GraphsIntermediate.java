/**
 * ACSL 2020-2021 - Contest 4 - Graphs - Intermediate Division
 */

import java.util.StringTokenizer;

public class GraphsIntermediate {

    /*
     * Complete the 'sumPathsOfLength2' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts STRING edges as parameter.
     */
    static int sumPathsOfLength2(String edges) {
        boolean[][] graph = new boolean[10][10];

        StringTokenizer st = new StringTokenizer(edges);
        while (st.hasMoreTokens()) {
            int number = Integer.parseInt(st.nextToken());
            graph[number / 10][number % 10] = true;
        }

        int result = 0;
        for (int i = 1; i < 10; i++) {
            for (int j = 1; j < 10; j++) {
                if (i == j || !graph[i][j]) {
                    continue;
                }
                for (int k = 1; k < 10; k++) {
                    if (k != i && k != j && graph[j][k]) {
                        result += i * 100 + j * 10 + k;
                    }
                }
            }
        }

        return result;
    }

    public static void main(String[] args) {
        String[] inputs = {
            "12 23 34 41 31",
            "12 23 34 41 13 32",
            "76 75 12 13 23 31 34 41 56",
            "34 45 56 63 64 61 13",
            "12 21 13 15 53 33",
            "12 31 41 42 43 45 51 63 64 56 16",
            "12 13 22 23 24 34 42 98 71 87 17 96 67",
            "12 14 21 24 25 32 41 43 59 65 91 87 76 95",
            "11 12 14 15 23 25 31 43 45 51 52 68 79 87 89",
            "55 77 45 54"
        };

        int[] expectedOutputs = {
            1653,
            1789,
            2956,
            4515,
            581,
            8478,
            6301,
            7880,
            7249,
            0
        };

        for (int i = 0; i < inputs.length; i++) {
            int actual = sumPathsOfLength2(inputs[i]);
            if (expectedOutputs[i] == actual) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}