/**
 * ACSL 2023-2024 - Contest 4 - ACSL 2248 - Junior Division
 */

public class ACSL2248Junior {

    private static final int ROWS = 8;
    private static final int COLS = 5;
    private static final int MAX_FILL = 256;
    private static final int MIN_FILL = 2;

    private static int nextPowerOfTwo(int value) {
        if (value <= MIN_FILL) {
            return MIN_FILL;
        }
        int power = MIN_FILL;
        while (power < value) {
            power <<= 1;
        }
        return power;
    }

    private static int[][] parseBoard(String boardValues) {
        if (boardValues == null || boardValues.isBlank()) {
            throw new IllegalArgumentException("boardValues must not be empty");
        }
        String[] tokens = boardValues.trim().split("\\s+");
        if (tokens.length != ROWS * COLS) {
            throw new IllegalArgumentException(
                "Expected " + (ROWS * COLS) + " board values, got " + tokens.length
            );
        }

        int[][] grid = new int[ROWS][COLS];
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                grid[r][c] = Integer.parseInt(tokens[r * COLS + c]);
            }
        }
        return grid;
    }

    private static void applyPathMerge(int[][] grid, String pathValues) {
        if (pathValues == null || pathValues.isBlank()) {
            return;
        }
        String[] pathTokens = pathValues.trim().split("\\s+");
        int pathSum = 0;
        int lastR = -1;
        int lastC = -1;

        for (String token : pathTokens) {
            int loc = Integer.parseInt(token);
            int r = loc / 10 - 1;
            int c = loc % 10 - 1;
            if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
                throw new IllegalArgumentException("Path coordinate out of bounds: " + token);
            }
            pathSum += grid[r][c];
            grid[r][c] = 0;
            lastR = r;
            lastC = c;
        }

        if (lastR >= 0) {
            grid[lastR][lastC] = nextPowerOfTwo(pathSum);
        }
    }

    private static void applyGravity(int[][] grid) {
        for (int c = 0; c < COLS; c++) {
            int writeR = ROWS - 1;
            for (int r = ROWS - 1; r >= 0; r--) {
                if (grid[r][c] != 0) {
                    grid[writeR--][c] = grid[r][c];
                }
            }
            while (writeR >= 0) {
                grid[writeR--][c] = 0;
            }
        }
    }

    private static String refillAndSerialize(int[][] grid) {
        int fill = MAX_FILL;
        StringBuilder sb = new StringBuilder(ROWS * COLS * 4);

        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (grid[r][c] == 0) {
                    grid[r][c] = fill;
                    fill = (fill == MIN_FILL) ? MAX_FILL : (fill >> 1);
                }
                if (r > 0 || c > 0) {
                    sb.append(' ');
                }
                sb.append(grid[r][c]);
            }
        }
        return sb.toString();
    }

    /*
     * Complete the 'play2248' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. STRING boardValues
     *  2. STRING pathValues
     */
    public static String play2248(String boardValues, String pathValues) {
        int[][] grid = parseBoard(boardValues);
        applyPathMerge(grid, pathValues);
        applyGravity(grid);
        return refillAndSerialize(grid);
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {
                "4 128 4 128 32 16 16 4 256 16 32 4 16 64 4 8 64 64 256 8 16 2 2 256 4 32 128 2 64 8 256 32 128 16 2 8 32 32 4 32",
                "13 23 32 41 51 61 72 82 83"
            },
            {
                "256 128 64 128 32 32 16 8 256 16 4 2 16 64 4 4 128 64 256 8 16 16 2 256 4 32 64 2 64 8 256 2 128 16 2 8 128 256 4 32",
                "51 52 61 62 73 82 83"
            },
            {
                "256 16 256 2 32 2 16 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 2 4 8 32 128 16 16 32 64 256 4 16 128 4 8",
                "14 23 32 42 41 51 52 63 72 73 74 83"
            },
            {
                "256 16 256 2 32 2 16 2 16 8 32 2 256 64 16 4 2 128 2 32 8 8 32 256 2 8 4 8 32 128 16 16 32 64 256 4 16 128 4 8",
                "14 23 32 41 51 52 61 71 72 82"
            },
            {
                "256 8 4 16 128 64 4 32 256 256 32 32 8 4 2 64 128 8 2 8 64 32 64 16 128 4 4 4 16 64 64 2 8 8 32 128 128 128 64 4",
                "13 22 33 43 54 64 75 84 83 82 81"
            },
            {
                "2 2 32 32 8 2 4 128 256 2 64 128 64 32 8 64 128 16 8 16 8 4 256 64 64 64 256 64 64 4 8 128 64 32 256 256 256 128 64 8",
                "54 55 64 63 73 72 83 82 81"
            },
            {
                "128 8 16 2 4 32 32 8 256 128 16 8 128 4 4 32 2 4 16 128 16 64 2 128 64 128 2 8 4 64 128 2 128 64 32 16 128 256 16 2",
                "12 23 32 31 41 52 61 71 82 83"
            },
            {
                "2 128 4 8 64 8 128 32 2 64 128 256 256 2 4 8 32 8 4 16 8 32 16 32 4 128 256 16 256 256 256 32 8 16 16 2 8 64 2 32",
                "24 34 35 44 43 53 63 74 75 85"
            },
            {
                "2 2 32 32 8 2 4 128 256 32 64 128 8 32 32 64 128 16 8 64 8 4 256 64 64 64 256 64 64 4 8 128 64 32 256 256 256 128 64 8",
                "13 14 25 34 45 54 55 64 63 73 72 83 82 81"
            },
            {
                "16 4 8 2 16 256 128 256 32 16 32 256 128 32 64 256 256 8 128 256 4 2 64 128 4 32 32 256 256 64 128 32 32 256 4 16 256 8 256 8",
                "15 25 24 34 35 44 54 63 64 74 84"
            }
        };

        String[] expectedOutputs = {
            "256 128 64 128 32 32 16 8 256 16 4 2 16 64 4 4 128 64 256 8 16 16 2 256 4 32 64 2 64 8 256 2 128 16 2 8 128 256 4 32",
            "256 128 64 128 32 32 16 64 256 16 256 8 8 64 4 32 128 16 256 8 4 16 64 256 4 4 2 2 64 8 256 128 2 16 2 8 2 1024 4 32",
            "256 128 64 32 32 16 8 4 2 8 256 256 128 16 16 2 64 256 64 32 32 16 256 2 2 2 16 128 256 128 16 4 32 32 256 4 16 512 4 8",
            "256 128 64 32 32 16 8 256 16 8 4 2 256 64 16 256 16 128 2 32 256 16 32 256 2 2 2 8 32 128 32 4 32 64 256 4 128 128 4 8",
            "256 256 128 64 32 64 16 8 4 128 32 8 2 256 256 64 32 128 16 2 64 128 32 256 8 4 32 64 4 128 64 4 4 2 64 1024 2 8 8 4",
            "2 256 128 64 32 2 16 8 4 8 64 2 2 32 2 64 4 32 256 8 8 128 128 32 16 64 128 64 8 4 8 4 16 32 256 2048 256 256 64 8",
            "256 128 64 2 4 32 16 16 256 128 8 4 128 4 4 2 256 4 16 128 128 32 2 128 64 32 2 8 4 64 16 2 128 64 32 16 2 1024 16 2",
            "2 128 256 128 64 8 128 32 16 8 128 256 4 2 64 8 32 4 256 64 8 32 32 8 16 128 256 256 32 4 256 32 8 256 256 2 8 64 2 128",
            "2 256 128 64 32 2 16 8 4 2 64 2 256 128 64 64 4 32 16 8 8 128 128 256 32 64 128 8 8 4 8 4 16 32 256 2048 256 256 64 8",
            "16 4 256 128 64 256 128 8 32 16 32 256 256 8 4 256 256 128 2 256 4 2 8 256 4 32 32 64 128 64 128 32 32 2 4 16 256 8 2048 8"
        };

        int passed = 0;
        for (int i = 0; i < inputs.length; i++) {
            String actual = play2248(inputs[i][0], inputs[i][1]);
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