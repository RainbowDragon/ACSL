/**
 * ACSL 2023-2024 - Contest 3 - ACSL Rack-O - Senior Division
 */

import java.util.Arrays;

public class ACSLRackOSenior {

    private static int stepDowns(int[] rack) {
        int count = 0;
        for (int i = 1; i < rack.length; i++) {
            if (rack[i] < rack[i - 1]) {
                count++;
            }
        }
        return count;
    }

    private static int[] strategyA(int[] rack, int cards, int card) {
        int slots = rack.length;
        int interval = (cards % slots == 0) ? (cards / slots) : (cards / slots + 1);
        int slotIdx = Math.min(slots - 1, (card - 1) / interval);
        int low = slotIdx * interval + 1;
        int high = Math.min(cards, (slotIdx + 1) * interval);

        if (low <= rack[slotIdx] && rack[slotIdx] <= high) {
            return null;
        }

        int[] candidate = Arrays.copyOf(rack, slots);
        candidate[slotIdx] = card;
        int score = stepDowns(candidate);
        int[] result = new int[slots + 2];
        result[0] = score;
        result[1] = slotIdx;
        System.arraycopy(candidate, 0, result, 2, slots);
        return result;
    }

    private static int[] strategyB(int[] rack, int card) {
        int slots = rack.length;
        for (int i = 0; i < slots - 2; i++) {
            int a = rack[i];
            int b = rack[i + 1];
            int c = rack[i + 2];
            if (a < b && b < c) {
                continue;
            }

            int bestScore = Integer.MAX_VALUE;
            int bestPos = -1;
            int[] bestRack = null;

            for (int pos = i; pos <= i + 2; pos++) {
                int[] candidate = Arrays.copyOf(rack, slots);
                candidate[pos] = card;
                if (candidate[i] < candidate[i + 1] && candidate[i + 1] < candidate[i + 2]) {
                    int score = stepDowns(candidate);
                    if (score < bestScore) {
                        bestScore = score;
                        bestPos = pos;
                        bestRack = candidate;
                    }
                }
            }

            if (bestRack != null) {
                int[] result = new int[slots + 2];
                result[0] = bestScore;
                result[1] = bestPos;
                System.arraycopy(bestRack, 0, result, 2, slots);
                return result;
            }
        }
        return null;
    }

    /*
     * Complete the 'playRackO' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. STRING info
     *  2. STRING rack
     *  3. STRING pile
     */
    static String playRackO(String info, String rack, String pile) {
        String[] infoParts = info.trim().split("\\s+");
        int slots = Integer.parseInt(infoParts[0]);
        int cards = Integer.parseInt(infoParts[1]);

        String[] rackParts = rack.trim().split("\\s+");
        int[] rackList = new int[slots];
        for (int i = 0; i < slots && i < rackParts.length; i++) {
            rackList[i] = Integer.parseInt(rackParts[i]);
        }

        int currentScore = stepDowns(rackList);
        if (currentScore != 0 && pile != null && !pile.trim().isEmpty()) {
            for (String token : pile.trim().split("\\s+")) {
                int card = Integer.parseInt(token);
                int[] candA = strategyA(rackList, cards, card);
                int[] candB = strategyB(rackList, card);

                int[] chosen = null;
                if (candA != null && candA[0] <= currentScore) {
                    if (candB != null && candB[0] < candA[0] && candB[0] <= currentScore) {
                        chosen = candB;
                    } else {
                        chosen = candA;
                    }
                } else if (candB != null && candB[0] <= currentScore) {
                    chosen = candB;
                }

                if (chosen != null) {
                    currentScore = chosen[0];
                    System.arraycopy(chosen, 2, rackList, 0, slots);
                    if (currentScore == 0) {
                        break;
                    }
                }
            }
        }

        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < slots; i++) {
            if (i > 0) {
                sb.append(' ');
            }
            sb.append(rackList[i]);
        }
        return sb.toString();
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"9 70", "40 35 30 56 32 58 44 17 45", "31 37 10 28 21 62 7 64 16 12"},
            {"15 90", "15 12 18 9 28 17 46 51 7 53 65 70 74 84 47", "45 73 3 52 54 16 21 44 87 40 68 30 37"},
            {"12 130", "20 110 30 16 84 40 91 69 75 7 81 15", "33 47 114 55 35 71 25 123 51 23 34 10 100 77 36 115"},
            {"8 100", "6 13 47 62 32 70 76 12", "3 67 80 10 39 44 2 43 90 85 21 63 4 52"},
            {"12 110", "44 35 22 25 79 100 85 69 87 3 56 28", "97 10 48 43 42 21 81 47 86 88 80 54 24 50"},
            {"9 140", "74 135 61 45 92 122 14 98 138", "105 60 66 116 5 106 97 85 18 139 96"},
            {"15 75", "27 43 24 9 70 64 3 33 30 63 11 1 25 12 35", "69 15 10 2 34 66 21 49 23 51 5 57 38 40 53"},
            {"11 85", "68 52 8 25 22 18 29 16 74 48 34", "30 43 6 77 7 28 73 9 27 54 71 79 42 49"},
            {"15 60", "2 10 13 19 20 26 30 34 39 41 47 48 52 58 60", "9 31 50 59 1"},
            {"10 75", "70 65 60 55 50 45 40 35 30 20", "44 10 15 46 23 72 3 68 53 37 52 75 39 51 18 71 73 62"}
        };

        String[] expectedOutputs = {
            "7 10 21 31 32 37 44 62 64",
            "3 12 18 21 30 37 40 51 52 53 65 70 74 84 87",
            "10 25 30 34 35 40 47 69 75 100 114 123",
            "6 21 39 43 63 70 80 85",
            "10 35 81 86 88 24 42 80 87 97 56 28",
            "5 18 61 66 92 97 106 116 138",
            "2 43 53 9 23 64 66 10 30 49 51 57 25 34 35",
            "6 7 8 25 30 43 54 71 74 77 79",
            "2 10 13 19 20 26 30 34 39 41 47 48 52 58 60",
            "3 10 23 46 50 51 52 53 72 75"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = playRackO(inputs[i][0], inputs[i][1], inputs[i][2]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected '%s', got '%s'%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}