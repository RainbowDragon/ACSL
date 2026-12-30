/**
 * ACSL 2025-2026 - Contest 1 - Creature Capture - Junior Division
 */

public class CreatureCaptureJunior {

    /*
     * Complete the 'findCreature' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. INTEGER guess
     *  2. INTEGER deltas
     */
    static String findCreature(int guess, int deltas) {
        int guessRow = guess / 10;
        int guessCol = guess % 10;
        int d1 = deltas / 10;
        int d2 = deltas % 10;

        int[][] offsets = {
            {d1, d2}, {d1, -d2}, {-d1, d2}, {-d1, -d2},
            {d2, d1}, {d2, -d1}, {-d2, d1}, {-d2, -d1}
        };

        int minCell = 100;
        int maxCell = -1;

        for (int[] offset : offsets) {
            int row = guessRow + offset[0];
            int col = guessCol + offset[1];
            if (row >= 0 && row < 10 && col >= 0 && col < 10) {
                int cell = row * 10 + col;
                minCell = Math.min(minCell, cell);
                maxCell = Math.max(maxCell, cell);
            }
        }

        return minCell + " " + maxCell;
    }

    public static void main(String[] args) {
        int[][] inputs = {
            {45, 35},
            {56, 42},
            {46, 5},
            {47, 42},
            {85, 10},
            {64, 32},
            {34, 25},
            {45, 2},
            {5, 24},
            {57, 12},
            {46, 32},
            {63, 31}
        };

        String[] expectedOutputs = {
            "10 98",
            "14 98",
            "41 96",
            "5 89",
            "75 95",
            "32 96",
            "19 86",
            "25 65",
            "21 47",
            "36 78",
            "14 78",
            "32 94"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = findCreature(inputs[i][0], inputs[i][1]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}