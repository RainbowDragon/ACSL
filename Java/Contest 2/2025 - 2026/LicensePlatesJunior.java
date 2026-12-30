/**
 * ACSL 2025-2026 - Contest 2 - License Plates - Junior Division
 */

import java.util.Set;

public class LicensePlatesJunior {

    private static final Set<String> RESTRICTED_DAYS = Set.of(
        "Sunday", "Tuesday", "Thursday", "Saturday"
    );

    private static boolean isUpperAlpha(char ch) {
        return ch >= 'A' && ch <= 'Z';
    }

    private static boolean isAsciiDigit(char ch) {
        return ch >= '0' && ch <= '9';
    }

    private static boolean isFortunate(String body) {
        for (int i = 0; i < body.length() - 1; i++) {
            char c1 = body.charAt(i);
            char c2 = body.charAt(i + 1);
            if (isUpperAlpha(c1) && isUpperAlpha(c2) && Math.abs(c2 - c1) == 1) {
                return true;
            }
        }

        for (int i = 0; i < body.length() - 2; i++) {
            char c1 = body.charAt(i);
            char c2 = body.charAt(i + 1);
            char c3 = body.charAt(i + 2);
            if (isAsciiDigit(c1) && isAsciiDigit(c2) && isAsciiDigit(c3)) {
                int d1 = c2 - c1;
                int d2 = c3 - c2;
                if ((d1 == 1 && d2 == 1) || (d1 == -1 && d2 == -1)) {
                    return true;
                }
            }
        }

        return false;
    }

    private static boolean isLucky(String body) {
        return body.contains("66") || body.contains("88") || body.contains("99");
    }

    /*
     * Complete the 'verifyPlate' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. STRING plate
     *  2. STRING day
     */
    static String verifyPlate(String plate, String day) {
        if (plate.length() < 2 || !isUpperAlpha(plate.charAt(0)) || plate.charAt(1) != '.') {
            return "invalid";
        }

        String body = plate.substring(2);
        for (int i = 0; i < body.length(); i++) {
            char ch = body.charAt(i);
            if (!isUpperAlpha(ch) && !isAsciiDigit(ch)) {
                return "invalid";
            }
        }

        String color;
        if (body.length() == 6) {
            color = "green";
        } else if (body.length() == 5 && isAsciiDigit(body.charAt(4))) {
            color = "blue";
        } else {
            return "invalid";
        }

        if (isFortunate(body)) {
            return "fortunate";
        }
        if (isLucky(body)) {
            return "lucky";
        }
        if ("blue".equals(color)
                && (body.charAt(4) - '0') % 2 == 1
                && RESTRICTED_DAYS.contains(day)) {
            return "restricted";
        }

        return color;
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"F.112358", "Thursday"},
            {"C.ARLEN", "Friday"},
            {"A.M1437", "Saturday"},
            {"D.RRC888", "Sunday"},
            {"P.062825", "Monday"},
            {"Z.47786", "Tuesday"},
            {"X.44997", "Saturday"},
            {"P.31415", "Thursday"},
            {"E.F2171", "Friday"},
            {"KELVINO", "Saturday"},
            {"P.543210", "Sunday"},
            {"J.CABNYC", "Monday"}
        };

        String[] expectedOutputs = {
            "fortunate",
            "invalid",
            "restricted",
            "lucky",
            "green",
            "blue",
            "lucky",
            "restricted",
            "blue",
            "invalid",
            "fortunate",
            "fortunate"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = verifyPlate(inputs[i][0], inputs[i][1]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}