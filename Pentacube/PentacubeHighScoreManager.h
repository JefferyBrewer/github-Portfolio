// PentacubeHighScoreManager.h 
#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <ctime>

// High score structure
struct HighScore {
    std::string playerName;
    int score;
    std::string date;

    HighScore() : playerName(""), score(0), date("") {}
    HighScore(const std::string& name, int s, const std::string& d)
        : playerName(name), score(s), date(d) {
    }

    // For sorting - higher scores first
    bool operator>(const HighScore& other) const {
        return score > other.score;
    }
};

class PentacubeHighScoreManager {
private:
    std::vector<HighScore> highScores;
    static const int MAX_HIGH_SCORES = 10;
    std::string highScoreFileName;

    // Get current date as string
    std::string getCurrentDate() const {
        time_t now = time(0);
        struct tm timeinfo;
        localtime_s(&timeinfo, &now);

        char buffer[80];
        strftime(buffer, sizeof(buffer), "%m/%d/%Y", &timeinfo);
        return std::string(buffer);
    }

public:
    PentacubeHighScoreManager() : highScoreFileName("pentacube_scores.dat") {
        loadHighScores();
    }

    // Load high scores from file
    bool loadHighScores() {
        highScores.clear();

        std::ifstream file(highScoreFileName);
        if (!file.is_open()) {
            // File doesn't exist yet - create default scores
            createDefaultScores();
            return false;
        }

        std::string line;
        while (std::getline(file, line) && highScores.size() < MAX_HIGH_SCORES) {
            std::istringstream iss(line);
            std::string name, date;
            int score;

            // Format: Name|Score|Date
            if (std::getline(iss, name, '|') &&
                iss >> score &&
                iss.ignore() &&
                std::getline(iss, date)) {

                highScores.push_back(HighScore(name, score, date));
            }
        }

        file.close();

        // Sort scores in descending order
        std::sort(highScores.begin(), highScores.end(), std::greater<HighScore>());

        return true;
    }

    // Save high scores to file
    bool saveHighScores() const {
        std::ofstream file(highScoreFileName);
        if (!file.is_open()) {
            return false;
        }

        for (const auto& score : highScores) {
            file << score.playerName << "|" << score.score << "|" << score.date << "\n";
        }

        file.close();
        return true;
    }

    // Check if a score qualifies for high score list
    bool isHighScore(int score) const {
        if (highScores.size() < MAX_HIGH_SCORES) {
            return true; // List not full yet
        }

        // Check if score beats the lowest high score
        return score > highScores.back().score;
    }

    // Add a new high score (returns true if added successfully)
    bool addHighScore(const std::string& playerName, int score) {
        if (!isHighScore(score)) {
            return false;
        }

        // Create new high score entry
        HighScore newScore(playerName, score, getCurrentDate());

        // Add to list
        highScores.push_back(newScore);

        // Sort list
        std::sort(highScores.begin(), highScores.end(), std::greater<HighScore>());

        // Keep only top MAX_HIGH_SCORES
        if (highScores.size() > MAX_HIGH_SCORES) {
            highScores.resize(MAX_HIGH_SCORES);
        }

        // Save to file
        saveHighScores();

        return true;
    }

    // Get the high scores list
    const std::vector<HighScore>& getHighScores() const {
        return highScores;
    }

    // Get high scores as formatted string for display
    std::string getHighScoresDisplay() const {
        std::ostringstream oss;
        oss << "HIGH SCORES\n\n";

        if (highScores.empty()) {
            oss << "No scores recorded yet!\nPlay a game to set the first high score.";
            return oss.str();
        }

        oss << "Rank  Name                Score    Date\n";
        oss << "----  ----------------    -----    --------\n";

        for (size_t i = 0; i < highScores.size(); i++) {
            oss << " " << (i + 1);
            if (i + 1 < 10) oss << "  ";
            else oss << " ";

            // Truncate long names
            std::string displayName = highScores[i].playerName;
            if (displayName.length() > 16) {
                displayName = displayName.substr(0, 13) + "...";
            }

            oss << "  " << displayName;

            // Pad name to 16 characters
            for (size_t j = displayName.length(); j < 16; j++) {
                oss << " ";
            }

            oss << "    " << highScores[i].score;

            // Pad score to 5 characters
            std::string scoreStr = std::to_string(highScores[i].score);
            for (size_t j = scoreStr.length(); j < 5; j++) {
                oss << " ";
            }

            oss << "    " << highScores[i].date << "\n";
        }

        return oss.str();
    }

    // Get rank of a score (1-based, 0 if not in top 10)
    int getScoreRank(int score) const {
        for (size_t i = 0; i < highScores.size(); i++) {
            if (highScores[i].score == score) {
                return static_cast<int>(i + 1);
            }
        }
        return 0;
    }

    // Clear all high scores
    void clearHighScores() {
        highScores.clear();
        saveHighScores();
    }

private:
    // Create some default high scores for a new installation
    void createDefaultScores() {
        highScores.clear();

       
        highScores.push_back(HighScore("Jeff Brewer"   , 280, "01/01/2024"));
        highScores.push_back(HighScore("PentaCube Pro" , 265, "01/02/2024"));
        highScores.push_back(HighScore("Dice Master"   , 245, "01/03/2024"));
        highScores.push_back(HighScore("Lucky Roller"  , 230, "01/04/2024"));
        highScores.push_back(HighScore("Score Chaser"  , 215, "01/05/2024"));
        highScores.push_back(HighScore("Cube Crusher"  , 200, "01/06/2024"));
        highScores.push_back(HighScore("Roll King"     , 185, "01/07/2024"));
        highScores.push_back(HighScore("Dice Wizard"   , 170, "01/08/2024"));
        highScores.push_back(HighScore("Newbie"        , 155, "01/09/2024"));
        highScores.push_back(HighScore("Beginner"      , 140, "01/10/2024"));

        // Save default scores
        saveHighScores();
    }
};