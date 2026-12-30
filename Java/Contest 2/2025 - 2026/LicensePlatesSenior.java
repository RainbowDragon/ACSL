/**
 * ACSL 2025-2026 - Contest 2 - License Plates - Senior Division
 */

import java.util.Arrays;
import java.util.HashSet;
import java.util.Set;

public class LicensePlatesSenior {

    private static boolean isConsecutive(String s, int step) {
        for (int i = 0; i < s.length() - 1; i++) {
            if (s.charAt(i + 1) - s.charAt(i) != step) {
                return false;
            }
        }
        return true;
    }

    private static boolean isPalindrome(String s) {
        int left = 0;
        int right = s.length() - 1;
        while (left < right) {
            if (s.charAt(left) != s.charAt(right)) {
                return false;
            }
            left++;
            right--;
        }
        return true;
    }

    private static boolean hasRepeats(String s) {
        Set<Character> seen = new HashSet<>();
        for (int i = 0; i < s.length(); i++) {
            if (!seen.add(s.charAt(i))) {
                return true;
            }
        }
        return false;
    }

    private static boolean allInRange(String s, char low, char high) {
        for (int i = 0; i < s.length(); i++) {
            char ch = s.charAt(i);
            if (ch < low || ch > high) {
                return false;
            }
        }
        return true;
    }

    /*
     * Complete the 'classifyPlate' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts STRING plate as parameter.
     */
    static String classifyPlate(String plate) {
        String letters = plate.substring(0, 3);
        String digits = plate.substring(3);

        StringBuilder flags = new StringBuilder();

        // 1. Beginning or ending half of the alphabet
        if (allInRange(letters, 'A', 'M')) {
            flags.append('B');
        } else if (allInRange(letters, 'N', 'Z')) {
            flags.append('E');
        }

        // 2. Consecutive letters OR consecutive digits (not both)
        boolean lettersInc = isConsecutive(letters, 1);
        boolean lettersDec = isConsecutive(letters, -1);
        boolean digitsInc = isConsecutive(digits, 1);
        boolean digitsDec = isConsecutive(digits, -1);

        boolean lettersConsec = lettersInc || lettersDec;
        boolean digitsConsec = digitsInc || digitsDec;

        if (lettersConsec != digitsConsec) {
            flags.append((lettersInc || digitsInc) ? 'I' : 'D');
        }

        // 3. Hexadecimal letters
        if (allInRange(letters, 'A', 'F')) {
            flags.append('H');
        }

        // 4. Octal digits with no leading zero
        if (digits.charAt(0) != '0' && allInRange(digits, '0', '7')) {
            flags.append('O');
        }

        // 5. Palindrome
        if (isPalindrome(letters) || isPalindrome(digits)) {
            flags.append('P');
        }

        // 6. Repeated letters or digits
        if (hasRepeats(letters) || hasRepeats(digits)) {
            flags.append('R');
        }

        // 7. Sum of any 3 digits equals the remaining digit
        int total = 0;
        for (int i = 0; i < digits.length(); i++) {
            total += digits.charAt(i) - '0';
        }
        for (int i = 0; i < digits.length(); i++) {
            int d = digits.charAt(i) - '0';
            if (total - d == d) {
                flags.append('S');
                break;
            }
        }

        if (flags.isEmpty()) {
            return "NONE";
        }

        char[] sorted = flags.toString().toCharArray();
        Arrays.sort(sorted);
        return new String(sorted);
    }

    public static void main(String[] args) {
        String[] inputs = {
            "FIB1123",
            "NPR9876",
            "DEF5470",
            "CAR2552",
            "BOB1236",
            "HAP0037",
            "FAB3278",
            "ALC4335",
            "FGH1263",
            "POP0615",
            "ABE4321",
            "VUT3456"
        };

        String[] expectedOutputs = {
            "BOR",
            "DE",
            "BHIO",
            "OPR",
            "OPRS",
            "R",
            "BH",
            "BOR",
            "BIOS",
            "EPRS",
            "BDHO",
            "EO"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = classifyPlate(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}