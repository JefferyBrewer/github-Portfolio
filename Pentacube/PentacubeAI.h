// PentacubeAI.h 
#pragma once
#include "PentacubeGameCore.h" 
#include <cstdlib>

class PentacubeAI {
private:
    PlayerType difficulty;

    // Evaluate potential score for a category
    int evaluateScore(const PentacubeDice& dice, bool isUpper, int category,
        const PentacubeScorecard& scorecard) const {
        if (isUpper) {
            return scorecard.previewUpperScore(category, dice);
        }
        else {
            return scorecard.previewLowerScore(category, dice);
        }
    }

    // Calculate how many dice match a specific value
    int countMatches(const std::vector<int>& diceValues, int target) const {
        return static_cast<int>(std::count(diceValues.begin(), diceValues.end(), target));
    }

    // Get the most frequent dice value and its count
    std::pair<int, int> getMostFrequent(const std::vector<int>& diceValues) const {
        int bestValue = 1;
        int bestCount = 0;

        for (int value = 1; value <= 6; value++) {
            int count = countMatches(diceValues, value);
            if (count > bestCount) {
                bestCount = count;
                bestValue = value;
            }
        }

        return std::make_pair(bestValue, bestCount);
    }

    // Check if dice form a potential straight
    int getMaxStraightLength(const std::vector<int>& diceValues) const {
        std::vector<bool> present(7, false);
        for (int value : diceValues) {
            if (value >= 1 && value <= 6) {
                present[value] = true;
            }
        }

        int maxLength = 0;
        int currentLength = 0;

        for (int i = 1; i <= 6; i++) {
            if (present[i]) {
                currentLength++;
                maxLength = std::max(maxLength, currentLength);
            }
            else {
                currentLength = 0;
            }
        }

        return maxLength;
    }

public:
    PentacubeAI(PlayerType diff = AI_MEDIUM) : difficulty(diff) {}

    // Decide which dice to keep for rerolls
    std::vector<bool> decideKeepPattern(const PentacubeDice& dice, int rollsLeft,
        const PentacubeScorecard& scorecard) const {
        std::vector<bool> keep(5, false);
        const std::vector<int>& values = dice.getValues();

        if (rollsLeft <= 0 || values.size() != 5) {
            return keep;
        }

        // Easy AI: Simple random logic
        if (difficulty == AI_EASY) {
            std::pair<int, int> mostFreq = getMostFrequent(values);
            int mostFreqValue = mostFreq.first;
            int count = mostFreq.second;

            if (count >= 2) {
                for (int i = 0; i < 5; i++) {
                    if (values[i] == mostFreqValue) {
                        keep[i] = (rand() % 100) < 70; // 70% chance to keep
                    }
                }
            }
            return keep;
        }

        // Medium/Hard AI: Strategic decisions

        // Find best available scoring opportunity
        int bestScore = -1;
        bool bestIsUpper = true;
        int bestCategory = 0;

        // Check upper section
        for (int i = 0; i < 6; i++) {
            if (!scorecard.getUpperScored()[i]) {
                int score = evaluateScore(dice, true, i, scorecard);
                if (score > bestScore) {
                    bestScore = score;
                    bestIsUpper = true;
                    bestCategory = i;
                }
            }
        }

        // Check lower section
        for (int i = 0; i < 7; i++) {
            if (!scorecard.getLowerScored()[i]) {
                int score = evaluateScore(dice, false, i, scorecard);
                if (score > bestScore) {
                    bestScore = score;
                    bestIsUpper = false;
                    bestCategory = i;
                }
            }
        }

        // If we have a strong hand or last roll, keep dice that contribute to best score
        if (bestScore >= 20 || rollsLeft == 1) {
            if (bestIsUpper) {
                int target = bestCategory + 1;
                for (int i = 0; i < 5; i++) {
                    if (values[i] == target) {
                        keep[i] = true;
                    }
                }
            }
            else {
                // Keep dice based on lower section category
                switch (bestCategory) {
                case 0: case 1: case 5: { // N-of-a-kind, Pentacube
                    std::pair<int, int> mostFreq = getMostFrequent(values);
                    int mostFreqValue = mostFreq.first;
                    int count = mostFreq.second;
                    if (count >= 2) {
                        for (int i = 0; i < 5; i++) {
                            if (values[i] == mostFreqValue) {
                                keep[i] = true;
                            }
                        }
                    }
                    break;
                }
                case 2: { // Full house - keep pairs and triples
                    std::vector<int> counts(7, 0);
                    for (int value : values) {
                        if (value >= 1 && value <= 6) {
                            counts[value]++;
                        }
                    }
                    for (int i = 0; i < 5; i++) {
                        if (values[i] >= 1 && values[i] <= 6 && counts[values[i]] >= 2) {
                            keep[i] = true;
                        }
                    }
                    break;
                }
                case 3: case 4: { // Straights - keep dice that form sequences
                    std::vector<int> sorted = values;
                    std::sort(sorted.begin(), sorted.end());

                    for (int i = 0; i < 5; i++) {
                        // Keep dice that are part of a sequence
                        for (int j = 0; j < 4; j++) {
                            if (values[i] == sorted[j] &&
                                ((j > 0 && sorted[j] == sorted[j - 1] + 1) ||
                                    (j < 4 && sorted[j] == sorted[j + 1] - 1))) {
                                keep[i] = true;
                                break;
                            }
                        }
                    }
                    break;
                }
                case 6: { // Chance - keep higher values
                    for (int i = 0; i < 5; i++) {
                        if (values[i] >= 4) {
                            keep[i] = true;
                        }
                    }
                    break;
                }
                }
            }
        }
        else {
            // Look for potential - keep pairs and promising combinations
            std::pair<int, int> mostFreq = getMostFrequent(values);
            int mostFreqValue = mostFreq.first;
            int count = mostFreq.second;

            if (count >= 2) {
                for (int i = 0; i < 5; i++) {
                    if (values[i] == mostFreqValue) {
                        keep[i] = true;
                    }
                }
            }

            // Also consider keeping high values for chance
            if (count < 2) {
                for (int i = 0; i < 5; i++) {
                    if (values[i] >= 5) {
                        keep[i] = true;
                    }
                }
            }
        }

        return keep;
    }

    // Decide which category to score in
    std::pair<bool, int> decideScoringCategory(const PentacubeDice& dice,
        const PentacubeScorecard& scorecard) const {
        int bestScore = -1;
        bool bestIsUpper = true;
        int bestCategory = 0;

        // Evaluate all available categories
        for (int i = 0; i < 6; i++) {
            if (!scorecard.getUpperScored()[i]) {
                int score = evaluateScore(dice, true, i, scorecard);

                // Bonus consideration for upper section if close to 63
                if (difficulty >= AI_MEDIUM && scorecard.getUpperTotal() < 63) {
                    int target = i + 1;
                    int contribution = countMatches(dice.getValues(), target) * target;
                    if (scorecard.getUpperTotal() + contribution >= 63) {
                        score += 10; // Bonus incentive
                    }
                }

                if (score > bestScore) {
                    bestScore = score;
                    bestCategory = i;
                    bestIsUpper = true;
                }
            }
        }

        for (int i = 0; i < 7; i++) {
            if (!scorecard.getLowerScored()[i]) {
                int score = evaluateScore(dice, false, i, scorecard);
                if (score > bestScore) {
                    bestScore = score;
                    bestCategory = i;
                    bestIsUpper = false;
                }
            }
        }

        // If no good score available, find a sacrifice category
        if (bestScore <= 0) {
            // Prefer to sacrifice upper section categories with low potential
            for (int i = 0; i < 6; i++) {
                if (!scorecard.getUpperScored()[i]) {
                    int potential = (i + 1) * 5; // Max possible score for this category
                    if (potential <= 15) { // Low-value categories
                        bestCategory = i;
                        bestIsUpper = true;
                        break;
                    }
                }
            }

            // If all upper categories are valuable, sacrifice a lower category
            if (bestScore <= 0) {
                for (int i = 0; i < 7; i++) {
                    if (!scorecard.getLowerScored()[i]) {
                        bestCategory = i;
                        bestIsUpper = false;
                        break;
                    }
                }
            }
        }

        return std::make_pair(bestIsUpper, bestCategory);
    }

    // Execute a complete AI turn
    void executeTurn(PentacubeGameState& gameState) const {
        const PentacubeScorecard& scorecard = gameState.getScorecard(gameState.getCurrentPlayer());

        // Roll until we're satisfied or out of rolls
        while (gameState.canRoll()) {
            // First roll - always roll all dice
            if (gameState.getRollsRemaining() == 3) {
                gameState.rollDice();
                continue;
            }

            // Decide what to keep
            std::vector<bool> keepPattern = decideKeepPattern(
                gameState.getDice(),
                gameState.getRollsRemaining(),
                scorecard
            );

            // If keeping all dice or only one roll left, stop rolling
            bool keepingAll = std::all_of(keepPattern.begin(), keepPattern.end(),
                [](bool k) { return k; });

            if (keepingAll || gameState.getRollsRemaining() == 1) {
                break;
            }

            // Set keep pattern and roll again
            const_cast<PentacubeDice&>(gameState.getDice()).setKeep(keepPattern);
            gameState.rollDice();
        }

        // Decide scoring category
        std::pair<bool, int> decision = decideScoringCategory(gameState.getDice(), scorecard);
        bool isUpper = decision.first;
        int category = decision.second;

        // Execute the scoring decision
        if (isUpper) {
            gameState.scoreUpper(category);
        }
        else {
            gameState.scoreLower(category);
        }
    }
};