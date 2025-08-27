#ifndef HARDMODE_HPP
#define HARDMODE_HPP

#include "GameMode.hpp"
#include <vector>
#include <string>

class HardMode : public GameMode {
private:
    std::vector<std::string> paragraphs; // Paragraphs to type

public:
    HardMode(int level, Player* player, Timer* timer);
    void run() override; // Implements typing paragraphs
    int calculateScore(int paragraphsTyped, int mistakes) override; // Mode-specific scoring
};

#endif