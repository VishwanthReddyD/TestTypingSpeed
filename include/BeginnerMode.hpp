#ifndef BEGINNERMODE_HPP
#define BEGINNERMODE_HPP

#include "GameMode.hpp"
#include <vector>

class BeginnerMode : public GameMode {
private:
    std::vector<char> characters; // Characters to type

public:
    BeginnerMode(int level, Player* player, Timer* timer);
    void run() override; // Implements typing single characters
    int calculateScore(int charsTyped, int mistakes) override; // Mode-specific scoring
};

#endif