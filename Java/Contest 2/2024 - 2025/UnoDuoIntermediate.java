/**
 * ACSL 2024-2025 - Contest 2 - Uno Duo - Intermediate Division
 */

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class UnoDuoIntermediate {

    static boolean isMatched(String card1, String card2) {
        int score = 0;
        for (int i = 0; i < 3; i++) {
            if (card1.charAt(i) == card2.charAt(i)) {
                score++;
            }
        }
        return score == 2;
    }

    static List<String> playPile(String startCard, List<String> handCards) {
        List<String> remaining = new ArrayList<>(handCards);
        List<String> pile = new ArrayList<>();
        pile.add(startCard);

        while (true) {
            String top = pile.get(pile.size() - 1);
            boolean found = false;

            for (int i = 0; i < remaining.size(); i++) {
                String current = remaining.get(i);
                if (isMatched(top, current)) {
                    pile.add(current);
                    remaining.remove(i);
                    found = true;
                    break;
                }
            }

            if (!found) {
                break;
            }
        }

        return pile;
    }

    /*
     * Complete the 'printPile' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. STRING piles
     *  2. STRING hand
     */
    static String printPile(String piles, String hand) {
        String[] pileStarts = piles.trim().split("\\s+");
        List<String> handCards = Arrays.asList(hand.trim().split("\\s+"));

        List<String> result1 = playPile(pileStarts[0], handCards);
        List<String> result2 = playPile(pileStarts[1], handCards);

        List<String> chosen = (result1.size() >= result2.size()) ? result1 : result2;
        return String.join(" ", chosen);
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"R4S B3O", "R3X B1T B2T R1X B3X B1X Y4O"},
            {"R4S B3O", "R4X B4X B3X B3T G3T G1T R1O"},
            {"B1T B2T", "G1O B1O R1T B4T G4O R4O R1X"},
            {"G3S Y4T", "R3S G1O B4X G2S Y4S G3T G3X"},
            {"B1S Y4O", "B4O Y3O R4X B2X G2X Y3T R3S"},
            {"G2T G3X", "Y1S G4S B4S G2S R1T G2X Y2T"},
            {"R2T Y2S", "B2S B4S G2S R4S G1O Y4T G2T"},
            {"B3O R1S", "G4S B1T G1T B4S Y2X Y1S Y1T"},
            {"R2X R4T", "Y2T Y1T G2T B4O G1X R4X B3S"},
            {"G1O R1T", "R1O B3S G1X R3O R4O R4T B3X"},
            {"B3O R1S", "G4S B1T G1T B4S Y2X Y1S Y1T"},
            {"G2S Y4O", "G1X Y1O Y1X R2X B4S B4O R1X"}
        };

        String[] expectedOutputs = {
            "B3O B3X R3X R1X B1X B1T B2T",
            "R4S R4X B4X B3X B3T G3T G1T",
            "B1T B1O G1O G4O R4O",
            "G3S R3S",
            "Y4O B4O",
            "G3X G2X G2S G4S B4S",
            "R2T G2T G2S B2S B4S R4S",
            "R1S Y1S Y1T B1T G1T",
            "R2X R4X",
            "G1O R1O R3O R4O R4T",
            "R1S Y1S Y1T B1T G1T",
            "Y4O Y1O Y1X G1X R1X R2X"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = printPile(inputs[i][0], inputs[i][1]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}