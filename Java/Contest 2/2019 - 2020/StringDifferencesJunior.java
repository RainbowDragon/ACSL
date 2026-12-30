/**
 * ACSL 2019-2020 - Contest 2 - String Differences - Junior Division
 */

public class StringDifferencesJunior {

    static boolean isVowel(char ch) {
        return ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U';
    }

    static String deleteDoubleConsonants(String s) {
        StringBuilder sb = new StringBuilder();
        char last = '\0';
        for (int i = 0; i < s.length(); i++) {
            char current = s.charAt(i);
            if (current != last || isVowel(current)) {
                sb.append(current);
            }
            last = current;
        }
        return sb.toString();
    }

    static String deleteVowels(String s) {
        if (s.isEmpty()) {
            return s;
        }
        StringBuilder sb = new StringBuilder();
        sb.append(s.charAt(0));
        for (int i = 1; i < s.length(); i++) {
            char current = s.charAt(i);
            if (!isVowel(current)) {
                sb.append(current);
            }
        }
        return sb.toString();
    }

    static String[] removeMatchingPositions(String s1, String s2) {
        int minLen = Math.min(s1.length(), s2.length());
        StringBuilder sb1 = new StringBuilder();
        StringBuilder sb2 = new StringBuilder();

        for (int i = 0; i < minLen; i++) {
            if (s1.charAt(i) != s2.charAt(i)) {
                sb1.append(s1.charAt(i));
                sb2.append(s2.charAt(i));
            }
        }

        sb1.append(s1.substring(minLen));
        sb2.append(s2.substring(minLen));
        return new String[]{sb1.toString(), sb2.toString()};
    }

    static String reverse(String s) {
        return new StringBuilder(s).reverse().toString();
    }

    static String stringDifferences(String s1, String s2) {
        s1 = deleteVowels(deleteDoubleConsonants(s1));
        s2 = deleteVowels(deleteDoubleConsonants(s2));

        String[] pair = removeMatchingPositions(s1, s2);
        pair = removeMatchingPositions(reverse(pair[0]), reverse(pair[1]));
        s1 = reverse(pair[0]);
        s2 = reverse(pair[1]);

        if (s1.length() != s2.length()) {
            return s1.length() < s2.length() ? s1 : s2;
        }
        return s1.compareTo(s2) < 0 ? s1 : s2;
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"MISSISSIPPI", "MISSOURI"},
            {"CATHERINE", "KATHERYNE"},
            {"CONSTITUTIONAL", "CONVENTIONAL"},
            {"COMPARTMENTALIZATION", "SEMIAUTOBIOGRAPHICAL"},
            {"PHYSICIAN", "PHARMACY"},
            {"FEEFIFOFUM", "FIDDLEDEEDEE"},
            {"MYLOLLIPOPS", "MYLARBALLOONS"},
            {"CONNECTICUTCT", "CONSTITUTIONSTATE"},
            {"MASSACHUSETTSBAYCOLONY", "MINUTEMANNATIONALHISTORICALPARK"},
            {"AMERICANCOMPUTERSCIENCELEAGUE", "NATIONALACADEMICGAMESLEAGUE"}
        };

        String[] expectedOutputs = {
            "R",
            "C",
            "VN",
            "SBGRPHCL",
            "RMY",
            "DLDD",
            "LPP",
            "CCC",
            "SCSBYCLNY",
            "NTNLCDGM"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = stringDifferences(inputs[i][0], inputs[i][1]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}