/**
 * ACSL 2019-2020 - Contest 4 - Patolli - Intermediate Division
 */

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.HashSet;
import java.util.List;
import java.util.Set;
import java.util.StringTokenizer;

public class PatolliIntermediate {

    private static final int[] START_OF_TURN = {6, 11, 16, 21, 26, 34, 39, 44, 49};

    static boolean isPrime(int number) {
        if (number < 2) {
            return false;
        }
        for (int i = 2; i * i <= number; i++) {
            if (number % i == 0) {
                return false;
            }
        }
        return true;
    }

    static boolean isPerfectSquare(int number) {
        if (number <= 4) {
            return false;
        }
        int root = (int) Math.sqrt(number);
        return root * root == number;
    }

    static boolean willMoveHorizontalAndVertical(int current, int next) {
        for (int start : START_OF_TURN) {
            if (current <= start && next >= start + 2) {
                return true;
            }
        }
        return false;
    }

    static int move(int current, int roll, Set<Integer> markers) {
        int next = current + roll;

        if (current == 52 || next > 52 || markers.contains(next)) {
            return current;
        }

        if (isPrime(next)) {
            for (int i = 0; i < 6; i++) {
                if (next + 1 > 52 || markers.contains(next + 1)) {
                    break;
                }
                next++;
            }
            return next;
        }

        if (isPerfectSquare(next)) {
            for (int i = 0; i < 6; i++) {
                if (next - 1 < 1 || markers.contains(next - 1)) {
                    break;
                }
                next--;
            }
            return next;
        }

        if (willMoveHorizontalAndVertical(current, next)) {
            for (int loc = next; loc > current; loc--) {
                if (loc % roll == 0 && !markers.contains(loc)) {
                    return loc;
                }
            }
            return current;
        }

        return next;
    }

    static String getFinalLocation(String str) {
        StringTokenizer st = new StringTokenizer(str);
        Set<Integer> markers = new HashSet<>();
        for (int i = 0; i < 3; i++) {
            markers.add(Integer.parseInt(st.nextToken()));
        }

        int[] starts = new int[3];
        for (int i = 0; i < 3; i++) {
            starts[i] = Integer.parseInt(st.nextToken());
        }

        int numberOfRolls = Integer.parseInt(st.nextToken());
        for (int i = 0; i < numberOfRolls; i++) {
            int roll = Integer.parseInt(st.nextToken());
            Arrays.sort(starts);
            markers.remove(starts[0]);
            markers.add(starts[1]);
            markers.add(starts[2]);
            starts[0] = move(starts[0], roll, markers);
            markers.remove(starts[1]);
            markers.remove(starts[2]);
        }

        List<Integer> ends = new ArrayList<>();
        for (int loc : starts) {
            if (loc != 52) {
                ends.add(loc);
            }
        }
        Collections.sort(ends);

        if (ends.isEmpty()) {
            return "GAME OVER";
        }

        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < ends.size(); i++) {
            if (i > 0) {
                sb.append(' ');
            }
            sb.append(ends.get(i));
        }
        return sb.toString();
    }

    public static void main(String[] args) {
        String[] inputs = {
            "4 14 24 1 8 12 6 6 3 5 1 5 6",
            "14 28 31 10 20 24 7 6 6 5 5 6 2 4",
            "5 30 33 3 20 24 8 6 6 6 5 6 3 4 6",
            "4 11 15 2 8 20 5 5 2 5 1 6",
            "45 50 48 42 46 40 6 3 2 6 5 4 1",
            "37 41 47 35 43 48 6 5 5 6 5 4 2",
            "13 29 39 15 21 31 10 4 5 2 4 6 6 5 5 6 5",
            "43 47 40 28 30 32 10 5 3 2 6 1 5 2 6 3 2",
            "1 5 10 2 12 8 12 5 5 4 4 3 3 2 2 1 1 6 6",
            "20 25 15 30 18 24 16 6 6 4 5 2 1 6 4 2 3 6 5 4 5 3 1"
        };

        String[] expectedOutputs = {
            "13 15 18",
            "26 29 30",
            "20 23 24",
            "14 16 20",
            "44 46 47",
            "49 50",
            "34 35 36",
            "37 38 39",
            "9 11 12",
            "32 33 35"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = getFinalLocation(inputs[i]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}