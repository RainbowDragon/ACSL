/**
 * ACSL 2020-2021 - Contest 3 - Multiple Arrays - Senior Division
 */

import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.StringTokenizer;

public class MultipleArraysSenior {

    private static final int[] DR = {-1, -1, -1, 0, 0, 1, 1, 1};
    private static final int[] DC = {-1, 0, 1, -1, 1, -1, 0, 1};

    private static void fillArray(String array, int[][][] boards, int rows, int cols, int index) {
        StringTokenizer st = new StringTokenizer(array);
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                boards[index][r][c] = Integer.parseInt(st.nextToken());
            }
        }
    }

    private static int findSmallest(int[][][] boards, int row, int col) {
        int smallest = Integer.MAX_VALUE;
        for (int[][] board : boards) {
            smallest = Math.min(smallest, board[row][col]);
        }
        return smallest;
    }

    /*
     * Complete the 'sumOfMinAlongPath' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts following parameters:
     *  1. STRING dim
     *  2. STRING_ARRAY arrays
     */
    static int sumOfMinAlongPath(String dim, List<String> arrays) {
        StringTokenizer st = new StringTokenizer(dim);
        int rows = Integer.parseInt(st.nextToken());
        int cols = Integer.parseInt(st.nextToken());

        int n = arrays.size();
        int[][][] boards = new int[n][rows][cols];
        for (int i = 0; i < n; i++) {
            fillArray(arrays.get(i), boards, rows, cols, i);
        }

        boolean[][] visited = new boolean[rows][cols];
        int r = 0;
        int c = 0;
        int result = 0;

        while (!visited[r][c]) {
            visited[r][c] = true;
            result += findSmallest(boards, r, c);

            Map<Integer, Integer> countMap = new HashMap<>();
            Map<Integer, int[]> firstPos = new HashMap<>();

            for (int k = 0; k < 8; k++) {
                int nr = r + DR[k];
                int nc = c + DC[k];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    for (int l = 0; l < n; l++) {
                        int val = boards[l][nr][nc];
                        int prev = countMap.getOrDefault(val, 0);
                        countMap.put(val, prev + 1);
                        if (prev == 0) {
                            firstPos.put(val, new int[]{nr, nc});
                        }
                    }
                }
            }

            int maxUnique = Integer.MIN_VALUE;
            for (Map.Entry<Integer, Integer> entry : countMap.entrySet()) {
                if (entry.getValue() == 1 && entry.getKey() > maxUnique) {
                    maxUnique = entry.getKey();
                }
            }

            int[] next = firstPos.get(maxUnique);
            r = next[0];
            c = next[1];
        }

        return result;
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {
                "3 4",
                "6 2 7 4 6 1 5 7 5 6 7 8",
                "4 8 6 4 4 5 7 2 7 6 5 4",
                "3 6 9 2 4 8 2 6 3 2 1 4",
                "4 3 5 7 6 8 9 1 2 9 3 5"
            },
            {
                "4 4",
                "5 2 8 3 1 8 5 3 0 7 1 7 9 5 8 6",
                "5 4 0 9 5 4 6 2 8 1 8 2 8 1 7 2",
                "2 7 1 8 2 8 5 8 2 8 4 5 9 0 4 5"
            },
            {
                "5 3",
                "9 9 9 8 8 8 7 7 7 6 6 6 5 5 5",
                "5 6 7 8 5 5 6 7 8 9 5 6 7 8 9",
                "5 6 3 2 1 9 4 3 2 1 5 4 3 2 1",
                "5 5 5 6 6 6 7 7 7 8 8 8 9 9 9",
                "1 2 3 4 5 6 7 8 9 8 7 6 5 4 3"
            },
            {
                "3 5",
                "5 3 4 5 6 7 8 9 8 7 6 5 4 3 2",
                "1 3 5 7 9 7 5 9 1 2 4 3 8 6 4",
                "3 2 4 5 1 6 5 8 9 2 3 8 1 4 6"
            },
            {
                "5 3",
                "8 6 4 2 5 2 4 6 8 7 8 6 4 2 0",
                "7 9 7 5 3 8 3 6 7 9 1 9 7 5 3",
                "5 2 3 4 8 6 7 8 9 5 2 3 4 5 6",
                "9 4 9 2 3 9 1 8 7 6 5 4 3 2 8",
                "1 5 4 7 8 9 3 2 1 4 5 6 9 8 7"
            },
            {
                "5 6",
                "3 1 4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 3 8 3 2 7",
                "7 2 3 8 3 3 4 6 2 6 4 8 3 2 3 9 7 9 8 5 3 5 6 2 9 5 1 4 1 3",
                "6 2 8 3 1 8 5 3 6 7 1 8 6 2 5 3 1 8 5 3 4 7 6 8 6 2 8 3 1 8",
                "2 7 1 8 2 8 1 8 2 8 4 6 2 7 1 8 2 8 1 8 2 8 4 6 2 7 1 8 2 8",
                "1 4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 3 8 3 2 7 3",
                "4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 3 8 3 2 7 3 1"
            },
            {
                "5 4",
                "11 12 13 14 15 16 17 18 19 20 11 12 13 14 15 16 17 18 19 20",
                "21 22 23 24 24 14 16 18 20 18 28 38 10 12 14 12 12 12 14 14",
                "12 11 23 13 15 25 17 27 19 29 11 11 13 13 15 15 17 17 19 19",
                "21 31 15 27 11 23 27 19 23 29 31 19 18 17 16 15 14 13 12 11"
            },
            {
                "4 5",
                "-2 -1 -4 -1 -5 -9 -2 -6 -5 -3 -5 -4 -9 -7 -9 -3 -2 -3 -8 -4",
                "-6 -2 -6 -4 -3 -3 -8 -3 -2 -7 -1 -2 -4 -8 -4 -2 -1 -1 -3 -9",
                "-2 -4 -6 -8 -6 -5 -2 -3 -3 -5 -7 -9 -7 -5 -3 -5 -2 -3 -5 -7",
                "-4 -5 -2 -6 -9 -1 -3 -6 -8 -9 -1 -2 -5 -6 -2 -9 -6 -5 -3 -2",
                "-3 -1 -4 -1 -5 -9 -2 -6 -5 -3 -5 -8 -9 -7 -9 -3 -2 -3 -8 -4",
                "-6 -2 -6 -4 -3 -3 -8 -3 -2 -7 -3 -1 -8 -1 -5 -9 -2 -6 -5 -3",
                "-5 -8 -9 -7 -9 -3 -2 -3 -8 -4 -6 -2 -6 -4 -3 -3 -8 -3 -2 -7"
            }
        };

        int[] expectedOutputs = {
            6,
            12,
            6,
            17,
            9,
            14,
            60,
            -48
        };

        for (int i = 0; i < inputs.length; i++) {
            List<String> arrays = Arrays.asList(inputs[i]).subList(1, inputs[i].length);
            int actual = sumOfMinAlongPath(inputs[i][0], arrays);
            if (expectedOutputs[i] == actual) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}