/**
 * ACSL 2022-2023 - Contest 3 - Create a Tree - Intermediate Division
 */

import java.util.ArrayList;
import java.util.List;

public class CreateATreeIntermediate {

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
     * Complete the 'onlyLeftOrRight' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts STRING text as parameter.
     */
    static String onlyLeftOrRight(String text) {
        if (text == null || text.isEmpty()) {
            return "NONE NONE";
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

        StringBuilder leftOnly = new StringBuilder();
        StringBuilder rightOnly = new StringBuilder();

        for (int i = 0; i < letters.size(); i++) {
            int target = values.get(i);

            boolean hasLeft = false;
            int j = i - 1;
            while (j >= 0 && values.get(j) >= target) {
                if (values.get(j) == target + 1) {
                    hasLeft = true;
                    break;
                }
                j--;
            }

            boolean hasRight = false;
            j = i + 1;
            while (j < values.size() && values.get(j) >= target) {
                if (values.get(j) == target + 1) {
                    hasRight = true;
                    break;
                }
                j++;
            }

            if (hasLeft && !hasRight) {
                leftOnly.append(letters.get(i));
            }
            if (hasRight && !hasLeft) {
                rightOnly.append(letters.get(i));
            }
        }

        String leftStr = leftOnly.length() > 0 ? leftOnly.toString() : "NONE";
        String rightStr = rightOnly.length() > 0 ? rightOnly.toString() : "NONE";
        return leftStr + " " + rightStr;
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
            "NOY H",
            "AERY CNS",
            "NOUV NONE",
            "FLS IOR",
            "AR CEL",
            "HT O",
            "T A",
            "CIILU FG",
            "AORV NONE",
            "NONE ABDFHKMOQTVWY"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = onlyLeftOrRight(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}