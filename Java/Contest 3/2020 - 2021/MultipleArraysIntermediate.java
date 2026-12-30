/**
 * ACSL 2020-2021 - Contest 3 - Multiple Arrays - Intermediate Division
 */

import java.util.StringTokenizer;

public class MultipleArraysIntermediate {

    private static void fillArray(String array, int[][][] arrays, int rows, int cols, int index) {
        StringTokenizer st = new StringTokenizer(array);
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                arrays[index][r][c] = Integer.parseInt(st.nextToken());
            }
        }
    }

    private static int findSmallest(int[][][] arrays, int row, int col) {
        return Math.min(arrays[0][row][col], Math.min(arrays[1][row][col], arrays[2][row][col]));
    }

    /*
     * Complete the 'sumSmallestInVisitedCells' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts following parameters:
     *  1. STRING rowsCols
     *  2. STRING array1
     *  3. STRING array2
     *  4. STRING array3
     */
    static int sumSmallestInVisitedCells(String rowsCols, String array1, String array2, String array3) {
        StringTokenizer st = new StringTokenizer(rowsCols);
        int rows = Integer.parseInt(st.nextToken());
        int cols = Integer.parseInt(st.nextToken());

        int[][][] arrays = new int[3][rows][cols];
        fillArray(array1, arrays, rows, cols, 0);
        fillArray(array2, arrays, rows, cols, 1);
        fillArray(array3, arrays, rows, cols, 2);

        int r = 0;
        int c = 0;
        int result = findSmallest(arrays, r, c);

        while (r + 1 < rows && c + 1 < cols) {
            int curMax = Integer.MIN_VALUE;
            int maxCount = 0;
            int nextR = r;
            int nextC = c;

            for (int k = 0; k < 3; k++) {
                int rightVal = arrays[k][r][c + 1];
                if (rightVal > curMax) {
                    curMax = rightVal;
                    maxCount = 1;
                    nextR = r;
                    nextC = c + 1;
                } else if (rightVal == curMax) {
                    maxCount++;
                }

                int downVal = arrays[k][r + 1][c];
                if (downVal > curMax) {
                    curMax = downVal;
                    maxCount = 1;
                    nextR = r + 1;
                    nextC = c;
                } else if (downVal == curMax) {
                    maxCount++;
                }
            }

            if (maxCount == 1) {
                r = nextR;
                c = nextC;
            } else {
                r++;
                c++;
            }

            result += findSmallest(arrays, r, c);
        }

        return result;
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {
                "3 4",
                "1 2 3 4 7 7 8 9 5 6 7 8",
                "6 8 6 4 4 5 3 2 8 3 1 9",
                "3 6 7 3 4 6 2 1 3 2 5 5"
            },
            {
                "4 2",
                "31 17 24 19 15 29 22 26",
                "25 13 25 18 19 27 19 13",
                "12 15 17 18 29 16 25 20"
            },
            {
                "4 5",
                "3 1 4 1 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4",
                "6 2 6 4 3 3 8 3 2 7 7 2 3 8 3 3 4 6 2 6",
                "5 8 3 2 3 9 7 9 8 5 3 5 6 2 9 5 1 4 1 3"
            },
            {
                "4 3",
                "3 1 4 1 5 2 2 6 5 3 5 8",
                "9 7 1 3 2 6 8 4 6 2 6 4",
                "3 2 1 3 2 1 1 2 3 1 2 3"
            },
            {
                "4 6",
                "4 8 3 7 1 6 7 6 2 4 3 3 7 5 1 0 5 8 2 0 9 5 3 2",
                "4 4 5 9 2 3 0 2 1 9 6 4 0 6 2 8 4 2 0 8 9 3 5 2",
                "6 9 5 0 3 4 8 7 5 3 4 2 1 1 7 10 6 7 9 3 1 2 3 2"
            },
            {
                "5 3",
                "31 41 59 26 53 58 97 93 23 84 62 64 33 83 27",
                "95 28 84 19 71 69 39 93 75 10 85 20 97 49 44",
                "59 23 78 61 40 62 97 20 49 98 62 80 34 83 53"
            },
            {
                "4 5",
                "-3 -1 -4 -1 -5 -9 -2 -6 -5 -3 -5 -8 -9 -7 -4 -3 -5 -3 -8 -4",
                "-6 -2 -6 -4 -3 -3 -8 -3 -2 -7 -9 -5 -2 -8 -8 -4 -4 -9 -7 -1",
                "-6 -9 -3 -9 -9 -3 -7 -5 -1 -5 -8 -2 -9 -7 -4 -9 -4 -4 -5 -9"
            },
            {
                "5 5",
                "1 2 3 4 5 6 7 8 9 10 11 12 13 12 11 10 9 8 7 8 5 4 3 2 1",
                "2 4 6 8 10 12 14 16 18 20 22 20 18 16 14 12 10 8 26 4 2 4 6 8 10",
                "1 3 5 7 9 11 13 15 17 19 21 23 25 23 21 19 17 15 13 1 9 7 5 3 1"
            }
        };

        int[] expectedOutputs = {
            6,
            60,
            16,
            9,
            11,
            159,
            -49,
            63
        };

        for (int i = 0; i < inputs.length; i++) {
            int actual = sumSmallestInVisitedCells(inputs[i][0], inputs[i][1], inputs[i][2], inputs[i][3]);
            if (expectedOutputs[i] == actual) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}