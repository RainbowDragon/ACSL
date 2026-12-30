/**
 * ACSL 2022-2023 - Contest 3 - Create a Tree - Senior Division
 */

import java.util.ArrayList;
import java.util.List;

public class CreateATreeSenior {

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

    private static int findLeftChild(List<Integer> values, int idx, int leftBound) {
        int currentDepth = values.get(idx);
        int target = currentDepth + 1;
        for (int j = idx - 1; j >= leftBound; j--) {
            if (values.get(j) < currentDepth) {
                break;
            }
            if (values.get(j) == target) {
                return j;
            }
        }
        return -1;
    }

    private static int findRightChild(List<Integer> values, int idx, int rightBound) {
        int currentDepth = values.get(idx);
        int target = currentDepth + 1;
        for (int j = idx + 1; j <= rightBound; j++) {
            if (values.get(j) < currentDepth) {
                break;
            }
            if (values.get(j) == target) {
                return j;
            }
        }
        return -1;
    }

    private static void traverse(
            List<Character> letters,
            List<Integer> values,
            int idx,
            int leftBound,
            int rightBound,
            StringBuilder preorder,
            StringBuilder postorder
    ) {
        preorder.append(letters.get(idx));

        int leftChild = findLeftChild(values, idx, leftBound);
        if (leftChild != -1) {
            traverse(letters, values, leftChild, leftBound, idx - 1, preorder, postorder);
        }

        int rightChild = findRightChild(values, idx, rightBound);
        if (rightChild != -1) {
            traverse(letters, values, rightChild, idx + 1, rightBound, preorder, postorder);
        }

        postorder.append(letters.get(idx));
    }

    /*
     * Complete the 'preorderAndPostorder' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts STRING text as parameter.
     */
    static String preorderAndPostorder(String text) {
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

        int rootIdx = values.indexOf(0);
        StringBuilder preorder = new StringBuilder(text.length());
        StringBuilder postorder = new StringBuilder(text.length());
        traverse(letters, values, rootIdx, 0, letters.size() - 1, preorder, postorder);

        return preorder.toString() + " " + postorder.toString();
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
            "PHONNYT NNOHTYP",
            "BAAIECEEHNRRRYST AAEECHERRTSYRNIB",
            "CAOONIRRVUS AINORSUVROC",
            "FAAFCINLLSORS ACFALLSROSNIF",
            "HAAACEFKKRRNLMPORT AAFECAKMLORPNRTRKH",
            "MHEOTR EHRTOM",
            "ACCSLEONSTT CENSOLTTSCA",
            "SPECAACLIFGIIILRRSUT ACACIIIGFLILERSRPTUS",
            "JAAAGGIVPOMMNRR AAGIGAMNMORRPVJ",
            "ABDFHKMOQTVWYZ ZYWVTQOMKHFDBA"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = preorderAndPostorder(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}