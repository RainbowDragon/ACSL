/**
 * ACSL 2022-2023 - Contest 4 - Targets - Junior Division
 */

public class TargetsJunior {

    private static final int[] DR = {0, -1, 0, 1, -1, -1, 1, 1};
    private static final int[] DC = {-1, 0, 1, 0, -1, 1, 1, -1};

    private static void updateMostTargets(
            boolean[][] grid,
            int size,
            int row,
            int col,
            int[] bestCount,
            String[] bestLabel
    ) {
        for (int k = 0; k < 8; k++) {
            int count = 0;
            boolean inTarget = false;
            int sr = row;
            int sc = col;

            while (sr >= 0 && sr < size && sc >= 0 && sc < size) {
                boolean hasTarget = grid[sr][sc];
                if (!inTarget) {
                    if (hasTarget) {
                        inTarget = true;
                        count++;
                    }
                } else if (hasTarget) {
                    count++;
                } else {
                    break;
                }

                sr += DR[k];
                sc += DC[k];
            }

            if (count > bestCount[0]) {
                bestCount[0] = count;
                bestLabel[0] = "" + row + col + (char) ('A' + k);
            }
        }
    }

    /*
     * Complete the 'arrowForMostTargets' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. INTEGER size
     *  2. STRING targets
     */
    static String arrowForMostTargets(int size, String targets) {
        boolean[][] grid = new boolean[size][size];

        if (targets != null && !targets.trim().isEmpty()) {
            for (String token : targets.trim().split("\\s+")) {
                int number = Integer.parseInt(token);
                int row = number / 10;
                int col = number % 10;
                if (row >= 0 && row < size && col >= 0 && col < size) {
                    grid[row][col] = true;
                }
            }
        }

        int[] bestCount = {-1};
        String[] bestLabel = {""};

        for (int j = 0; j < size; j++) {
            updateMostTargets(grid, size, 0, j, bestCount, bestLabel);
        }

        for (int j = 1; j < size - 1; j++) {
            updateMostTargets(grid, size, j, 0, bestCount, bestLabel);
            updateMostTargets(grid, size, j, size - 1, bestCount, bestLabel);
        }

        for (int j = 0; j < size; j++) {
            updateMostTargets(grid, size, size - 1, j, bestCount, bestLabel);
        }

        return bestLabel[0];
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"6", "13 21 41 42 44"},
            {"5", "31 21 13 32 11 12"},
            {"10", "81 84 86 87 88 71 73 75 77 32 33 45 47 48 11 13 15 16"},
            {"8", "65 45 55 32 42 54 13 14 41 61 24"},
            {"4", "12 22 21"},
            {"9", "11 14 17 33 44 24 31 35 37 45 41 53 57 62 64 66 71 77"},
            {"7", "15 23 24 32 35 31 45 55 44"},
            {"6", "43 33 44 14 23 41"},
            {"10", "25 71 82 63 54 45 56 75 77 88 21 24 26 27 28 12 13 15 34 35 33 37"},
            {"8", "12 13 16 21 22 31 34 35 36 45 43 41 52 54 56 66 65 64 63 61"}
        };

        String[] expectedOutputs = {
            "40C",
            "01D",
            "89A",
            "05D",
            "02D",
            "80F",
            "65B",
            "03D",
            "29A",
            "27H"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = arrowForMostTargets(Integer.parseInt(inputs[i][0]), inputs[i][1]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}