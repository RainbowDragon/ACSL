/**
 * ACSL 2019-2020 - Contest 3 - Veitch - Intermediate Division
 */

public class VeitchIntermediate {

    private static final String[] GRID = {
        "1100", "1110", "0110", "0100",
        "1101", "1111", "0111", "0101",
        "1001", "1011", "0011", "0001",
        "1000", "1010", "0010", "0000"
    };

    private static final String HEX_DIGITS = "0123456789ABCDEF";

    static String convertExpression(String expression) {
        StringBuilder sb = new StringBuilder(4);
        String inputs = "ABCD";

        for (int i = 0; i < inputs.length(); i++) {
            String var = String.valueOf(inputs.charAt(i));
            if (expression.contains("~" + var)) {
                sb.append('0');
            } else if (expression.contains(var)) {
                sb.append('1');
            } else {
                sb.append('*');
            }
        }

        return sb.toString();
    }

    static boolean checkMatch(String binaryExpression, String cell) {
        for (int i = 0; i < 4; i++) {
            if (binaryExpression.charAt(i) != '*' && binaryExpression.charAt(i) != cell.charAt(i)) {
                return false;
            }
        }
        return true;
    }

    static String getVeitchDiagram(String booleanExpression) {
        int[] veitchDiagram = new int[16];

        for (String expression : booleanExpression.split("\\+")) {
            String binaryExpression = convertExpression(expression);
            for (int i = 0; i < GRID.length; i++) {
                if (checkMatch(binaryExpression, GRID[i])) {
                    veitchDiagram[i] = 1;
                }
            }
        }

        StringBuilder sb = new StringBuilder(4);
        for (int i = 0; i < 16; i += 4) {
            int value = 8 * veitchDiagram[i]
                      + 4 * veitchDiagram[i + 1]
                      + 2 * veitchDiagram[i + 2]
                      + veitchDiagram[i + 3];
            sb.append(HEX_DIGITS.charAt(value));
        }

        return sb.toString();
    }

    public static void main(String[] args) {
        String[] inputs = {
            "AB+~AB+~A~B",
            "AB~C~D+AB~CD+~A~B~CD",
            "AB~C~D+~AB~C~D+A~B~C~D",
            "B~D+~B~D",
            "~A~BD+~A~B~D",
            "B~D+~A~BD+A~B~C",
            "~B~C+BCD+B~C~D",
            "A~C+ACD+~A~CD",
            "AB~D+~ABD+A~BD+~A~B~D",
            "B~D+~A~CD+~A~B~C~D",
            "~A~B+AB+~CD+C~D",
            "B~D+AC+~A~B+CD",
            "~ABD+~BCD+D",
            "~A~BD+~A~BD+AC+BD",
            "~ABC~D+A~B~C~D+~A~B~C"
        };

        String[] expectedOutputs = {
            "FF33",
            "8810",
            "9008",
            "F00F",
            "0033",
            "F0B8",
            "9699",
            "8DD8",
            "C3C3",
            "F111",
            "EDB7",
            "F677",
            "0FF0",
            "4F74",
            "2019"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = getVeitchDiagram(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}