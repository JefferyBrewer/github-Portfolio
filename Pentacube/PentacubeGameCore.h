// PentacubeGameCore.h 
#pragma once
#include <vector>
#include <algorithm>
#include <numeric>
#include <cstdlib>
#include <ctime>
#include <string>

enum PlayerType {
    HUMAN,
    AI_EASY,
    AI_MEDIUM,
    AI_HARD
};

// Pure game logic - no UI dependencies
class PentacubeDice {
private:
    std::vector<int> values;
    std::vector<bool> kept;

public:
    PentacubeDice() : values(5, 0), kept(5, false) {
        srand(static_cast<unsigned int>(time(0)));
    }

    void roll() {
        for (int i = 0; i < 5; i++) {
            if (!kept[i]) {
                values[i] = rand() % 6 + 1;
            }
        }
    }

    void reset() {
        values.assign(5, 0);
        kept.assign(5, false);
    }

    void toggleKeep(int index) {
        if (index >= 0 && index < 5) {
            kept[index] = !kept[index];
        }
    }

    void setKeep(const std::vector<bool>& keepPattern) {
        if (keepPattern.size() == 5) {
            kept = keepPattern;
        }
    }

    const std::vector<int>& getValues() const { return values; }
    const std::vector<bool>& getKept() const { return kept; }

    bool hasBlankDice() const {
        return std::any_of(values.begin(), values.end(), [](int val) { return val == 0; });
    }

    // Game analysis functions
    bool hasNOfAKind(int n) const {
        for (int number = 1; number <= 6; ++number) {
            int count = static_cast<int>(std::count(values.begin(), values.end(), number));
            if (count >= n) return true;
        }
        return false;
    }

    bool isFullHouse() const {
        if (hasBlankDice()) return false;
        std::vector<int> counts(7, 0);
        for (int value : values) {
            if (value >= 1 && value <= 6) {
                counts[value]++;
            }
        }
        bool hasTwo = false, hasThree = false;
        for (int count : counts) {
            if (count == 2) hasTwo = true;
            else if (count == 3) hasThree = true;
        }
        return hasTwo && hasThree;
    }

    bool isSmallStraight() const {
        if (hasBlankDice()) return false;
        std::vector<int> counts(7, 0);
        for (int value : values) {
            if (value >= 1 && value <= 6) {
                counts[value]++;
            }
        }
        return (counts[1] >= 1 && counts[2] >= 1 && counts[3] >= 1 && counts[4] >= 1) ||
            (counts[2] >= 1 && counts[3] >= 1 && counts[4] >= 1 && counts[5] >= 1) ||
            (counts[3] >= 1 && counts[4] >= 1 && counts[5] >= 1 && counts[6] >= 1);
    }

    bool isLargeStraight() const {
        if (hasBlankDice() || values.size() != 5) return false;
        std::vector<int> sortedDice = values;
        std::sort(sortedDice.begin(), sortedDice.end());
        for (int i = 0; i < 4; ++i) {
            if (sortedDice[i] != sortedDice[i + 1] - 1) {
                return false;
            }
        }
        return true;
    }

    bool isPentacube() const {
        if (hasBlankDice() || values.empty()) return false;
        int first = values[0];
        for (int value : values) {
            if (value != first) return false;
        }
        return true;
    }

    int getTotalSum() const {
        return std::accumulate(values.begin(), values.end(), 0);
    }
};

// Scorecard for a single player
class PentacubeScorecard {
private:
    std::vector<int> upperScores;      // Ones through Sixes
    std::vector<int> lowerScores;      // 3oK, 4oK, FH, SS, LS, Pentacube, Chance
    std::vector<bool> upperScored;
    std::vector<bool> lowerScored;
    std::vector<bool> bonusPentacubes;  // Up to 3 bonus Pentacubes
    int turnsCompleted;

public:
    PentacubeScorecard() :
        upperScores(6, 0), lowerScores(7, 0),
        upperScored(6, false), lowerScored(7, false),
        bonusPentacubes(3, false), turnsCompleted(0) {
    }

    void reset() {
        upperScores.assign(6, 0);
        lowerScores.assign(7, 0);
        upperScored.assign(6, false);
        lowerScored.assign(7, false);
        bonusPentacubes.assign(3, false);
        turnsCompleted = 0;
    }

    bool scoreUpperSection(int category, const PentacubeDice& dice) {
        if (category < 0 || category >= 6 || upperScored[category] || dice.hasBlankDice()) {
            return false;
        }

        int target = category + 1;
        int score = 0;
        for (int value : dice.getValues()) {
            if (value == target) score += target;
        }

        upperScores[category] = score;
        upperScored[category] = true;
        turnsCompleted++;
        return true;
    }

    bool scoreLowerSection(int category, const PentacubeDice& dice) {
        if (category < 0 || category >= 7 || lowerScored[category] || dice.hasBlankDice()) {
            return false;
        }

        int score = 0;
        switch (category) {
        case 0: // Three of a kind
            score = dice.hasNOfAKind(3) ? dice.getTotalSum() : 0;
            break;
        case 1: // Four of a kind
            score = dice.hasNOfAKind(4) ? dice.getTotalSum() : 0;
            break;
        case 2: // Full house
            score = dice.isFullHouse() ? 25 : 0;
            break;
        case 3: // Small straight
            score = dice.isSmallStraight() ? 30 : 0;
            break;
        case 4: // Large straight
            score = dice.isLargeStraight() ? 40 : 0;
            break;
        case 5: // Pentacube
            score = dice.isPentacube() ? 50 : 0;
            break;
        case 6: // Chance
            score = dice.getTotalSum();
            break;
        }

        lowerScores[category] = score;
        lowerScored[category] = true;
        turnsCompleted++;
        return true;
    }

    bool scoreBonusPentacube() {
        // Must have original Pentacube scored first
        if (!lowerScored[5]) return false;

        // Find first available bonus slot
        for (int i = 0; i < 3; i++) {
            if (!bonusPentacubes[i]) {
                bonusPentacubes[i] = true;
                return true;
            }
        }
        return false;
    }

    bool canScoreBonusPentacube(const PentacubeDice& dice) const {
        if (!lowerScored[5] || !dice.isPentacube() || dice.hasBlankDice()) return false;

        for (int i = 0; i < 3; i++) {
            if (!bonusPentacubes[i]) return true;
        }
        return false;
    }

    // Score calculation
    int getUpperTotal() const {
        return std::accumulate(upperScores.begin(), upperScores.end(), 0);
    }

    int getUpperBonus() const {
        return getUpperTotal() >= 63 ? 35 : 0;
    }

    int getLowerTotal() const {
        return std::accumulate(lowerScores.begin(), lowerScores.end(), 0);
    }

    int getBonusPentacubeTotal() const {
        int count = 0;
        for (bool scored : bonusPentacubes) {
            if (scored) count++;
        }
        return count * 100;
    }

    int getGrandTotal() const {
        return getUpperTotal() + getUpperBonus() + getLowerTotal() + getBonusPentacubeTotal();
    }

    // Preview scores without committing
    int previewUpperScore(int category, const PentacubeDice& dice) const {
        if (category < 0 || category >= 6 || upperScored[category] || dice.hasBlankDice()) {
            return 0;
        }

        int target = category + 1;
        int score = 0;
        for (int value : dice.getValues()) {
            if (value == target) score += target;
        }
        return score;
    }

    int previewLowerScore(int category, const PentacubeDice& dice) const {
        if (category < 0 || category >= 7 || lowerScored[category] || dice.hasBlankDice()) {
            return 0;
        }

        switch (category) {
        case 0: return dice.hasNOfAKind(3) ? dice.getTotalSum() : 0;
        case 1: return dice.hasNOfAKind(4) ? dice.getTotalSum() : 0;
        case 2: return dice.isFullHouse() ? 25 : 0;
        case 3: return dice.isSmallStraight() ? 30 : 0;
        case 4: return dice.isLargeStraight() ? 40 : 0;
        case 5: return dice.isPentacube() ? 50 : 0;
        case 6: return dice.getTotalSum();
        }
        return 0;
    }

    // Getters for UI
    const std::vector<bool>& getUpperScored() const { return upperScored; }
    const std::vector<bool>& getLowerScored() const { return lowerScored; }
    const std::vector<bool>& getBonusPentacubes() const { return bonusPentacubes; }
    const std::vector<int>& getUpperScores() const { return upperScores; }
    const std::vector<int>& getLowerScores() const { return lowerScores; }
    int getTurnsCompleted() const { return turnsCompleted; }
    bool isComplete() const { return turnsCompleted >= 13; }
};

class AINameGenerator {
public:
    static std::string getRandomAIName() {
        static const std::vector<std::string> aiNames = {
            // Female names
            "Alexandra", "Sophia", "Isabella", "Emma", "Olivia", "Ava", "Mia", "Luna",
			"Grace", "Chloe", "Victoria", "Zoe", "Maya", "Aria", "Nova", "Lillian", "Jennifer",

            // Male names  
            "Alexander", "William", "James", "Benjamin", "Lucas", "Henry", "Mason", "Ethan",
			"Sebastian", "Owen", "Theodore", "Leo", "Gabriel", "Nathan", "Samuel","Jeffery",

            // Unisex/Modern names
            "Alex", "Jordan", "Taylor", "Casey", "Riley", "Sage", "Quinn", "Rowan",
            "Phoenix", "River", "Skyler", "Cameron", "Morgan", "Avery", "Harper"
        };

        if (aiNames.empty()) return "Player";
        int index = rand() % aiNames.size();
        return aiNames[index];
    }
};

// Main game state manager with player name support
class PentacubeGameState {
private:
    std::vector<PentacubeScorecard> scorecards;
    std::vector<PlayerType> playerTypes;
    std::vector<std::string> playerNames; 
    PentacubeDice dice;
    int currentPlayer;
    int rollsRemaining;
    int numPlayers;

public:
    PentacubeGameState() : currentPlayer(0), rollsRemaining(3), numPlayers(2) {}

    void setNumPlayers(int count) {
        if (count < 1 || count > 8) return;

        numPlayers = count;
        scorecards.clear();
        playerTypes.clear();
        playerNames.clear(); 

        for (int i = 0; i < numPlayers; i++) {
            scorecards.emplace_back();
            playerTypes.push_back(HUMAN);
            // NEW: Set default names
            playerNames.push_back("Player " + std::to_string(i + 1));
        }

        reset();
    }

    void reset() {
        currentPlayer = 0;
        rollsRemaining = 3;
        dice.reset();

        for (auto& scorecard : scorecards) {
            scorecard.reset();
        }
    }

    void setPlayerType(int player, PlayerType type) {
        if (player >= 0 && player < numPlayers) {
            playerTypes[player] = type;

            // If setting to AI, assign a random name
            if (type != HUMAN) {
                std::string aiName = AINameGenerator::getRandomAIName();
                setPlayerName(player, aiName);
            }
            // If changing back to human, revert to default name
            else {
                setPlayerName(player, "Player " + std::to_string(player + 1));
            }
        }
    }

    // Set custom player name
    void setPlayerName(int player, const std::string& name) {
        if (player >= 0 && player < numPlayers && !name.empty()) {
            // Trim name to reasonable length
            std::string trimmedName = name;
            if (trimmedName.length() > 20) {
                trimmedName = trimmedName.substr(0, 20);
            }
            playerNames[player] = trimmedName;
        }
    }

    // Get player name
    std::string getPlayerName(int player) const {
        if (player >= 0 && player < numPlayers) {
            return playerNames[player];
        }
        return "Unknown";
    }

    // Get display name (includes AI indicator)
    std::string getPlayerDisplayName(int player) const {
        if (player >= 0 && player < numPlayers) {
            std::string displayName = playerNames[player];
            if (playerTypes[player] != HUMAN) {
                displayName += " (AI)";
            }
            return displayName;
        }
        return "Unknown";
    }

    bool rollDice() {
        if (rollsRemaining <= 0) return false;

        dice.roll();
        rollsRemaining--;
        return true;
    }

    void toggleDiceKeep(int diceIndex) {
        dice.toggleKeep(diceIndex);
    }

    bool scoreUpper(int category) {
        if (currentPlayer < 0 || currentPlayer >= numPlayers) return false;

        bool success = scorecards[currentPlayer].scoreUpperSection(category, dice);
        if (success) {
            nextTurn();
        }
        return success;
    }

    bool scoreLower(int category) {
        if (currentPlayer < 0 || currentPlayer >= numPlayers) return false;

        bool success = scorecards[currentPlayer].scoreLowerSection(category, dice);
        if (success) {
            nextTurn();
        }
        return success;
    }

    bool scoreBonusPentacube() {
        if (currentPlayer < 0 || currentPlayer >= numPlayers) return false;

        if (scorecards[currentPlayer].canScoreBonusPentacube(dice)) {
            bool success = scorecards[currentPlayer].scoreBonusPentacube();
            if (success) {
                nextTurn();
            }
            return success;
        }
        return false;
    }

    void nextTurn() {
        currentPlayer = (currentPlayer + 1) % numPlayers;
        rollsRemaining = 3;
        dice.reset();
    }

    // Game state queries
    bool isGameOver() const {
        for (const auto& scorecard : scorecards) {
            if (!scorecard.isComplete()) return false;
        }
        return true;
    }

    std::vector<int> getWinners() const {
        std::vector<int> winners;
        if (scorecards.empty()) return winners;

        int maxScore = scorecards[0].getGrandTotal();
        for (int i = 1; i < numPlayers; i++) {
            if (scorecards[i].getGrandTotal() > maxScore) {
                maxScore = scorecards[i].getGrandTotal();
            }
        }

        for (int i = 0; i < numPlayers; i++) {
            if (scorecards[i].getGrandTotal() == maxScore) {
                winners.push_back(i);
            }
        }
        return winners;
    }

    // Getters
    int getCurrentPlayer() const { return currentPlayer; }
    int getRollsRemaining() const { return rollsRemaining; }
    int getNumPlayers() const { return numPlayers; }
    const PentacubeDice& getDice() const { return dice; }
    PlayerType getPlayerType(int player) const {
        return (player >= 0 && player < numPlayers) ? playerTypes[player] : HUMAN;
    }

    const PentacubeScorecard& getScorecard(int player) const {
        static PentacubeScorecard dummy;
        return (player >= 0 && player < numPlayers) ? scorecards[player] : dummy;
    }

    PentacubeScorecard& getScorecard(int player) {
        static PentacubeScorecard dummy;
        return (player >= 0 && player < numPlayers) ? scorecards[player] : dummy;
    }

    bool canRoll() const { return rollsRemaining > 0; }
    bool canScore() const { return rollsRemaining < 3 && !dice.hasBlankDice(); }
};