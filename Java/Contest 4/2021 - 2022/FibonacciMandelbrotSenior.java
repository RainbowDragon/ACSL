/**
 * ACSL 2021-2022 - Contest 4 - Fibonacci & Mandelbrot - Senior Division
 */

import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

public class FibonacciMandelbrotSenior {

    private static Set<Integer> buildFibonacciSet(int limit) {
        Set<Integer> fibs = new HashSet<>();
        fibs.add(1);
        fibs.add(2);
        int first = 1;
        int second = 2;
        while (true) {
            int next = first + second;
            first = second;
            second = next;
            if (second > limit) {
                break;
            }
            fibs.add(second);
        }
        return fibs;
    }

    private static double roundToThousandth(double value) {
        return Math.round(value * 1000.0) / 1000.0;
    }

    private static double[] addComplex(double[] first, double[] second) {
        return new double[]{first[0] + second[0], first[1] + second[1]};
    }

    private static double[] multiplyComplex(double[] first, double[] second) {
        double real = first[0] * second[0] - first[1] * second[1];
        double imag = first[0] * second[1] + first[1] * second[0];
        return new double[]{real, imag};
    }

    private static double absSquared(double[] number) {
        return number[0] * number[0] + number[1] * number[1];
    }

    private static double[] stepFunction(double[] number, double[] c) {
        double[] sum = addComplex(multiplyComplex(number, number), c);
        return new double[]{roundToThousandth(sum[0]), roundToThousandth(sum[1])};
    }

    private static int cycleLengthForPoint(double realC, double imagC) {
        double[] c = {roundToThousandth(realC), roundToThousandth(imagC)};
        double[] current = {0.0, 0.0};
        List<double[]> history = new ArrayList<>();
        history.add(current);

        for (int iteration = 1; iteration <= 501; iteration++) {
            current = stepFunction(current, c);

            if (absSquared(current) > 16.0) {
                return 0;
            }

            for (int prevIdx = 0; prevIdx < history.size(); prevIdx++) {
                double[] prev = history.get(prevIdx);
                if (Double.compare(prev[0], current[0]) == 0
                        && Double.compare(prev[1], current[1]) == 0) {
                    return iteration - prevIdx;
                }
            }

            history.add(current);
        }

        return 0;
    }

    /*
     * Complete the 'numFibonacciCycles' function below.
     *
     * The function is expected to return an INTEGER.
     * The function accepts following parameters:
     *  1. DOUBLE realPartLL
     *  2. DOUBLE imagPartLL
     *  3. DOUBLE realPartUR
     *  4. DOUBLE imagPartUR
     *  5. DOUBLE incr
     */
    static int numFibonacciCycles(
            double realPartLL,
            double imagPartLL,
            double realPartUR,
            double imagPartUR,
            double incr
    ) {
        int nx = (int) Math.round((realPartUR - realPartLL) / incr) + 1;
        int ny = (int) Math.round((imagPartUR - imagPartLL) / incr) + 1;
        Set<Integer> fibSet = buildFibonacciSet(500);

        int total = 0;
        for (int x = 0; x < nx; x++) {
            double realC = realPartLL + incr * x;
            for (int y = 0; y < ny; y++) {
                double imagC = imagPartLL + incr * y;
                int length = cycleLengthForPoint(realC, imagC);
                if (fibSet.contains(length)) {
                    total++;
                }
            }
        }

        return total;
    }

    public static void main(String[] args) {
        double[][] inputs = {
            {0.1, 0.2, 0.4, 0.35, 0.075},
            {-0.1, -0.1, 0.0, 0.1, 0.05},
            {-2.5, -1.0, -2.0, 0.0, 0.05},
            {-0.1, -0.3, -0.05, -0.2, 0.005},
            {-0.3, -0.3, 0.2, 0.2, 0.1},
            {-1.5, -1.5, 1.5, 1.5, 0.2},
            {-0.4, -0.3, 0.4, 0.3, 0.06},
            {0.175, -0.1, 0.235, 0.4, 0.006},
            {-0.2, -0.2, 0.0, 0.5, 0.02},
            {-0.375, -0.1, 0.075, 0.5, 0.025}
        };

        int[] expectedOutputs = {
            9,
            15,
            1,
            222,
            34,
            30,
            127,
            764,
            388,
            456
        };

        for (int i = 0; i < inputs.length; i++) {
            int actual = numFibonacciCycles(
                inputs[i][0], inputs[i][1], inputs[i][2], inputs[i][3], inputs[i][4]
            );
            if (expectedOutputs[i] == actual) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %d, got %d%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}