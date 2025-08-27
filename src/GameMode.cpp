#include "GameMode.hpp"

GameMode::GameMode(int level, Player* player, Timer* timer) 
    : level(level), player(player), timer(timer) {}

int GameMode::calculateScore(int words, int mistakes) {
    return words * 10 - mistakes * 5; // Base scoring logic
}

int GameMode::getLevel() const {
    return level;
}