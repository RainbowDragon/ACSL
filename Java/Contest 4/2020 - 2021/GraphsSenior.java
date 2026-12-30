/**
 * ACSL 2020-2021 - Contest 4 - Graphs - Senior Division
 */

import java.util.StringTokenizer;

public class GraphsSenior {

    private static long dfs(
            boolean[][] graph,
            boolean[] visited,
            int node,
            int depth,
            int targetLength,
            long currentVal
    ) {
        if (depth == targetLength) {
            return currentVal;
        }

        long sum = 0;
        for (int next = 1; next < 10; next++) {
            if (graph[node][next] && !visited[next]) {
                visited[next] = true;
                sum += dfs(graph, visited, next, depth + 1, targetLength, currentVal * 10 + next);
                visited[next] = false;
            }
        }
        return sum;
    }

    /*
     * Complete the 'sumPathsOfLengthN' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts following parameters:
     *  1. INTEGER length
     *  2. STRING edges
     */
    static long sumPathsOfLengthN(int length, String edges) {
        boolean[][] graph = new boolean[10][10];
        StringTokenizer st = new StringTokenizer(edges);
        while (st.hasMoreTokens()) {
            int number = Integer.parseInt(st.nextToken());
            graph[number / 10][number % 10] = true;
        }

        boolean[] visited = new boolean[10];
        long total = 0;
        for (int start = 1; start < 10; start++) {
            visited[start] = true;
            total += dfs(graph, visited, start, 0, length, start);
            visited[start] = false;
        }

        return total;
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"2", "12 23 34 41 31"},
            {"3", "12 23 34 41 13 32"},
            {"4", "67 75 54 12 13 23 31 34 41 45 56"},
            {"3", "34 45 56 63 64 61 13"},
            {"2", "12 21 13 15 53 33"},
            {"2", "12 31 41 42 43 45 51 63 64 56 16"},
            {"3", "12 13 22 23 24 34 42 98 71 87 17 96 67"},
            {"4", "12 14 21 24 25 32 41 43 59 65 91 87 76 95"},
            {"3", "11 12 14 15 23 25 31 43 45 51 52 68 79 87 89"},
            {"2", "55 77 45 54"}
        };

        long[] expectedOutputs = {
            1653L,
            15242L,
            356313L,
            37651L,
            581L,
            8478L,
            74349L,
            754366L,
            59578L,
            0L
        };

        for (int i = 0; i < inputs.length; i++) {
            long actual = sumPathsOfLengthN(Integer.parseInt(inputs[i][0]), inputs[i][1]);
            if (expectedOutputs[i] == actual) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}