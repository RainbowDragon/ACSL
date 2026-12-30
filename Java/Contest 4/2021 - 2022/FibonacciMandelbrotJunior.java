/**
 * ACSL 2021-2022 - Contest 4 - Fibonacci & Mandelbrot - Junior Division
 */

public class FibonacciMandelbrotJunior {

    /*
     * Complete the 'absResult' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. DOUBLE realPartC
     *  2. DOUBLE imagPartC
     */
    static String absResult(double realPartC, double imagPartC) {
        double realZ = 0.0;
        double imagZ = 0.0;

        for (int iteration = 1; iteration <= 5; iteration++) {
            double nextReal = realZ * realZ - imagZ * imagZ + realPartC;
            double nextImag = 2.0 * realZ * imagZ + imagPartC;
            realZ = nextReal;
            imagZ = nextImag;

            double magnitude = Math.hypot(realZ, imagZ);
            if (magnitude > 4.0) {
                return "ESCAPES " + iteration;
            }
        }

        return String.format("%.3f", Math.hypot(realZ, imagZ));
    }

    public static void main(String[] args) {
        double[][] inputs = {
            {0.3, -0.67},
            {2.0, -0.3},
            {-0.5, 0.56},
            {-0.62, 0.43},
            {0.0, 0.543},
            {0.45, -0.56},
            {-0.325, 0.765},
            {0.561, -0.456},
            {-0.213, 0.729},
            {-0.053, 0.0}
        };

        String[] expectedOutputs = {
            "0.817",
            "ESCAPES 2",
            "0.018",
            "0.508",
            "0.574",
            "2.153",
            "1.057",
            "ESCAPES 5",
            "0.834",
            "0.050"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = absResult(inputs[i][0], inputs[i][1]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}