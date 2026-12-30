/**
 * ACSL 2023-2024 - Contest 4 - ACSL 2248 - Intermediate Division
 */

import java.util.StringTokenizer;

public class ACSL2248Intermediate {

    private static final int ROW_COUNT = 8;
    private static final int COL_COUNT = 5;
    private static final int[] DR = {0, 0, 1, 1, 1};
    private static final int[] DC = {-1, 1, -1, 0, 1};

    private static int getLastValue(int sum) {
        int lastValue = 2;
        while (lastValue < sum) {
            lastValue <<= 1;
        }
        return lastValue;
    }

    private static void replenishBoard(int[][] board, int minValue) {
        if (minValue <= 0) {
            return;
        }
        for (int i = 0; i < ROW_COUNT; i++) {
            for (int j = 0; j < COL_COUNT; j++) {
                if (board[i][j] < minValue) {
                    board[i][j] = 0;
                }
            }
        }
    }

    private static void shiftBoard(int[][] board) {
        for (int j = 0; j < COL_COUNT; j++) {
            int writeRow = ROW_COUNT - 1;
            for (int i = ROW_COUNT - 1; i >= 0; i--) {
                if (board[i][j] > 0) {
                    board[writeRow--][j] = board[i][j];
                }
            }
            while (writeRow >= 0) {
                board[writeRow--][j] = 0;
            }
        }
    }

    private static void fillBoard(int[][] board, int maxValue, int minValue) {
        int effectiveMin = Math.max(1, minValue);
        int value = maxValue;
        for (int i = 0; i < ROW_COUNT; i++) {
            for (int j = 0; j < COL_COUNT; j++) {
                if (board[i][j] == 0) {
                    board[i][j] = value;
                    value = (value > effectiveMin) ? (value >> 1) : maxValue;
                }
            }
        }
    }

    private static String getBoardAsString(int[][] board) {
        StringBuilder sb = new StringBuilder(ROW_COUNT * COL_COUNT * 4);
        for (int i = 0; i < ROW_COUNT; i++) {
            for (int j = 0; j < COL_COUNT; j++) {
                if (i > 0 || j > 0) {
                    sb.append(' ');
                }
                sb.append(board[i][j]);
            }
        }
        return sb.toString();
    }

    /*
     * Complete the 'play2248' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts STRING boardValues as parameter.
     */
    static String play2248(String boardValues) {
        if (boardValues == null || boardValues.isBlank()) {
            throw new IllegalArgumentException("boardValues must not be empty");
        }

        int[][] board = new int[ROW_COUNT][COL_COUNT];
        StringTokenizer st = new StringTokenizer(boardValues);
        int maxValue = 0;
        for (int i = 0; i < ROW_COUNT; i++) {
            for (int j = 0; j < COL_COUNT; j++) {
                if (!st.hasMoreTokens()) {
                    throw new IllegalArgumentException("Not enough board values");
                }
                board[i][j] = Integer.parseInt(st.nextToken());
                maxValue = Math.max(maxValue, board[i][j]);
            }
        }

        int sum = 0;
        int row = 0;
        int col = 0;
        boolean found = false;
        int lastValue = 0;

        for (int i = 0; i < ROW_COUNT && !found; i++) {
            for (int j = 0; j < COL_COUNT && !found; j++) {
                for (int k = 1; k < DR.length; k++) {
                    int nr = i + DR[k];
                    int nc = j + DC[k];
                    if (nr >= 0 && nr < ROW_COUNT && nc >= 0 && nc < COL_COUNT
                            && board[i][j] == board[nr][nc]) {
                        found = true;
                        row = nr;
                        col = nc;
                        lastValue = board[i][j];
                        sum += lastValue * 2;
                        board[i][j] = 0;
                        board[nr][nc] = 0;
                        break;
                    }
                }
            }
        }

        boolean extended = true;
        while (extended) {
            extended = false;
            for (int k = 0; k < DR.length; k++) {
                int nextRow = row + DR[k];
                int nextCol = col + DC[k];
                if (nextRow >= 0 && nextRow < ROW_COUNT && nextCol >= 0 && nextCol < COL_COUNT) {
                    int candidate = board[nextRow][nextCol];
                    if (candidate == lastValue || candidate == lastValue * 2) {
                        extended = true;
                        lastValue = candidate;
                        sum += lastValue;
                        row = nextRow;
                        col = nextCol;
                        board[nextRow][nextCol] = 0;
                        break;
                    }
                }
            }
        }

        board[row][col] = getLastValue(sum);

        maxValue = Math.max(maxValue, board[row][col]);
        int minValue = maxValue / 128;
        replenishBoard(board, minValue);
        shiftBoard(board);
        fillBoard(board, maxValue, minValue);

        return getBoardAsString(board);
    }

    public static void main(String[] args) {
        String[] inputs = {
            "8 128 4 128 32 16 16 4 256 16 32 4 16 64 4 8 64 64 256 8 16 2 2 256 4 32 128 2 64 8 256 32 128 16 2 8 64 64 128 32",
            "256 128 64 128 32 32 16 8 256 16 4 2 16 64 4 4 128 32 256 8 16 16 64 256 4 32 64 2 64 8 256 2 128 16 2 8 128 256 4 32",
            "256 16 256 2 32 2 32 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 2 4 8 32 128 2 16 32 64 256 4 2 128 4 8",
            "8 8 16 64 64 256 2 128 16 4 4 64 4 64 16 256 16 64 64 32 32 64 64 256 128 8 128 64 2 16 4 16 256 4 8 64 256 32 16 64",
            "4 16 8 2 32 2 2 8 32 4 2 16 16 4 128 128 32 4 2 128 128 64 8 128 128 4 2 16 32 16 8 8 128 64 32 32 8 128 2 128",
            "2 2 32 16 2 2 8 256 2 128 4 16 64 16 32 8 8 4 16 4 8 8 32 64 2 64 8 64 8 256 128 256 16 8 32 16 32 64 128 2",
            "2 4 256 128 4 256 32 8 64 64 64 128 16 256 64 64 4 4 64 64 64 4 8 64 2 32 4 2 128 256 16 64 64 2 8 256 32 32 32 2",
            "256 8 4 16 128 64 4 32 256 256 8 32 8 4 2 64 8 8 2 8 64 16 64 16 128 4 4 4 32 64 64 2 8 8 32 128 128 128 64 4",
            "256 16 256 2 32 2 32 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 2 4 8 32 128 16 16 32 64 256 4 16 128 4 8",
            "2 64 32 32 8 32 32 128 256 32 64 128 64 32 32 64 128 16 8 64 8 4 256 64 64 64 256 64 64 4 8 128 64 32 256 256 256 128 64 8"
        };

        String[] expectedOutputs = {
            "512 256 128 128 64 32 16 8 256 32 4 512 256 64 16 8 128 64 256 4 16 128 32 256 8 32 16 16 64 4 256 64 64 16 8 8 128 128 512 32",
            "1024 512 256 128 64 32 16 8 128 1024 256 512 256 256 128 32 64 32 64 32 16 16 8 256 16 32 128 64 256 8 256 128 8 64 8 8 16 1024 16 32",
            "512 256 128 64 32 16 8 4 512 32 256 128 64 32 8 16 8 256 16 16 4 512 256 64 32 256 16 128 256 128 32 32 32 32 256 4 4 512 4 8",
            "1024 512 256 128 64 32 16 8 1024 512 256 128 64 32 16 256 8 1024 512 64 256 64 256 64 128 32 16 128 64 16 8 16 64 256 8 64 1024 32 16 64",
            "512 256 128 64 32 32 16 8 4 4 4 512 256 128 128 128 64 4 32 128 512 32 8 4 128 4 16 16 128 16 8 8 128 32 32 32 8 128 64 128",
            "512 256 128 64 32 16 8 4 16 512 256 128 32 16 64 32 16 256 16 128 8 4 64 64 32 64 8 4 8 4 128 16 32 8 256 16 256 64 512 32",
            "1024 512 256 128 64 256 32 16 8 1024 64 512 256 256 128 64 64 8 32 16 64 32 16 8 1024 32 128 8 128 512 16 64 64 256 1024 256 32 32 32 8",
            "256 128 64 16 128 256 32 16 256 256 64 8 32 4 2 64 32 8 2 8 64 64 64 16 128 4 4 4 32 64 64 2 8 8 32 128 128 128 64 4",
            "256 128 64 32 32 16 8 4 16 8 2 256 256 64 16 256 16 256 2 32 2 32 128 256 2 32 2 32 32 128 2 4 32 64 256 4 128 128 4 8",
            "1024 512 256 128 64 32 32 16 8 1024 64 512 256 256 8 64 64 128 8 32 8 32 16 64 64 64 1024 64 64 64 8 128 64 32 256 256 256 128 64 8"
        };

        int passed = 0;
        for (int i = 0; i < inputs.length; i++) {
            String actual = play2248(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                passed++;
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
        System.out.printf("Summary: %d/%d passed.%n", passed, inputs.length);
    }
}