/**
 * ACSL 2023-2024 - Contest 4 - ACSL 2248 - Senior Division
 */

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.StringTokenizer;

public class ACSL2248Senior {

    private static final int ROW_COUNT = 8;
    private static final int COL_COUNT = 5;
    private static final int ROUNDS = 3;
    private static final int[] DR = {0, -1, 0, 1, -1, -1, 1, 1};
    private static final int[] DC = {-1, 0, 1, 0, -1, 1, 1, -1};

    private static final class PathCollector {
        int maxLen = 0;
        final List<String> paths = new ArrayList<>();
    }

    private static int getLastValue(int sum) {
        int lastValue = 2;
        while (lastValue < sum) {
            lastValue <<= 1;
        }
        return lastValue;
    }

    private static int getMaxValue(int[][] board) {
        int maxValue = 0;
        for (int i = 0; i < ROW_COUNT; i++) {
            for (int j = 0; j < COL_COUNT; j++) {
                maxValue = Math.max(maxValue, board[i][j]);
            }
        }
        return maxValue;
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

    private static void findAllPath(
            int[][] board,
            PathCollector collector,
            int row,
            int col,
            String path,
            boolean isFirst,
            int lastValue
    ) {
        boolean found = false;
        for (int k = 0; k < DR.length; k++) {
            int nextRow = row + DR[k];
            int nextCol = col + DC[k];
            if (nextRow < 0 || nextRow >= ROW_COUNT || nextCol < 0 || nextCol >= COL_COUNT) {
                continue;
            }

            if (isFirst) {
                if (board[nextRow][nextCol] == board[row][col]) {
                    int value = board[row][col];
                    board[row][col] = 0;
                    board[nextRow][nextCol] = 0;
                    findAllPath(
                        board,
                        collector,
                        nextRow,
                        nextCol,
                        path + row + col + " " + nextRow + nextCol,
                        false,
                        value
                    );
                    board[row][col] = value;
                    board[nextRow][nextCol] = value;
                }
            } else if (board[nextRow][nextCol] == lastValue || board[nextRow][nextCol] == lastValue * 2) {
                found = true;
                int value = board[nextRow][nextCol];
                board[nextRow][nextCol] = 0;
                findAllPath(
                    board,
                    collector,
                    nextRow,
                    nextCol,
                    path + " " + nextRow + nextCol,
                    false,
                    value
                );
                board[nextRow][nextCol] = value;
            }
        }

        if (!isFirst && !found) {
            if (path.length() > collector.maxLen) {
                collector.paths.clear();
                collector.paths.add(path);
                collector.maxLen = path.length();
            } else if (path.length() == collector.maxLen) {
                collector.paths.add(path);
            }
        }
    }

    private static void playOneRound(int[][] board) {
        PathCollector collector = new PathCollector();

        for (int i = 0; i < ROW_COUNT; i++) {
            for (int j = 0; j < COL_COUNT; j++) {
                findAllPath(board, collector, i, j, "", true, -1);
            }
        }

        if (collector.paths.isEmpty()) {
            return;
        }
        if (collector.paths.size() > 1) {
            Collections.sort(collector.paths);
        }
        String pathValues = collector.paths.get(0);

        StringTokenizer st = new StringTokenizer(pathValues);
        int sum = 0;
        int row = 0;
        int col = 0;
        while (st.hasMoreTokens()) {
            int location = Integer.parseInt(st.nextToken());
            row = location / 10;
            col = location % 10;
            sum += board[row][col];
            board[row][col] = 0;
        }

        board[row][col] = getLastValue(sum);

        int maxValue = getMaxValue(board);
        int minValue = maxValue / 128;
        replenishBoard(board, minValue);
        shiftBoard(board);
        fillBoard(board, maxValue, minValue);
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
        for (int i = 0; i < ROW_COUNT; i++) {
            for (int j = 0; j < COL_COUNT; j++) {
                if (!st.hasMoreTokens()) {
                    throw new IllegalArgumentException("Not enough board values");
                }
                board[i][j] = Integer.parseInt(st.nextToken());
            }
        }

        for (int k = 0; k < ROUNDS; k++) {
            playOneRound(board);
        }

        return getBoardAsString(board);
    }

    public static void main(String[] args) {
        String[] inputs = {
            "4 128 4 128 32 16 16 4 256 16 32 4 16 64 4 8 64 64 256 8 16 2 2 256 4 32 128 2 64 8 256 32 128 16 2 8 32 32 4 32",
            "256 128 64 128 32 32 16 8 256 16 4 2 16 64 4 4 128 64 256 8 16 16 2 256 4 32 64 2 64 8 256 2 128 16 2 8 128 256 4 32",
            "256 16 256 2 32 2 16 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 2 4 8 32 128 16 16 32 64 256 4 16 128 4 8",
            "256 8 4 16 128 64 4 32 256 256 8 32 8 4 2 64 128 8 2 8 64 16 64 16 128 4 4 4 4 64 64 2 8 8 32 128 128 128 64 4",
            "4 16 8 2 32 2 2 8 32 4 2 16 16 4 128 128 8 4 2 128 128 64 8 128 128 4 2 16 32 16 8 8 128 16 32 32 8 128 2 128",
            "2 2 32 16 2 2 8 256 2 128 32 16 64 16 32 8 8 4 16 4 8 8 32 64 2 64 8 64 8 256 128 256 16 8 32 16 2 2 128 2",
            "2 4 256 128 4 256 32 8 64 64 64 128 16 256 64 64 4 4 64 64 64 4 8 64 2 32 4 2 128 256 16 64 64 2 8 256 32 32 32 2",
            "32 4 128 128 4 2 128 16 2 128 8 256 256 16 256 256 128 8 256 2 64 64 256 64 128 64 16 8 8 64 256 256 16 2 8 2 64 256 32 256",
            "2 2 32 32 8 2 32 128 256 32 64 128 64 32 32 64 128 16 8 64 8 4 256 64 64 64 256 64 64 4 8 128 64 32 256 256 256 128 64 8",
            "256 128 64 32 16 64 4 64 64 64 16 64 32 4 64 256 128 8 16 16 16 64 32 8 64 8 2 2 128 128 128 4 64 256 8 64 256 8 128 256"
        };

        String[] expectedOutputs = {
            "4096 2048 1024 512 256 4096 128 64 32 4096 32 2048 1024 512 256 512 128 64 32 4096 32 2048 1024 256 512 256 256 256 256 64 32 128 64 256 1024 1024 128 256 64 32",
            "4096 4096 2048 1024 256 4096 512 256 128 4096 32 64 32 4096 256 512 2048 1024 2048 4096 32 128 64 512 512 4096 2048 1024 32 64 32 128 64 512 1024 1024 2048 1024 32 32",
            "8192 4096 2048 1024 512 256 128 64 8192 4096 2048 1024 512 256 128 1024 2048 1024 512 64 256 128 64 128 256 2048 8192 256 1024 64 64 512 64 1024 512 256 128 128 1024 256",
            "2048 1024 512 256 128 64 32 16 2048 1024 512 512 256 128 64 32 256 32 16 2048 256 16 1024 512 256 64 2048 128 64 128 64 512 128 16 64 128 128 128 64 32",
            "1024 512 256 128 64 64 32 16 128 512 1024 8 1024 1024 32 32 512 256 64 1024 256 16 8 8 32 128 256 128 64 32 128 128 128 1024 256 32 64 16 32 128",
            "1024 1024 512 256 64 32 512 128 64 1024 512 16 256 32 128 1024 256 8 16 32 128 16 256 128 512 64 8 32 8 32 128 8 64 8 256 16 256 16 128 32",
            "4096 2048 1024 512 256 256 128 64 32 2048 4096 2048 1024 512 256 4096 2048 1024 512 64 128 64 32 4096 1024 1024 512 1024 512 128 256 32 128 64 4096 256 2048 32 128 1024",
            "32768 16384 8192 4096 2048 1024 512 256 32768 16384 8192 4096 2048 1024 512 256 32768 16384 8192 512 32768 4096 2048 1024 8192 512 256 4096 2048 1024 2048 256 256 2048 1024 256 256 256 8192 256",
            "16384 8192 4096 2048 1024 512 256 128 16384 8192 4096 2048 1024 512 256 128 16384 8192 4096 1024 2048 1024 512 256 256 1024 256 128 2048 2048 16384 2048 1024 512 1024 512 2048 2048 256 256",
            "8192 4096 2048 1024 512 256 128 64 8192 4096 2048 1024 512 256 128 128 64 8192 256 2048 2048 4096 2048 128 256 64 1024 1024 128 64 8192 512 512 256 64 256 256 512 128 2048"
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