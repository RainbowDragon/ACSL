/**
 * ACSL 2021-2022 - Contest 4 - Fibonacci & Mandelbrot - Intermediate Division
 */

import java.util.ArrayList;
import java.util.List;

public class FibonacciMandelbrotIntermediate {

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

    private static double roundToHundredth(double value) {
        return Math.round(value * 100.0) / 100.0;
    }

    private static double[] roundComplexToHundredth(double[] number) {
        return new double[]{roundToHundredth(number[0]), roundToHundredth(number[1])};
    }

    private static double[] stepFunction(double[] number, double[] c) {
        double[] squared = roundComplexToHundredth(multiplyComplex(number, number));
        return roundComplexToHundredth(addComplex(squared, c));
    }

    /*
     * Complete the 'cycleLength' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. DOUBLE realPartC
     *  2. DOUBLE imagPartC
     */
    static String cycleLength(double realPartC, double imagPartC) {
        double[] c = {realPartC, imagPartC};
        double[] current = {0.0, 0.0};
        List<double[]> history = new ArrayList<>();
        history.add(current);

        for (int iteration = 1; iteration <= 501; iteration++) {
            current = stepFunction(current, c);

            if (absSquared(current) > 16.0) {
                return "ESCAPES " + iteration;
            }

            for (int prevIdx = 0; prevIdx < history.size(); prevIdx++) {
                double[] prev = history.get(prevIdx);
                if (Double.compare(prev[0], current[0]) == 0
                        && Double.compare(prev[1], current[1]) == 0) {
                    return Integer.toString(iteration - prevIdx);
                }
            }

            history.add(current);
        }

        return "";
    }

    public static void main(String[] args) {
        double[][] inputs = {
            {-0.1, 0.75},
            {2.0, -0.3},
            {-0.5, 0.56},
            {-1.21, -0.32},
            {0.01, -0.64},
            {-0.52, 0.57},
            {-1.07, -0.2},
            {-1.04, -0.28},
            {0.33, 0.77},
            {0.26, -0.02}
        };

        String[] expectedOutputs = {
            "3",
            "ESCAPES 2",
            "5",
            "8",
            "13",
            "5",
            "8",
            "21",
            "ESCAPES 6",
            "1"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = cycleLength(inputs[i][0], inputs[i][1]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}