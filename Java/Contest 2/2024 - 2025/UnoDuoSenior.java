/**
 * ACSL 2024-2025 - Contest 2 - Uno Duo - Senior Division
 */

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;

public class UnoDuoSenior {

    static boolean isMatched(String card1, String card2) {
        if (card1.length() == 1) {
            return card2.contains(card1);
        }
        if (card2.length() == 1) {
            return card1.contains(card2);
        }
        int score = 0;
        for (int i = 0; i < 3; i++) {
            if (card1.charAt(i) == card2.charAt(i)) {
                score++;
            }
        }
        return score == 2;
    }

    /*
     * Complete the 'printResult' function below.
     *
     * The function is expected to return a STRING.
     * The function accepts following parameters:
     *  1. STRING piles
     *  2. STRING hand
     *  3. STRING drawPile
     */
    static String printResult(String piles, String hand, String drawPile) {
        String[] pileTops = piles.trim().split("\\s+");
        List<String> handCards = new ArrayList<>(Arrays.asList(hand.trim().split("\\s+")));
        Deque<String> deck = new ArrayDeque<>();
        if (!drawPile.trim().isEmpty()) {
            deck.addAll(Arrays.asList(drawPile.trim().split("\\s+")));
        }

        while (!handCards.isEmpty()) {
            int chosenPile = -1;
            for (int i = 0; i < handCards.size(); i++) {
                String card = handCards.get(i);
                if (isMatched(pileTops[0], card)) {
                    chosenPile = 0;
                    pileTops[0] = handCards.remove(i);
                    break;
                }
                if (isMatched(pileTops[1], card)) {
                    chosenPile = 1;
                    pileTops[1] = handCards.remove(i);
                    break;
                }
            }

            if (chosenPile == -1) {
                break;
            }

            while (!handCards.isEmpty()) {
                String top = pileTops[chosenPile];
                boolean found = false;
                for (int i = 0; i < handCards.size(); i++) {
                    String card = handCards.get(i);
                    if (isMatched(top, card)) {
                        pileTops[chosenPile] = handCards.remove(i);
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    break;
                }
            }

            while (handCards.size() < 7 && !deck.isEmpty()) {
                handCards.add(deck.pollFirst());
            }
        }

        return handCards.size() + " " + pileTops[0] + " " + pileTops[1];
    }

    public static void main(String[] args) {
        String[][] inputs = {
            {"R4S B3O", "R3X T B1T R1X B3X B1X Y4O", "B4X Y3O B4T G2X B B3T"},
            {"G4T Y2S", "B4O G4X B1O G4O R4O R1O 1", "Y2T G3T Y4O G2T Y2O"},
            {"R4T R3T", "G2S R4X B3O Y3X G3S Y3S Y4X", "B3T Y1T Y2T Y2O G2O B1T Y2S B2X B4X B2S Y1S R1O B1X B4S Y4S"},
            {"G2X Y1X", "Y2O Y4T G2T B2O B2T Y3O B3X", "B1T B3O B1X G2S B1O G1X Y3S R3S Y1S B3S"},
            {"G4O B1T", "4 B1O R4T B4T B3T B4X G1O", "G2S Y3T S R4S Y4S R Y"},
            {"G2S B1T", "Y1X Y3O G4T 1 G4O B4T Y2X", "R4T S B1S B1O R2T B3T O G1O G3O R1O R1X"},
            {"G1T B2S", "Y1T Y3T B3O B3S R3O G3S G3T", "Y1O B4T B1T Y4X B3T Y1X B1S B1X R1O"},
            {"Y4T R2S", "B2S G2T R2X R1S Y2T B1S B2T", "G4T R3S B2X Y2S B1X G3T B1T Y3T"},
            {"Y1S G3X", "R3X S B2X R2S B3X B B4O", "G4O 3 R1S R1T R3S G2X G B1T G3S B3T Y3S Y3O R1O R3O G1X R G4T Y1O"},
            {"B1X Y3T", "R4X R1X B1O R3T R3X G1X R3S", "3 R4T Y4T G2S G4T Y3O Y3X G2O G G4S R1T B4T G1O S B1T R1S B2X"},
            {"T R4X", "B Y1T B2X B1X Y2O R4O R2X", "R4T B4T R3T G1T G1X 1 R3O B3X Y Y1X Y3O Y4O G1O G4X"},
            {"B4O Y", "B3X B2X B2O Y3O G3O Y1X Y1O", "Y3T G Y4T R1T 1 Y3X R3S G3S Y1T R4O Y2T 3 R R2T B1X R2X 2 R1O B3S B1S R1X R1S Y1S G1O G4S Y2O G1S B4X Y2S R4S G4O X T B4S R2O Y4S B3O R3O S R3X 4 B2S O Y4O B B4T G2T G3T"}
        };

        String[] expectedOutputs = {
            "3 R4S B3T",
            "1 Y2O G3T",
            "1 Y4S B3O",
            "6 B1O G1X",
            "3 G2S G1O",
            "7 B1O Y2X",
            "1 Y4X B3T",
            "6 R2X R3S",
            "2 R G1X",
            "3 Y3X G2O",
            "4 R3T B3X",
            "0 R2O G3T"
        };

        for (int i = 0; i < inputs.length; i++) {
            String actual = printResult(inputs[i][0], inputs[i][1], inputs[i][2]);
            if (expectedOutputs[i].equals(actual)) {
                System.out.printf("Test Case %d: Passed!%n", i + 1);
            } else {
                System.out.printf("Test Case %d: Failed! Expected %s, got %s%n", i + 1, expectedOutputs[i], actual);
            }
        }
    }
}