/**
 * ACSL 2019-2020 - Contest 4 - Patolli - Junior Division
 */

import java.util.HashSet;
import java.util.Set;
import java.util.StringTokenizer;

public class PatolliJunior {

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

        int current = Integer.parseInt(st.nextToken());
        int numberOfRolls = Integer.parseInt(st.nextToken());

        for (int i = 0; i < numberOfRolls; i++) {
            int roll = Integer.parseInt(st.nextToken());
            current = move(current, roll, markers);
        }

        return current == 52 ? "GAME OVER" : Integer.toString(current);
    }

    public static void main(String[] args) {
        String[] inputs = {
            "4 6 8 1 5 6 3 5 1 1",
            "10 24 32 8 4 4 4 3 5",
            "10 22 32 8 7 4 4 3 5 5 5 6",
            "17 20 27 16 7 3 5 4 6 5 1 4",
            "43 46 50 40 5 3 1 2 4 4",
            "25 27 49 22 7 2 2 6 6 5 3 6",
            "50 41 38 45 9 4 2 5 3 1 6 4 3 1",
            "21 26 30 19 6 6 4 6 1 2 3",
            "5 14 18 2 7 2 5 4 5 2 1 6",
            "10 17 20 9 12 4 5 3 1 6 2 3 3 5 4 1 6"
        };

        String[] expectedOutputs = {
            "17",
            "23",
            "33",
            "34",
            "GAME OVER",
            "42",
            "GAME OVER",
            "27",
            "15",
            "48"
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