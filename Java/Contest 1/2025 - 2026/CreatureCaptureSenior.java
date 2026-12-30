/**
 * ACSL 2025-2026 - Contest 1 - Creature Capture - Senior Division
 */

import java.util.HashSet;
import java.util.Set;

public class CreatureCaptureSenior {

    static Set<Integer> getPossibleCells(String guess) {
        String[] parts = guess.trim().split("\\s+");
        int locVal = Integer.parseInt(parts[0], 16);
        int distVal = Integer.parseInt(parts[1], 16);

        int guessRow = locVal / 256;
        int guessCol = locVal % 256;
        int d1 = distVal / 256;
        int d2 = distVal % 256;

        int[][] offsets = {
            {d1, d2}, {d1, -d2}, {-d1, d2}, {-d1, -d2},
            {d2, d1}, {d2, -d1}, {-d2, d1}, {-d2, -d1}
        };

        Set<Integer> cells = new HashSet<>();
        for (int[] offset : offsets) {
            int row = guessRow + offset[0];
            int col = guessCol + offset[1];
            if (row >= 0 && row < 256 && col >= 0 && col < 256) {
                cells.add(row * 256 + col);
            }
        }
        return cells;
    }

    /*
     * Complete the 'findCreature' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. STRING input1
     *  2. STRING input2
     *  3. STRING input3
     */
    static String findCreature(String input1, String input2, String input3) {
        Set<Integer> common = getPossibleCells(input1);
        common.retainAll(getPossibleCells(input2));
        common.retainAll(getPossibleCells(input3));

        int cell = common.iterator().next();
        return String.format("(%02X,%02X)", cell / 256, cell % 256);
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"4D93 414D", "A566 997A", "F633 EAAD"},
            {"093C A396", "D675 2A5D", "397E 7354"},
            {"4C0D 3334", "33BB 4C7A", "EC8E 6D4D"},
            {"16FA AC24", "57FD 6B27", "63B4 5F22"},
            {"B531 7760", "C8FA 8A69", "F543 B74E"},
            {"EF65 207B", "6F4A 6096", "43C8 8C18"},
            {"FB2B 055A", "348E C209", "C50D 3178"},
            {"C293 4C25", "F3F5 7D87", "DA02 646C"},
            {"809D 6813", "2A9A 1210", "EED9 D64F"},
            {"DEA5 A601", "37F3 014D", "5935 2171"},
            {"BCD5 3A4F", "3E0B B87B", "3975 BD11"},
            {"DB8B 0D26", "BDDE 112D", "22FF AC4E"}
        };

        String[] expectedOutputs = {
            "(0C,E0)",
            "(AC,D2)",
            "(7F,41)",
            "(C2,D6)",
            "(3E,91)",
            "(CF,E0)",
            "(F6,85)",
            "(76,6E)",
            "(18,8A)",
            "(38,A6)",
            "(F6,86)",
            "(CE,B1)"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = findCreature(inputs[i][0], inputs[i][1], inputs[i][2]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}