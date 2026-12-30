/**
 * ACSL 2020-2021 - Contest 2 - Lex Strings - Intermediate Division
 */

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class LexStringsIntermediate {

    private static class Block implements Comparable<Block> {
        final char ch;
        final int count;

        Block(char ch, int count) {
            this.ch = ch;
            this.count = count;
        }

        @Override
        public int compareTo(Block other) {
            if (this.count == other.count) {
                return Character.compare(this.ch, other.ch);
            }
            return Integer.compare(other.count, this.count);
        }
    }

    /*
     * Complete the 'rearrangeString' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. STRING s
     *  2. INTEGER n
     */
    static String rearrangeString(String s, int n) {
        List<Block> blocks = new ArrayList<>();
        char lastChar = '\0';
        int count = 0;

        for (int i = 0; i < s.length(); i++) {
            char curChar = s.charAt(i);
            count = (curChar == lastChar) ? count + 1 : 1;

            if (i == s.length() - 1 || curChar != s.charAt(i + 1)) {
                blocks.add(new Block(curChar, count));
            }
            lastChar = curChar;
        }

        Collections.sort(blocks);

        StringBuilder sb = new StringBuilder();
        lastChar = '\0';
        int remaining = n;

        for (Block block : blocks) {
            if (block.ch != lastChar) {
                remaining = n;
            }
            int appendCount = Math.min(remaining, block.count);
            for (int j = 0; j < appendCount; j++) {
                sb.append(block.ch);
            }
            lastChar = block.ch;
            remaining -= appendCount;
        }

        return sb.toString();
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"MBAMMDXXMMMGGMMZ", "3"},
            {"MHHHHJLDDHHDDD", "3"},
            {"THETENNESSEEVOLUNTEERS", "2"},
            {"MISSISSIPPI", "3"},
            {"BOOOKEEEPEEERR", "4"},
            {"BOOOKEEEPEERBBBBUZZZOOKEEEEPEER", "2"},
            {"MASSACHUSETTSVSMISSISSIPPI", "2"},
            {"OOOOZESSPPOOOOOYYYSSSUPY", "4"},
            {"SHESELLSSEASHELLSANDBALLOONS", "3"},
            {"HHHGGRDDCFFFGGGTTTYUIKJHHH", "1"}
        };

        String[] expectedOutputs = {
            "MMMGGMMMXXABDMZ",
            "HHHDDDHHJLM",
            "EENNSSEEHLNORSTTUV",
            "PPSSSIIIM",
            "EEEEOOORRBKP",
            "BBEEOOZZEEOOBKKPPRRU",
            "PPSSTTAACEHIIMMSSUV",
            "OOOOSSSYYYPPSSEPUYZ",
            "LLLOOSSAAABDEEEHHNNSSS",
            "FGHTDGCIJKRUY"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = rearrangeString(inputs[i][0], Integer.parseInt(inputs[i][1]));
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}