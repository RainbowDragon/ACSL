/**
 * ACSL 2020-2021 - Contest 1 - Numeral Triangles - Senior Division
 */

public class NumeralTrianglesSenior {

    /*
     * Complete the 'sumOfLastRow' function below.
     *
     * The function is expected to return a CHARACTER.
     * The function accepts following parameters:
     *  1. STRING s
     *  2. STRING d
     *  3. INTEGER r
     */
    static String sumOfLastRow(String s, String d, int r) {
        long start = Long.parseLong(s, 16) % 15;
        long delta = Long.parseLong(d, 16) % 15;
        long skipped = ((long) r * (r - 1) / 2) % 15;

        long firstInRow = (start + delta * skipped) % 15;
        int total = (int) ((r % 15 * firstInRow + delta * skipped) % 15);
        int singleHexDigit = (total == 0) ? 15 : total;

        return Integer.toHexString(singleHexDigit).toUpperCase();
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"A", "9", "5"},
            {"ABC", "F", "4"},
            {"BAD", "50", "10"},
            {"FED", "ABC", "25"},
            {"184", "231", "35"},
            {"ABE", "CAB", "40"},
            {"31415", "92653", "60"},
            {"DEAF", "BED", "72"},
            {"BAD", "DAD", "100"},
            {"704", "1776", "244"}
        };

        String[] expectedOutputs = {
            "5",
            "C",
            "A",
            "F",
            "5",
            "5",
            "F",
            "3",
            "A",
            "E"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = sumOfLastRow(inputs[i][0], inputs[i][1], Integer.parseInt(inputs[i][2]));
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}