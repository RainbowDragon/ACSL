/**
 * ACSL 2019-2020 - Contest 3 - Veitch - Senior Division
 */

public class VeitchSenior {

    private static final String[] BINARY_EXPRESSIONS = {
        "*1**", "***1", "*0**", "1***", "**1*", "0***", "**0*", "***0",
        "*1*0", "*1*1", "*0*1", "*0*0", "1*0*", "1*1*", "0*1*", "0*0*",
        "11**", "*11*", "01**", "1**1", "**11", "0**1", "10**", "*01*",
        "00**", "*10*", "**01", "*00*", "1**0", "**10", "0**0", "**00",
        "11*0", "*110", "01*0", "11*1", "*111", "01*1", "10*1", "*011",
        "00*1", "10*0", "*010", "00*0", "110*", "1*01", "100*", "111*",
        "1*11", "101*", "011*", "0*11", "001*", "010*", "0*01", "000*",
        "*100", "*101", "*001", "*000", "1*00", "1*10", "0*10", "0*00",
        "1100", "1110", "0110", "0100", "1101", "1111", "0111", "0101",
        "1001", "1011", "0011", "0001", "1000", "1010", "0010", "0000"
    };

    private static final String[] GRID = {
        "1100", "1110", "0110", "0100",
        "1101", "1111", "0111", "0101",
        "1001", "1011", "0011", "0001",
        "1000", "1010", "0010", "0000"
    };

    static boolean checkMatch(String binaryExpression, String cell) {
        for (int i = 0; i < 4; i++) {
            if (binaryExpression.charAt(i) != '*' && binaryExpression.charAt(i) != cell.charAt(i)) {
                return false;
            }
        }
        return true;
    }

    static int getIntegerFromBinaryExpression(String binaryExpression) {
        int result = 0;
        for (String cell : GRID) {
            result = (result << 1) | (checkMatch(binaryExpression, cell) ? 1 : 0);
        }
        return result;
    }

    static String getBooleanExpressionFromBinaryExpression(String binaryExpression) {
        StringBuilder sb = new StringBuilder(8);
        String inputs = "ABCD";

        for (int i = 0; i < 4; i++) {
            if (binaryExpression.charAt(i) == '1') {
                sb.append(inputs.charAt(i));
            } else if (binaryExpression.charAt(i) == '0') {
                sb.append('~').append(inputs.charAt(i));
            }
        }

        return sb.toString();
    }

    static String getBooleanExpression(String veitchDiagram) {
        int number = Integer.parseInt(veitchDiagram, 16);
        StringBuilder sb = new StringBuilder();

        for (String binaryExpression : BINARY_EXPRESSIONS) {
            int mask = getIntegerFromBinaryExpression(binaryExpression);
            if ((number & mask) == mask) {
                if (!sb.isEmpty()) {
                    sb.append('+');
                }
                sb.append(getBooleanExpressionFromBinaryExpression(binaryExpression));
                number -= mask;
            }
        }

        return sb.toString();
    }

    public static void main(String[] args) {
        String[] inputs = {
            "FF33",
            "00CC",
            "6090",
            "8810",
            "9008",
            "F0B8",
            "9699",
            "8DD8",
            "C3C3",
            "F111",
            "F620",
            "F677",
            "910A",
            "4F74",
            "2019"
        };

        String[] expectedOutputs = {
            "B+~A~B",
            "A~B",
            "BC~D+~B~CD",
            "AB~C+~A~B~CD",
            "B~C~D+A~B~C~D",
            "B~D+~A~BD+A~B~C",
            "~B~C+BCD+B~C~D",
            "A~C+ACD+~A~CD",
            "AB~D+~ABD+A~BD+~A~B~D",
            "B~D+~A~CD+~A~B~C~D",
            "B~D+BCD+~A~BCD",
            "C+~A~B~C+B~C~D",
            "~AB~C+A~C~D+~A~BC~D",
            "BD+~BCD+AC~D+~A~B~CD",
            "~A~B~C+~ABC~D+A~B~C~D"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = getBooleanExpression(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}