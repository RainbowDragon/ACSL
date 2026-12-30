/**
 * ACSL 2019-2020 - Contest 3 - Veitch - Junior Division
 */

public class VeitchJunior {

    private record Pattern(int mask, String expression) {}

    private static final Pattern[] PATTERNS = {
        new Pattern(240, "B"), new Pattern(15, "~B"),
        new Pattern(204, "A"), new Pattern(102, "C"),
        new Pattern(51, "~A"), new Pattern(153, "~C"),
        new Pattern(192, "AB"), new Pattern(96, "BC"),
        new Pattern(48, "~AB"), new Pattern(12, "A~B"),
        new Pattern(6, "~BC"), new Pattern(3, "~A~B"),
        new Pattern(136, "A~C"), new Pattern(68, "AC"),
        new Pattern(34, "~AC"), new Pattern(17, "~A~C"),
        new Pattern(144, "B~C"), new Pattern(9, "~B~C"),
        new Pattern(128, "AB~C"), new Pattern(64, "ABC"),
        new Pattern(32, "~ABC"), new Pattern(16, "~AB~C"),
        new Pattern(8, "A~B~C"), new Pattern(4, "A~BC"),
        new Pattern(2, "~A~BC"), new Pattern(1, "~A~B~C")
    };

    static String getBooleanExpression(String veitchDiagram) {
        int number = Integer.parseInt(veitchDiagram, 16);
        StringBuilder sb = new StringBuilder();

        for (Pattern pattern : PATTERNS) {
            if ((number & pattern.mask()) == pattern.mask()) {
                if (!sb.isEmpty()) {
                    sb.append('+');
                }
                sb.append(pattern.expression());
                number -= pattern.mask();
            }
        }

        return sb.toString();
    }

    public static void main(String[] args) {
        String[] inputs = {
            "33",
            "3C",
            "94",
            "77",
            "95",
            "F0",
            "1D",
            "9D",
            "E9",
            "E7"
        };

        String[] expectedOutputs = {
            "~A",
            "~AB+A~B",
            "B~C+A~BC",
            "C+~A~C",
            "~A~C+AB~C+A~BC",
            "B",
            "A~B+~A~C",
            "~C+A~BC",
            "AB+~B~C+~ABC",
            "C+AB~C+~A~B~C"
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