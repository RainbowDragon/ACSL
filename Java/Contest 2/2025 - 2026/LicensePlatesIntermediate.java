/**
 * ACSL 2025-2026 - Contest 2 - License Plates - Intermediate Division
 */

public class LicensePlatesIntermediate {

    private static int countLetters(String s) {
        int count = 0;
        for (int i = 0; i < s.length(); i++) {
            char ch = s.charAt(i);
            if (ch >= 'A' && ch <= 'Z') {
                count++;
            }
        }
        return count;
    }

    private static int countDigits(String s) {
        int count = 0;
        for (int i = 0; i < s.length(); i++) {
            char ch = s.charAt(i);
            if (ch >= '0' && ch <= '9') {
                count++;
            }
        }
        return count;
    }

    /*
     * Complete the 'verifyPlate' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts STRING plate as parameter.
     */
    static String verifyPlate(String plate) {
        // Generic-6
        if (plate.matches("\\d{6}")) {
            return "G6A";
        }
        if (plate.matches("[A-Z]{3}-[A-Z0-9]{3}")) {
            String suffix = plate.substring(4);
            if (countLetters(suffix) == 1 && countDigits(suffix) == 2) {
                return "G6B";
            }
        }
        if (plate.matches("[A-Z]{3}-\\d{3}")) {
            return "G6C";
        }
        if (plate.matches("\\d{3}-[A-Z]{3}")) {
            return "G6D";
        }

        // Generic-7
        if (plate.matches("\\d{7}")) {
            return "G7A";
        }
        if (plate.matches("[A-Z]{3}-[A-Z0-9]{4}")) {
            String suffix = plate.substring(4);
            if (countLetters(suffix) == 1 && countDigits(suffix) == 3) {
                return "G7B";
            }
        }
        if (plate.matches("\\d{4}[A-Z]{3}")) {
            return "G7C";
        }
        if (plate.matches("[A-Z]{3}\\d{4}")) {
            return "G7D";
        }
        if (plate.matches("[A-Z]{2}-\\d{5}")) {
            return "G7E";
        }
        if (plate.matches("[A-Z0-9]{7}") && countLetters(plate) == 3 && countDigits(plate) == 4) {
            return "G7F";
        }

        // Vanity (V)
        if (plate.matches("[A-Z0-9 -]+")) {
            int separators = 0;
            StringBuilder alnum = new StringBuilder();
            for (int i = 0; i < plate.length(); i++) {
                char ch = plate.charAt(i);
                if (ch == '-' || ch == ' ') {
                    separators++;
                } else {
                    alnum.append(ch);
                }
            }
            String s = alnum.toString();
            if (separators <= 1 && s.length() <= 7 && s.length() >= 2
                    && s.charAt(0) >= 'A' && s.charAt(0) <= 'Z'
                    && s.charAt(1) >= 'A' && s.charAt(1) <= 'Z') {
                return "V";
            }
        }

        return "IV";
    }

    public static void main(String[] args) {
        String[] inputs = {
            "FIB-2358",
            "ABC-3D4",
            "401-PRO",
            "7211948",
            "JFK1963",
            "CLB-EHS",
            "4256139",
            "FB-61529",
            "PAL-5W5",
            "1C9L2B9",
            "JMJC-ACSL",
            "IN-VALID"
        };

        String[] expectedOutputs = {
            "V",
            "G6B",
            "G6D",
            "G7A",
            "G7D",
            "V",
            "G7A",
            "G7E",
            "G6B",
            "G7F",
            "IV",
            "V"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = verifyPlate(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}