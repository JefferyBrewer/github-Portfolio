// TallyRushGame.h 
#pragma once
#include <vector>
#include <algorithm>
#include <numeric>
#include <cstdlib>
#include <ctime>
#include <string>

enum TallyRushPlayerType {
    TR_HUMAN,
    TR_AI_EASY,
    TR_AI_MEDIUM,
    TR_AI_HARD
};

// Six dice for TallyRush gameplay
class TallyRushDice {
private:
    std::vector<int> values;
    std::vector<bool> locked;  // Dice that scored and are locked for this turn

public:
    TallyRushDice() : values(6, 0), locked(6, false) {
        srand(static_cast<unsigned int>(time(0)));
    }

    void rollUnlocked() {
        for (int i = 0; i < 6; i++) {
            if (!locked[i]) {
                values[i] = rand() % 6 + 1;
            }
        }
    }

    void reset() {
        values.assign(6, 0);
        locked.assign(6, false);
    }

    void lockDice(const std::vector<int>& indices) {
        for (int index : indices) {
            if (index >= 0 && index < 6) {
                locked[index] = true;
            }
        }
    }

    const std::vector<int>& getValues() const { return values; }
    const std::vector<bool>& getLocked() const { return locked; }

    int getUnlockedCount() const {
        return static_cast<int>(std::count(locked.begin(), locked.end(), false));
    }

    bool hasBlankDice() const {
        return std::any_of(values.begin(), values.end(), [](int val) { return val == 0; });
    }

    // Get only unlocked dice values for scoring
    std::vector<int> getUnlockedValues() const {
        std::vector<int> unlocked;
        for (int i = 0; i < 6; i++) {
            if (!locked[i] && values[i] > 0) {
                unlocked.push_back(values[i]);
            }
        }
        return unlocked;
    }
};

// Scoring combinations for TallyRush 
struct TallyRushScoringCombination {
    std::vector<int> diceIndices;  // Which dice are involved
    int points;
    std::string description;

    TallyRushScoringCombination(const std::vector<int>& indices, int pts, const std::string& desc)
        : diceIndices(indices), points(pts), description(desc) {
    }
};

// Core scoring engine 
class TallyRushScoring {
public:
    // Find all possible scoring combinations in the current dice
    static std::vector<TallyRushScoringCombination> findScoringCombinations(const std::vector<int>& diceValues) {
        std::vector<TallyRushScoringCombination> combinations;

        if (diceValues.empty()) return combinations;

        // Count occurrences of each die value
        std::vector<int> counts(7, 0);  // Index 0 unused, 1-6 for die values
        for (size_t i = 0; i < diceValues.size(); i++) {
            if (diceValues[i] >= 1 && diceValues[i] <= 6) {
                counts[diceValues[i]]++;
            }
        }

        // Check for straight (1,2,3,4,5,6) - 1500 points 
        if (diceValues.size() == 6 && counts[1] >= 1 && counts[2] >= 1 && counts[3] >= 1 &&
            counts[4] >= 1 && counts[5] >= 1 && counts[6] >= 1) {
            std::vector<int> indices;
            for (int value = 1; value <= 6; value++) {
                for (size_t i = 0; i < diceValues.size(); i++) {
                    if (diceValues[i] == value && std::find(indices.begin(), indices.end(), i) == indices.end()) {
                        indices.push_back(static_cast<int>(i));
                        break;
                    }
                }
            }
            combinations.push_back(TallyRushScoringCombination(indices, 1500, "Straight (1-6)"));
            return combinations; // Straight takes all dice
        }

        // Check for three pairs - 1500 points 
        if (diceValues.size() == 6) {
            int pairCount = 0;
            std::vector<int> pairValues;
            for (int value = 1; value <= 6; value++) {
                if (counts[value] == 2) {
                    pairCount++;
                    pairValues.push_back(value);
                }
            }
            if (pairCount == 3) {
                std::vector<int> indices;
                for (int value : pairValues) {
                    int found = 0;
                    for (size_t i = 0; i < diceValues.size() && found < 2; i++) {
                        if (diceValues[i] == value) {
                            indices.push_back(static_cast<int>(i));
                            found++;
                        }
                    }
                }
                combinations.push_back(TallyRushScoringCombination(indices, 1500, "Three Pairs"));
                return combinations; // Three pairs takes all dice
            }
        }

        // Track which dice indices have been used
        std::vector<bool> used(diceValues.size(), false);

        // Check for six-of-a-kind first (10000 points - instant win variant)
        for (int value = 1; value <= 6; value++) {
            if (counts[value] == 6) {
                std::vector<int> indices;
                for (size_t i = 0; i < diceValues.size(); i++) {
                    if (diceValues[i] == value) {
                        indices.push_back(static_cast<int>(i));
                        used[i] = true;
                    }
                }
                combinations.push_back(TallyRushScoringCombination(indices, 10000, "Six " + std::to_string(value) + "s"));
                return combinations; // Six-of-a-kind takes all dice
            }
        }

        // Check for five-of-a-kind (4000 points using doubling rule)
        for (int value = 1; value <= 6; value++) {
            if (counts[value] >= 5) {
                std::vector<int> indices;
                for (size_t i = 0; i < diceValues.size(); i++) {
                    if (diceValues[i] == value && indices.size() < 5) {
                        indices.push_back(static_cast<int>(i));
                        used[i] = true;
                    }
                }
                int baseScore = (value == 1) ? 1000 : value * 100;
                int fiveOfKindScore = baseScore * 4; // Doubling rule: 1000->2000->4000
                combinations.push_back(TallyRushScoringCombination(indices, fiveOfKindScore, "Five " + std::to_string(value) + "s"));
                counts[value] -= 5;
            }
        }

        // Check for four-of-a-kind (2000 points using doubling rule)
        for (int value = 1; value <= 6; value++) {
            if (counts[value] >= 4) {
                std::vector<int> indices;
                for (size_t i = 0; i < diceValues.size(); i++) {
                    if (diceValues[i] == value && !used[i] && indices.size() < 4) {
                        indices.push_back(static_cast<int>(i));
                        used[i] = true;
                    }
                }
                int baseScore = (value == 1) ? 1000 : value * 100;
                int fourOfKindScore = baseScore * 2; // Doubling rule: 1000->2000
                combinations.push_back(TallyRushScoringCombination(indices, fourOfKindScore, "Four " + std::to_string(value) + "s"));
                counts[value] -= 4;
            }
        }

        // Check for three-of-a-kind
        for (int value = 1; value <= 6; value++) {
            if (counts[value] >= 3) {
                std::vector<int> indices;
                for (size_t i = 0; i < diceValues.size(); i++) {
                    if (diceValues[i] == value && !used[i] && indices.size() < 3) {
                        indices.push_back(static_cast<int>(i));
                        used[i] = true;
                    }
                }
                int points = (value == 1) ? 1000 : value * 100;
                combinations.push_back(TallyRushScoringCombination(indices, points, "Three " + std::to_string(value) + "s"));
                counts[value] -= 3;
            }
        }

        // Check for individual 1s (100 points each )
        for (size_t i = 0; i < diceValues.size(); i++) {
            if (diceValues[i] == 1 && !used[i]) {
                combinations.push_back(TallyRushScoringCombination({ static_cast<int>(i) }, 100, "Single 1"));
                used[i] = true;
            }
        }

        // Check for individual 5s (50 points each)
        for (size_t i = 0; i < diceValues.size(); i++) {
            if (diceValues[i] == 5 && !used[i]) {
                combinations.push_back(TallyRushScoringCombination({ static_cast<int>(i) }, 50, "Single 5"));
                used[i] = true;
            }
        }

        return combinations;
    }

    // Calculate total points from selected combinations
    static int calculatePoints(const std::vector<TallyRushScoringCombination>& combinations) {
        int total = 0;
        for (const auto& combo : combinations) {
            total += combo.points;
        }
        return total;
    }

    // Check if any scoring combinations exist
    static bool hasScoring(const std::vector<int>& diceValues) {
        return !findScoringCombinations(diceValues).empty();
    }
};

// Individual player state
class TallyRushPlayer {
private:
    std::string name;
    TallyRushPlayerType type;
    int totalScore;
    int turnScore;
    bool hasScored;  // Whether player has reached minimum score to get on board (500 )

public:
    TallyRushPlayer(const std::string& playerName = "Player", TallyRushPlayerType playerType = TR_HUMAN)
        : name(playerName), type(playerType), totalScore(0), turnScore(0), hasScored(false) {
    }

    void reset() {
        totalScore = 0;
        turnScore = 0;
        hasScored = false;
    }

    void addTurnPoints(int points) {
        turnScore += points;
    }

    void bankTurnScore() {
        totalScore += turnScore;
        if (turnScore >= 500) {  // must score 500+ to get on board first time
            hasScored = true;
        }
        turnScore = 0;
    }

    void loseTurnScore() {
        turnScore = 0;
    }

    // Getters
    const std::string& getName() const { return name; }
    TallyRushPlayerType getType() const { return type; }
    int getTotalScore() const { return totalScore; }
    int getTurnScore() const { return turnScore; }
    bool getHasScored() const { return hasScored; }

    // Setters
    void setName(const std::string& newName) { name = newName; }
    void setType(TallyRushPlayerType newType) { type = newType; }
};

// Main game state manager
class TallyRushGame {
private:
    std::vector<TallyRushPlayer> players;
    TallyRushDice dice;
    int currentPlayerIndex;
    int targetScore;
    int minimumScore;
    bool gameOver;
    bool inFinalRound;
    int finalRoundStartPlayer;

public:
    TallyRushGame() : currentPlayerIndex(0), targetScore(10000), minimumScore(500),
        gameOver(false), inFinalRound(false), finalRoundStartPlayer(-1) {
        // Default 2 players
        players.push_back(TallyRushPlayer("Player 1", TR_HUMAN));
        players.push_back(TallyRushPlayer("Player 2", TR_AI_MEDIUM));
    }

    void setPlayers(int numPlayers) {
        players.clear();
        for (int i = 0; i < numPlayers; i++) {
            players.push_back(TallyRushPlayer("Player " + std::to_string(i + 1),
                i == 0 ? TR_HUMAN : TR_AI_MEDIUM));
        }
        resetGame();
    }

    void resetGame() {
        currentPlayerIndex = 0;
        gameOver = false;
        inFinalRound = false;
        finalRoundStartPlayer = -1;
        dice.reset();
        for (auto& player : players) {
            player.reset();
        }
    }

    void startTurn() {
        dice.reset();
        rollDice();
    }

    void rollDice() {
        dice.rollUnlocked();
    }

    bool canRoll() const {
        return dice.getUnlockedCount() > 0 && !dice.hasBlankDice();
    }

    void selectScoringCombination(const TallyRushScoringCombination& combination) {
        // Lock the dice involved in this combination
        dice.lockDice(combination.diceIndices);

        // Add points to current player's turn score
        getCurrentPlayer().addTurnPoints(combination.points);

        // If all dice are locked, reset for "hot dice" bonus
        if (dice.getUnlockedCount() == 0) {
            dice.reset();  // All dice become available again
        }
    }

    void bankScore() {
        // Check minimum score requirement for first time scoring
        if (!getCurrentPlayer().getHasScored() && getCurrentPlayer().getTurnScore() < minimumScore) {
            // Cannot bank - must score at least 500 points to get on board
            return;
        }

        getCurrentPlayer().bankTurnScore();

        // Check if player reached target score
        if (getCurrentPlayer().getTotalScore() >= targetScore && !inFinalRound) {
            startFinalRound();
        }

        nextPlayer();
    }

    void bustTurn() {
        getCurrentPlayer().loseTurnScore();
        nextPlayer();
    }

    bool hasScoringDice() const {
        return TallyRushScoring::hasScoring(dice.getUnlockedValues());
    }

    std::vector<TallyRushScoringCombination> getAvailableScoring() const {
        return TallyRushScoring::findScoringCombinations(dice.getUnlockedValues());
    }

    void nextPlayer() {
        currentPlayerIndex = (currentPlayerIndex + 1) % players.size();

        // Check if final round is complete
        if (inFinalRound && currentPlayerIndex == finalRoundStartPlayer) {
            gameOver = true;
        }

        if (!gameOver) {
            startTurn();
        }
    }

    void startFinalRound() {
        inFinalRound = true;
        finalRoundStartPlayer = currentPlayerIndex;
    }

    std::vector<int> getWinners() const {
        std::vector<int> winners;
        if (players.empty()) return winners;

        int maxScore = players[0].getTotalScore();
        for (size_t i = 1; i < players.size(); i++) {
            if (players[i].getTotalScore() > maxScore) {
                maxScore = players[i].getTotalScore();
            }
        }

        for (size_t i = 0; i < players.size(); i++) {
            if (players[i].getTotalScore() == maxScore) {
                winners.push_back(static_cast<int>(i));
            }
        }

        return winners;
    }

    // Getters
    const TallyRushDice& getDice() const { return dice; }
    TallyRushPlayer& getCurrentPlayer() { return players[currentPlayerIndex]; }
    const TallyRushPlayer& getCurrentPlayer() const { return players[currentPlayerIndex]; }
    const std::vector<TallyRushPlayer>& getPlayers() const { return players; }
    int getCurrentPlayerIndex() const { return currentPlayerIndex; }
    int getTargetScore() const { return targetScore; }
    int getMinimumScore() const { return minimumScore; }
    bool isGameOver() const { return gameOver; }
    bool isInFinalRound() const { return inFinalRound; }

    void setTargetScore(int target) { targetScore = target; }
    void setMinimumScore(int minimum) { minimumScore = minimum; }
};