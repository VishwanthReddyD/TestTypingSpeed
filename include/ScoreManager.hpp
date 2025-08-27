#ifndef SCOREMANAGER_HPP
#define SCOREMANAGER_HPP

#include "Player.hpp"
#include <vector>
#include <string>

struct Score {
    std::string name;
    int score;
    int speed;
    int level;
};

class ScoreManager {
private:
    std::vector<Score> scores; // In-memory score storage

public:
    ScoreManager();
    void saveScore(Player* player, int level); // Saves the player's score
    void displayScorecard(); // Displays the scorecard
};

#endif