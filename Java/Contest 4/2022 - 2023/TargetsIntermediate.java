import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/**
 * ACSL 2022-2023 - Contest 4 - Targets - Intermediate Division
 */

public class TargetsIntermediate {

    private static final int[] DR = {0, -1, 0, 1, -1, -1, 1, 1};
    private static final int[] DC = {-1, 0, 1, 0, -1, 1, 1, -1};

    private static void recordFirstHit(boolean[][] grid, int[][] hits, int size, int row, int col) {
        for (int k = 0; k < 8; k++) {
            int sr = row + DR[k];
            int sc = col + DC[k];
            while (sr >= 0 && sr < size && sc >= 0 && sc < size) {
                if (grid[sr][sc]) {
                    hits[sr][sc]++;
                    break;
                }
                sr += DR[k];
                sc += DC[k];
            }
        }
    }

    /*
     * Complete the 'targetsWithMostArrows' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. INTEGER size
     *  2. STRING targets
     */
    static String targetsWithMostArrows(int size, String targets) {
        boolean[][] grid = new boolean[size][size];
        List<int[]> targetCoords = new ArrayList<>();

        if (targets != null && !targets.trim().isEmpty()) {
            for (String token : targets.trim().split("\\s+")) {
                int number = Integer.parseInt(token);
                int row = number / 10;
                int col = number % 10;
                if (row >= 0 && row < size && col >= 0 && col < size && !grid[row][col]) {
                    grid[row][col] = true;
                    targetCoords.add(new int[]{row, col});
                }
            }
        }

        int[][] hits = new int[size][size];

        for (int j = 0; j < size; j++) {
            recordFirstHit(grid, hits, size, 0, j);
        }

        for (int j = 1; j < size - 1; j++) {
            recordFirstHit(grid, hits, size, j, 0);
            recordFirstHit(grid, hits, size, j, size - 1);
        }

        for (int j = 0; j < size; j++) {
            recordFirstHit(grid, hits, size, size - 1, j);
        }

        if (targetCoords.isEmpty()) {
            return "";
        }

        int maxHits = 0;
        for (int[] coord : targetCoords) {
            maxHits = Math.max(maxHits, hits[coord[0]][coord[1]]);
        }

        List<String> best = new ArrayList<>();
        for (int[] coord : targetCoords) {
            if (hits[coord[0]][coord[1]] == maxHits) {
                best.add("" + coord[0] + coord[1]);
            }
        }
        Collections.sort(best);
        return String.join(" ", best);
    }

    public static void main(String[] args) {
        int[] sizes = {6, 5, 10, 8, 4, 9, 7, 6, 10, 5};
        String[] inputs = {
            "13 21 41 42 44",
            "31 21 13 32 11 12",
            "81 84 86 87 88 71 73 75 77 32 33 45 47 48 11 13 15 16",
            "65 45 55 32 42 54 13 14 41 61 24",
            "12 22 21",
            "11 14 17 22 24 26 31 33 35 37 45 41 53 57 62 64 66 71 77",
            "15 23 24 25 32 35 31",
            "11 22 33 44 14 23 41",
            "45 55 44 71 82 63 54 45 56 75 77 88 21 24 26 27 28 12 13 15 34 35 33 37",
            "11 12 13 21 22 23 31 32 33"
        };
        String[] outputs = {
            "13",
            "11 13",
            "16 32",
            "13 61",
            "12 21 22",
            "45",
            "31",
            "11 14 22 33 41 44",
            "63",
            "11 13 31 33"
        };

        for (int i = 0; i < inputs.length; i++) {
            String result = targetsWithMostArrows(sizes[i], inputs[i]);
            if (outputs[i].equals(result)) {
                System.out.printf("Test Case %d: Passed!%n", i);
            } else {
                System.out.printf("Test Case %d: Failed!%n", i);
                System.out.printf("Expected output: %s%n", outputs[i]);
                System.out.printf("Your output: %s%n", result);
            }
        }
    }
}