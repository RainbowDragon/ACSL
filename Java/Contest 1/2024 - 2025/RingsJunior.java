/**
 * ACSL 2024-2025 - Contest 1 - Rings - Junior Division
 */

public class RingsJunior {

    static int getScore(char toss) {
        return switch (toss) {
            case 'A', 'R' -> 1;
            case 'O', 'G' -> 3;
            case 'B' -> 6;
            default -> 0;
        };
    }

    static int getScore(String tosses) {
        int score = 0;
        for (char toss : tosses.toCharArray()) {
            score += getScore(toss);
        }
        return score;
    }

    /*
     * Complete the 'scoreTosses' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. STRING tosses1
     *  2. STRING tosses2
     */
    static String scoreTosses(String tosses1, String tosses2) {
        int score1 = getScore(tosses1);
        int score2 = getScore(tosses2);
        return Math.max(score1, score2) + " " + Math.min(score1, score2);
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"BRAG", "BOB"},
            {"AABBOOGG", "BAROBA"},
            {"GBORABORBA", "BAAAAOORGGGB"},
            {"OORRRGRBBRRAAABB", "AAAAGRRRRGRRRBBOO"},
            {"BARROGGBBGO", "BBAAAARRRGGGOOOO"},
            {"AAAABBBOOGGGRRR", "RRBBOOOGGGAAAA"},
            {"AROBG", "BRAGGROG"},
            {"BOBBRAGROB", "BARBAGGRAB"},
            {"BBBAAAOOOGGGRRR", "BBBBBAAAAGGGOOR"},
            {"RRRRRRBBBBGGGGGGAAAO", "AAAAAAOOOOOORRRBBBBB"},
            {"BABAGORBABAGORBABAGORBABAGOR", "GORBAGORBAGORBAGORBAGORBAGORBA"},
            {"RRRGGGGBBBBAAOOOBBBAAARRBB", "BBBBAAAAOOOOBBBGGGRRRGOAGOAGO"}
        };

        String[] expectedOutputs = {
            "15 11",
            "26 18",
            "32 31",
            "42 35",
            "40 36",
            "40 36",
            "21 14",
            "36 29",
            "50 42",
            "57 54",
            "84 84",
            "90 85"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = scoreTosses(inputs[i][0], inputs[i][1]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}