#ifndef NORMALMODE_HPP
#define NORMALMODE_HPP

#include "GameMode.hpp"
#include <vector>
#include <string>

class NormalMode : public GameMode {
private:
    std::vector<std::string> sentences; // Sentences to type

public:
    NormalMode(int level, Player* player, Timer* timer);
    void run() override; // Implements typing sentences
    int calculateScore(int sentencesTyped, int mistakes) override; // Mode-specific scoring
};

#endif