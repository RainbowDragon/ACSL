/**
 * ACSL 2020-2021 - Contest 4 - Graphs - Junior Division
 */

import java.util.StringTokenizer;

public class GraphsJunior {

    /*
     * Complete the 'findCharacteristic' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts following parameters:
     *  1. INTEGER choice
     *  2. STRING edges
     */
    static int findCharacteristic(int choice, String edges) {
        boolean[][] graph = new boolean[10][10];

        StringTokenizer st = new StringTokenizer(edges);
        while (st.hasMoreTokens()) {
            int number = Integer.parseInt(st.nextToken());
            graph[number / 10][number % 10] = true;
        }

        if (choice == 1) {
            int cycles1 = 0;
            int cycles2 = 0;
            for (int i = 1; i < 10; i++) {
                if (graph[i][i]) {
                    cycles1++;
                }
                for (int j = i + 1; j < 10; j++) {
                    if (graph[i][j] && graph[j][i]) {
                        cycles2++;
                    }
                }
            }
            return cycles1 + cycles2;
        }

        if (choice == 2) {
            int maxDegree = -1;
            int bestSum = 0;
            for (int i = 1; i < 10; i++) {
                int degree = 0;
                int edgeSum = 0;
                for (int j = 1; j < 10; j++) {
                    if (graph[i][j]) {
                        degree++;
                        edgeSum += i * 10 + j;
                    }
                }
                if (degree > maxDegree) {
                    maxDegree = degree;
                    bestSum = edgeSum;
                }
            }
            return bestSum;
        }

        if (choice == 3) {
            int paths = 0;
            for (int i = 1; i < 10; i++) {
                for (int j = 1; j < 10; j++) {
                    if (!graph[i][j]) {
                        continue;
                    }
                    for (int k = 1; k < 10; k++) {
                        if (graph[j][k]) {
                            paths++;
                        }
                    }
                }
            }
            return paths;
        }

        return 0;
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"2", "12 13 23 31 34 41"},
            {"1", "12 23 34 11 21 32 45 53 95 43 99 29 91"},
            {"3", "12 23 34 41 31 52 45 61 14 21 33 55 13 54 32 56 36"},
            {"1", "12 11 33 34 43 55 52 41 31 25 88 79 98 45 13 42 87 35 51 21 14 78"},
            {"2", "12 11 33 34 43 55 52 41 31 25 88 79 98 45 13 42 87 35 51 21 14 78"},
            {"1", "12 31 41 42 43 45 51 63 64 56 16"},
            {"2", "12 13 22 23 24 34 42 98 71 87 17 96 67"},
            {"3", "12 14 21 24 25 32 41 43 59 65 91 87 76 95"},
            {"2", "11 12 14 15 23 25 31 43 45 51 52 68 79 87 89"},
            {"3", "55 77 45 54"}
        };

        int[] expectedOutputs = {
            25,
            5,
            49,
            10,
            50,
            0,
            42,
            24,
            52,
            6
        };

        for (int i = 0; i < inputs.length; i++) {
            int actual = findCharacteristic(Integer.parseInt(inputs[i][0]), inputs[i][1]);
            if (expectedOutputs[i] == actual) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}