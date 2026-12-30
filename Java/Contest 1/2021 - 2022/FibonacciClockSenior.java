/**
 * ACSL 2021-2022 - Contest 1 - Fibonacci Clock - Senior Division
 */

public class FibonacciClockSenior {

    /*
     * Complete the 'findTime' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts STRING cstr as parameter.
     */
    static String findTime(String cstr) {
        int[] deltas = {1, 1, 2, 3, 5};

        int hour = 0;
        int minute = 0;
        int second = 0;

        for (int i = 0; i < deltas.length; i++) {
            char color = cstr.charAt(i);
            if (color == 'R' || color == 'Y' || color == 'M') {
                hour += deltas[i];
            }
            if (color == 'G' || color == 'Y' || color == 'C') {
                minute += deltas[i];
            }
            if (color == 'B' || color == 'M' || color == 'C') {
                second += deltas[i];
            }
        }

        minute *= 5;
        second *= 5;

        minute += second / 60;
        second %= 60;
        hour = (hour + minute / 60) % 12;
        minute %= 60;

        return String.format("%02d:%02d:%02d", hour, minute, second);
    }

    public static void main(String[] args) {
        String[] inputs = {
            "RWGBG",
            "RCMGB",
            "BYYGR",
            "MRGBW",
            "YYYYY",
            "WGBGR",
            "CGRMY",
            "MMMMC",
            "CCCYY",
            "WWWWW"
        };

        String[] expectedOutputs = {
            "01:35:15",
            "03:20:40",
            "08:30:05",
            "02:10:20",
            "01:00:00",
            "05:20:10",
            "10:35:20",
            "07:26:00",
            "09:00:20",
            "00:00:00"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = findTime(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}