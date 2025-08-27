#ifndef EASYMODE_HPP
#define EASYMODE_HPP

#include "GameMode.hpp"
#include <vector>
#include <string>

class EasyMode : public GameMode {
private:
    std::vector<std::string> words; // Words to type

public:
    EasyMode(int level, Player* player, Timer* timer);
    void run() override; // Implements typing words
    int calculateScore(int wordsTyped, int mistakes) override; // Mode-specific scoring
};

#endif