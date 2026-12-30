/**
 * ACSL 2021-2022 - Contest 2 - Fibonacci Cypher - Junior Division
 */

public class FibonacciCypherJunior {

    /*
     * Complete the 'fibCypher' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. CHARACTER key
     *  2. STRING msg
     */
    static String fibCypher(char key, String msg) {
        int keyOffset = key - 'a';
        int fibPrev = 1;
        int fibCurr = 2;
        StringBuilder sb = new StringBuilder();

        for (int i = 0; i < msg.length(); i++) {
            int offset = (fibPrev + keyOffset) % 26 + 'a';
            int encoded = offset + msg.charAt(i);
            if (i > 0) {
                sb.append(' ');
            }
            sb.append(encoded);

            int next = (fibPrev + fibCurr) % 26;
            fibPrev = fibCurr;
            fibCurr = next;
        }

        return sb.toString();
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"h", "ACSL c2"},
            {"s", "Python Programming"},
            {"a", "Fibonacci Numbers"},
            {"j", "Help ME!"},
            {"z", "It is 9:30 in the morning."},
            {"h", "ACSL Contest 2"},
            {"b", "Madam, I'm Adam!"},
            {"a", "Java programs are the best."},
            {"d", "What are we really doing?"},
            {"g", "This is the Fibonacci Cypher!"}
        };

        String[] expectedOutputs = {
            "170 173 190 185 144 216 149",
            "196 238 234 224 208 212 142 177 232 211 206 228 199 210 223 205 209 213",
            "168 204 198 213 215 207 217 204 205 140 189 239 219 207 223 222 222",
            "179 209 217 223 146 196 170 147",
            "170 214 131 206 219 141 174 162 150 155 142 226 219 140 237 211 207 149 210 233 215 211 211 221 224 156",
            "170 173 190 185 144 184 210 222 223 216 233 219 149 166",
            "176 197 201 200 215 155 151 179 140 218 144 162 211 207 206 142",
            "172 196 218 199 137 222 232 216 203 222 208 231 225 141 219 222 208 150 218 201 203 134 205 213 237 227 156",
            "188 206 200 221 140 210 235 209 135 230 215 131 227 213 196 219 218 242 137 200 216 210 220 218 162",
            "188 209 211 223 143 221 213 143 222 218 218 134 186 220 200 225 223 195 207 202 213 140 180 239 214 221 217 218 150"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = fibCypher(inputs[i][0].charAt(0), inputs[i][1]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}