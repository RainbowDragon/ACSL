/**
 * ACSL 2025-2026 - Contest 1 - Creature Capture - Intermediate Division
 */

public class CreatureCaptureIntermediate {

    /*
     * Complete the 'findCreature' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. STRING guess
     *  2. STRING distance
     */
    static String findCreature(String guess, String distance) {
        int guessValue = Integer.parseInt(guess, 16);
        int guessRow = guessValue / 16;
        int guessCol = guessValue % 16;
        int dist = Integer.parseInt(distance, 16);

        int minCell = 256;
        int maxCell = -1;

        for (int dr = -dist; dr <= dist; dr++) {
            int row = guessRow + dr;
            if (row < 0 || row >= 16) {
                continue;
            }
            int dc = dist - Math.abs(dr);
            int[] cols = {guessCol - dc, guessCol + dc};
            for (int col : cols) {
                if (col >= 0 && col < 16) {
                    int cell = row * 16 + col;
                    minCell = Math.min(minCell, cell);
                    maxCell = Math.max(maxCell, cell);
                }
            }
        }

        return String.format("%02X %02X", minCell, maxCell);
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"C6", "4"},
            {"3D", "5"},
            {"0F", "3"},
            {"88", "6"},
            {"61", "7"},
            {"45", "A"},
            {"65", "3"},
            {"43", "5"},
            {"D7", "8"},
            {"5B", "7"},
            {"CA", "9"},
            {"00", "6"}
        };

        String[] expectedOutputs = {
            "86 F7",
            "0B 8D",
            "0C 3F",
            "28 E8",
            "00 D1",
            "0B E5",
            "35 95",
            "02 93",
            "57 FD",
            "09 CB",
            "3A F4",
            "06 60"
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