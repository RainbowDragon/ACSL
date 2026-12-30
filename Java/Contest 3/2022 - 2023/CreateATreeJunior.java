/**
 * ACSL 2022-2023 - Contest 3 - Create a Tree - Junior Division
 */

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class CreateATreeJunior {

    private static int lowerBound(List<Character> letters, char target) {
        int left = 0;
        int right = letters.size();
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (letters.get(mid) < target) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }
        return left;
    }

    /*
     * Complete the 'createTree' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts STRING text as parameter.
     */
    static String createTree(String text) {
        if (text == null || text.isEmpty()) {
            return "";
        }

        List<Character> letters = new ArrayList<>();
        List<Integer> values = new ArrayList<>();
        letters.add(text.charAt(0));
        values.add(0);

        for (int i = 1; i < text.length(); i++) {
            char ch = text.charAt(i);
            int idx = lowerBound(letters, ch);
            int depth;
            if (idx == 0) {
                depth = values.get(0) + 1;
            } else if (idx == letters.size()) {
                depth = values.get(values.size() - 1) + 1;
            } else {
                depth = Math.max(values.get(idx - 1), values.get(idx)) + 1;
            }

            letters.add(idx, ch);
            values.add(idx, depth);
        }

        int maxDepth = Collections.max(values);
        StringBuilder result = new StringBuilder(text.length());
        for (int targetDepth = 0; targetDepth <= maxDepth; targetDepth++) {
            for (int i = 0; i < letters.size(); i++) {
                if (values.get(i) == targetDepth) {
                    result.append(letters.get(i));
                }
            }
        }

        return result.toString();
    }

    public static void main(String[] args) {
        String[] inputs = {
            "PYTHONN",
            "BINARYSEARCHTREE",
            "CORONAVIRUS",
            "FINALSFORACSL",
            "HACKERRANKPLATFORM",
            "MOTHER",
            "ACSLCONTEST",
            "SUPERCALIFRAGILISTIC",
            "JAVAPROGRAMMING",
            "ABDFHKMOQTVWYZ"
        };

        String[] expectedOutputs = {
            "PHYOTNN",
            "BAIAENCHRERYERST",
            "CAOORNRVIUS",
            "FAIAFNCLSLORS",
            "HAKACKRAERTFNLPMOR",
            "MHOETR",
            "ACCSLTEOTNS",
            "SPUERTCLRSAIACFLGIII",
            "JAVAGPAGIORMRMN",
            "ABDFHKMOQTVWYZ"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = createTree(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}