/**
 * ACSL 2021-2022 - Contest 1 - Fibonacci Clock - Intermediate Division
 */

public class FibonacciClockIntermediate {

    /*
     * Complete the 'findTime' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. CHARACTER c1
     *  2. CHARACTER c2
     *  3. CHARACTER c3
     *  4. CHARACTER c4
     *  5. CHARACTER c5
     */
    static String findTime(char c1, char c2, char c3, char c4, char c5) {
        char[] colors = {c1, c2, c3, c4, c5};
        int[] deltas = {1, 1, 2, 3, 5};

        int hour = 0;
        int minute = 0;

        for (int i = 0; i < colors.length; i++) {
            if (colors[i] == 'R' || colors[i] == 'B') {
                hour += deltas[i];
            }
            if (colors[i] == 'G' || colors[i] == 'B') {
                minute += deltas[i];
            }
        }

        minute *= 5;
        hour = (hour + minute / 60) % 12;
        minute %= 60;

        return String.format("%02d:%02d", hour, minute);
    }

    public static void main(String[] args) {
        char[][] inputs = {
            {'R', 'W', 'G', 'B', 'G'},
            {'W', 'B', 'B', 'G', 'R'},
            {'W', 'G', 'B', 'R', 'B'},
            {'G', 'G', 'B', 'B', 'B'},
            {'W', 'R', 'G', 'G', 'G'},
            {'G', 'R', 'W', 'B', 'B'},
            {'G', 'G', 'B', 'G', 'B'},
            {'R', 'R', 'R', 'R', 'R'},
            {'G', 'G', 'G', 'G', 'G'},
            {'W', 'B', 'B', 'B', 'B'}
        };

        String[] expectedOutputs = {
            "04:50",
            "08:30",
            "10:40",
            "11:00",
            "01:50",
            "09:45",
            "08:00",
            "00:00",
            "01:00",
            "11:55"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = findTime(inputs[i][0], inputs[i][1], inputs[i][2], inputs[i][3], inputs[i][4]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}