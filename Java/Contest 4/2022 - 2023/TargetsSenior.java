/**
 * ACSL 2022-2023 - Contest 4 - Targets - Senior Division
 */

public class TargetsSenior {

    private static final int[] DR = {0, -1, 0, 1, -1, -1, 1, 1};
    private static final int[] DC = {-1, 0, 1, 0, -1, 1, 1, -1};

    private static void updateBoard(boolean[][] grid, int size, int row, int col, int direction) {
        int sr = row;
        int sc = col;
        while (sr >= 0 && sr < size && sc >= 0 && sc < size) {
            if (grid[sr][sc]) {
                grid[sr][sc] = false;
                break;
            }
            sr += DR[direction];
            sc += DC[direction];
        }
    }

    /*
     * Complete the 'missingArrow' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. INTEGER size
     *  2. STRING targets
     *  3. STRING numbers
     *  4. STRING arrows
     */
    static String missingArrow(int size, String targets, String numbers, String arrows) {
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

        int[] rowCount = new int[size];
        int[] colCount = new int[size];
        for (int j = 0; j < size; j++) {
            rowCount[j] = numbers.charAt(j) - '0';
            colCount[j] = numbers.charAt(j + size + 1) - '0';
        }

        int[][] board = new int[size][size];
        for (int r = 0; r < size; r++) {
            for (int c = 0; c < size; c++) {
                board[r][c] = -1;
            }
        }

        if (arrows != null && !arrows.trim().isEmpty()) {
            for (String token : arrows.trim().split("\\s+")) {
                int r = token.charAt(0) - '0';
                int c = token.charAt(1) - '0';
                int d = token.charAt(2) - 'A';
                if (r >= 0 && r < size && c >= 0 && c < size) {
                    board[r][c] = d;
                }
            }
        }

        int[] rowSum = new int[size];
        int[] colSum = new int[size];
        for (int r = 0; r < size; r++) {
            for (int c = 0; c < size; c++) {
                if (board[r][c] >= 0) {
                    rowSum[r]++;
                    colSum[c]++;
                }
            }
        }

        int row = -1;
        int col = -1;
        for (int k = 0; k < size; k++) {
            if (rowSum[k] < rowCount[k]) {
                row = k;
            }
            if (colSum[k] < colCount[k]) {
                col = k;
            }
        }

        for (int r = 0; r < size; r++) {
            for (int c = 0; c < size; c++) {
                if (board[r][c] >= 0) {
                    updateBoard(grid, size, r, c, board[r][c]);
                }
            }
        }

        int direction = -1;
        for (int k = 0; k < 8; k++) {
            int sr = row;
            int sc = col;
            while (sr >= 0 && sr < size && sc >= 0 && sc < size) {
                if (grid[sr][sc]) {
                    direction = k;
                    break;
                }
                sr += DR[k];
                sc += DC[k];
            }
            if (direction != -1) {
                break;
            }
        }

        if (row == -1 || col == -1 || direction == -1) {
            return "";
        }
        return "" + row + col + (char) (direction + 'A');
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"4", "02 11 20 21", "0103 1012", "13E 30B 33E"},
            {"6", "15 23 24 32 33 34 42 43 51", "401211 401211", "00G 20G 40G 53B 02G 03D 04G 35A"},
            {"6", "00 10 13 20 21 24 30 31 43 50 53", "420113 022124", "01H 02H 03H 04H 15H 14H 45A 51B 55E 52E"},
            {"6", "02 05 13 23 12 35 24 00", "011114 410111", "14F 20F 50F 53F 51F 40F 30F"},
            {"6", "01 10 23 42 53 12 04 52 00", "200232 111024", "05H 34H 35H 54E 55E 40F 45A 41B"},
            {"6", "02 04 10 13 20 33 35 40 44 55", "202204 212122", "00C 05A 22F 25D 32E 50B 51F 53E 54C"},
            {"6", "01 10 20 21 22 23 24 31 45 51", "310123 100441", "03A 04D 05H 13A 34A 43E 44E 53A 54F"},
            {"6", "11 12 13 30 35 41 42 43 45 51 52", "323102 422102", "00G 01G 02G 10G 15D 20D 22D 23G 31D 50C"},
            {"6", "11 20 22 31 32 33 40 42 44 50 51 53", "411132 231114", "00D 01D 04H 05H 15H 21D 30D 43A 45A 52A 55A"},
            {"6", "05 11 20 21 22 23 33 42 43 52 53 54", "321312 401043", "00D 02H 04H 14H 15B 24H 34H 35H 40C 50C 55A"}
        };

        String[] expectedOutputs = {
            "32E",
            "30C",
            "35H",
            "55E",
            "02D",
            "34D",
            "50B",
            "55A",
            "41H",
            "30F"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = missingArrow(
                Integer.parseInt(inputs[i][0]),
                inputs[i][1],
                inputs[i][2],
                inputs[i][3]
            );
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}